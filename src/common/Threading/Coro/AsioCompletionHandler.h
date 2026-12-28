/*
 * This file is part of the TrinityCore Project. See AUTHORS file for Copyright information
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU General Public License as published by the
 * Free Software Foundation; either version 2 of the License, or (at your
 * option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
 * more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

#ifndef TRINITYCORE_CORO_ASIO_COMPLETION_HANDLER_H
#define TRINITYCORE_CORO_ASIO_COMPLETION_HANDLER_H

#include "./Awaitable.h"
#include "./AwaitableValue.h"
#include <boost/version.hpp>
#if BOOST_VERSION >= 107700
#include <boost/asio/associator.hpp>
#endif
#include <boost/asio/async_result.hpp>
#include <boost/asio/handler_continuation_hook.hpp>
#include <functional>
#include <tuple>
#include <type_traits>
#include <utility>

namespace Trinity::Asio
{
template <typename Function = void>
struct UseCoro
{
    Function handler_;
};

template <>
struct UseCoro<void>
{
    template <typename Function>
    constexpr UseCoro<std::decay_t<Function>> operator()(Function&& function) const
    {
        return { std::forward<Function>(function) };
    }
};

// Operations start when awaited and resume the coroutine on its executor.
// The awaiting coroutine must remain alive until the operation completes or
// its completion handler is destroyed.
// Completion arguments are returned as void, a single value, or a tuple.
// use_coro(function) invokes the function on completion.
// Cancellation only happens when coroutine resumes and does not cancel the asio operation.
inline constexpr UseCoro<> use_coro;

class CancelledAsioOperationException : public std::exception
{
public:
    char const* what() const noexcept override { return "asio operation cancelled"; }
};

namespace Impl
{
template <typename T, typename Function>
struct CoroCompletionHandler
{
    CoroCompletionHandler(Coro::AwaitableValue<T>& value, Function&& function)
        : handler_(std::move(function)), value_(&value) { }

    CoroCompletionHandler(CoroCompletionHandler const&) = delete;
    CoroCompletionHandler(CoroCompletionHandler&& other) noexcept(noexcept(std::is_nothrow_move_constructible_v<Function>))
        : handler_(std::move(other.handler_)), value_(std::exchange(other.value_, nullptr)) { }

    CoroCompletionHandler& operator=(CoroCompletionHandler const&) = delete;
    CoroCompletionHandler& operator=(CoroCompletionHandler&& other) noexcept(noexcept(std::is_nothrow_move_assignable_v<Function>))
    {
        if (this != &other)
        {
            handler_ = std::move(other.handler_);
            value_ = std::exchange(other.value_, nullptr);
        }
        return *this;
    }

    ~CoroCompletionHandler()
    {
        if (value_)
            value_->set_exception(std::make_exception_ptr(CancelledAsioOperationException()));
    }

    template <typename... Args>
    void operator()(Args&&... args)
    {
        Coro::AwaitableValue<T>* result = std::exchange(value_, nullptr);
        try
        {
            if constexpr (std::is_void_v<T>)
            {
                std::invoke(handler_, std::forward<Args>(args)...);
                result->set_value();
            }
            else
                result->set_value(std::invoke(handler_, std::forward<Args>(args)...));
        }
        catch (...)
        {
            result->set_exception(std::current_exception());
        }
    }

    Function handler_;
    Coro::AwaitableValue<T>* value_;
};

template <typename T, typename Function>
inline bool asio_handler_is_continuation(CoroCompletionHandler<T, Function>* this_handler)
{
    using boost::asio::asio_handler_is_continuation;
    return asio_handler_is_continuation(std::addressof(this_handler->handler_));
}

template <typename... Args>
struct CoroCompletionResult { using type = std::tuple<std::decay_t<Args>...>; };

template <typename Arg>
struct CoroCompletionResult<Arg> { using type = std::decay_t<Arg>; };

template <>
struct CoroCompletionResult<> { using type = void; };

struct CoroHandlerArgsWrapper
{
    template <typename... Args>
    auto operator()(Args&&... args) const -> typename CoroCompletionResult<Args...>::type
    {
        using Result = typename CoroCompletionResult<Args...>::type;
        if constexpr (sizeof...(Args) > 0)
            return Result(std::forward<Args>(args)...);
    }
};

template <typename T, typename Initiation, typename Function, typename... Args>
Coro::Awaitable<T> InitiateCoro(Initiation initiation, Function function, Args... args)
{
    Coro::AwaitableValue<T> result;
    std::move(initiation)(CoroCompletionHandler<T, Function>(result, std::move(function)), std::move(args)...);
    co_return co_await std::move(result);
}
}
}

namespace boost::asio
{
#if BOOST_VERSION >= 107700
template <template <typename, typename> class Associator, typename T, typename Function, typename DefaultCandidate>
struct associator<Associator, Trinity::Asio::Impl::CoroCompletionHandler<T, Function>, DefaultCandidate> : Associator<Function, DefaultCandidate>
{
    static decltype(auto) get(Trinity::Asio::Impl::CoroCompletionHandler<T, Function> const& handler) noexcept
    {
        return Associator<Function, DefaultCandidate>::get(handler.handler_);
    }

    static decltype(auto) get(Trinity::Asio::Impl::CoroCompletionHandler<T, Function> const& handler, DefaultCandidate const& candidate) noexcept
    {
        return Associator<Function, DefaultCandidate>::get(handler.handler_, candidate);
    }
};
#endif

template <typename... CompletionArgs>
class async_result<Trinity::Asio::UseCoro<>, void(CompletionArgs...)>
{
public:
    template <typename Initiation, typename Token, typename... Args>
    static auto initiate(Initiation&& initiation, Token&&, Args&&... args)
    {
        using Result = typename Trinity::Asio::Impl::CoroCompletionResult<CompletionArgs...>::type;
        return Trinity::Asio::Impl::InitiateCoro<Result>(std::forward<Initiation>(initiation), Trinity::Asio::Impl::CoroHandlerArgsWrapper(), std::forward<Args>(args)...);
    }
};

template <typename Function, typename... CompletionArgs>
class async_result<Trinity::Asio::UseCoro<Function>, void(CompletionArgs...)>
{
public:
    template <typename Initiation, typename Token, typename... Args>
    static auto initiate(Initiation&& initiation, Token&& token, Args&&... args)
    {
        using Result = std::decay_t<std::invoke_result_t<Function&, CompletionArgs...>>;
        return Trinity::Asio::Impl::InitiateCoro<Result>(std::forward<Initiation>(initiation), std::forward<Token>(token).handler_, std::forward<Args>(args)...);
    }
};
}

#endif // TRINITYCORE_CORO_ASIO_COMPLETION_HANDLER_H
