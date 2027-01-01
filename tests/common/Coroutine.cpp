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

#include "tc_catch2.h"

#include "Common.h"
#include "Coro/AllOf.h"
#include "Coro/AllocatorImpl.h"
#include "Coro/AsioCompletionHandler.h"
#include "Coro/Awaitable.h"
#include "Coro/AwaitableValue.h"
#include "Coro/CurrentCoroutine.h"
#include "Coro/MultiThreadedExecutor.h"
#include "Coro/Sleep.h"
#include "Coro/Start.h"
#include "Coro/SwitchExecutor.h"
#include "DeadlineTimer.h"
#include "Duration.h"
#include "ExpectedCompletionHandler.h"
#include "IoContext.h"
#include <thread>

class CoroutineFixture
{
public:
    Trinity::unique_trackable_ptr<Trinity::Coro::MultiThreadedExecutor> executor = Trinity::make_unique_trackable<Trinity::Coro::MultiThreadedExecutor>();
    std::variant<bool, std::exception_ptr> testCoroutineStatus = false;
    Trinity::Asio::IoContext timerContext;
    boost::asio::executor_work_guard<Trinity::Asio::IoContextExecutor> timerWorkGuard = boost::asio::make_work_guard(timerContext);
    std::thread timerThread;
    advstd::stop_source cancelSource;

    CoroutineFixture()
    {
        Trinity::Coro::InitializeTimerExecutor(&timerContext);
        timerThread = std::thread([this] { timerContext.run(); });
    }

    ~CoroutineFixture() noexcept(false)
    {
        bool timedOut = !executor->WaitForReadyCoroutinesAndResume(30s);

        timerWorkGuard.reset();
        timerThread.join();
        Trinity::Coro::ShutdownTimerExecutor();

        if (timedOut)
            FAIL("executor->WaitForReadyCoroutinesAndResume(30s) timed out");

        if (std::holds_alternative<std::exception_ptr>(testCoroutineStatus))
            std::rethrow_exception(std::get<std::exception_ptr>(testCoroutineStatus));

        if (!std::get<bool>(testCoroutineStatus))
            FAIL("Test coroutine not finished");
    }

    CoroutineFixture(CoroutineFixture const& other) = delete;
    CoroutineFixture(CoroutineFixture&& other) noexcept = delete;
    CoroutineFixture& operator=(CoroutineFixture const& other) = delete;
    CoroutineFixture& operator=(CoroutineFixture&& other) noexcept = delete;
};

template<std::derived_from<CoroutineFixture> TestFixture>
struct std::coroutine_traits<void, TestFixture&>
{
    struct promise_type : Trinity::Coro::CoroutineExecutionContext
    {
        promise_type(TestFixture& fixture) : CoroutineExecutionContext(std::coroutine_handle<promise_type>::from_promise(*this)),
            _testFixture(fixture)
        {
            CurrentExecutor = fixture.executor->weak_from_this();
            CurrentAllocator = &_allocator;
            CancelToken = fixture.cancelSource.get_token();
            Trinity::Coro::Impl::CurrentAllocator::Set(CurrentAllocator);
        }

        ~promise_type()
        {
            Trinity::Coro::Impl::CurrentAllocator::Set(nullptr);
        }

        void get_return_object() noexcept { }

        std::suspend_never initial_suspend() noexcept { return { }; }

        std::suspend_never final_suspend() noexcept { return { }; }

        void return_void() noexcept
        {
            _testFixture.testCoroutineStatus = true;
            _testFixture.executor->StopWaiting();
        }

        void unhandled_exception() noexcept
        {
            _testFixture.testCoroutineStatus = std::current_exception();
            _testFixture.executor->StopWaiting();
        }

        TestFixture& _testFixture;
        Trinity::Coro::Impl::Allocator _allocator;

        promise_type(promise_type const& other) = delete;
        promise_type(promise_type&& other) noexcept = delete;
        promise_type& operator=(promise_type const& other) = delete;
        promise_type& operator=(promise_type&& other) noexcept = delete;
    };
};

Trinity::Coro::Awaitable<int32> TestCoro1()
{
    co_return 1;
}

// Simulates asio callback posted to io_context that was completes successfully
template <typename CompletionToken>
auto TestAsioCompletion(boost::system::error_code error, CompletionToken&& token, bool* initiated = nullptr)
{
    return boost::asio::async_initiate<CompletionToken, void(boost::system::error_code, std::unique_ptr<int32>, int32)>(
        [error, initiated](auto handler)
        {
            if (initiated)
                *initiated = true;
            std::move(handler)(error, std::make_unique<int32>(42), 7);
        }, token);
}

// Simulates asio callback posted to io_context that was cancelled before it ran (or io_context was stopped)
template <typename CompletionToken>
auto TestAsioAbandonedCompletion(CompletionToken&& token)
{
    return boost::asio::async_initiate<CompletionToken, void()>([](auto /*handler*/) { }, token);
}

TEST_CASE_METHOD(CoroutineFixture, "Coro::Allocator is available to nested coroutines", "[Coroutine][Allocator]")
{
    // test failure is a segfault
    REQUIRE(co_await TestCoro1() == 1);
}

TEST_CASE_METHOD(CoroutineFixture, "Asio::use_coro starts operations only when awaited", "[Coroutine][Asio]")
{
    bool initiated = false;
    auto operation = TestAsioCompletion({}, Trinity::Asio::use_coro, &initiated);
    REQUIRE(initiated == false);
    auto [e, val1, val2] = co_await std::move(operation);
    REQUIRE(initiated);
    REQUIRE(*val1 == 42);
}

TEST_CASE_METHOD(CoroutineFixture, "Asio::use_coro executes posted functions and resumes on the coroutine executor", "[Coroutine][Asio]")
{
    std::thread::id coroutineThread = std::this_thread::get_id();
    bool ranOnIoThread = false;
    auto result = co_await Trinity::Asio::post(timerContext.get_executor(), Trinity::Asio::use_coro([&]
    {
        ranOnIoThread = std::this_thread::get_id() == timerThread.get_id();
        return std::make_unique<int32>(42);
    }));

    REQUIRE(*result == 42);
    REQUIRE(ranOnIoThread);
    REQUIRE(std::this_thread::get_id() == coroutineThread);
    REQUIRE((co_await Trinity::Coro::CurrentExecutor).lock().get() == executor.get());

    REQUIRE_THROWS_AS(co_await Trinity::Asio::post(timerContext.get_executor(), Trinity::Asio::use_coro([]() -> int32
    {
        throw std::runtime_error("test failure");
    })), std::runtime_error);
}

TEST_CASE_METHOD(CoroutineFixture, "Asio::use_coro composes with Asio::as_expected for completion errors", "[Coroutine][Asio]")
{
    auto result = co_await TestAsioCompletion({}, Trinity::Asio::as_expected(Trinity::Asio::use_coro));
    REQUIRE(result.has_value());
    REQUIRE(*std::get<0>(*result) == 42);
    REQUIRE(std::get<1>(*result) == 7);

    boost::system::error_code error = boost::asio::error::operation_aborted;
    auto failed = co_await TestAsioCompletion(error, Trinity::Asio::as_expected(Trinity::Asio::use_coro));
    REQUIRE_FALSE(failed.has_value());
    REQUIRE(failed.error() == error);

    auto mapped = co_await TestAsioCompletion({}, Trinity::Asio::as_expected(Trinity::Asio::use_coro(
        [offset = std::make_unique<int32>(3) /*unique_ptr tests move-only captures*/](std::expected<std::tuple<std::unique_ptr<int32>, int32>, boost::system::error_code> const& value)
        {
            return *std::get<0>(*value) + std::get<1>(*value) + *offset;
        })));
    REQUIRE(mapped == 52);
}

TEST_CASE_METHOD(CoroutineFixture, "Asio::use_coro supports plain and timer completions", "[Coroutine][Asio]")
{
    auto [e, val1, val2] = co_await TestAsioCompletion({}, Trinity::Asio::use_coro);
    REQUIRE_FALSE(e);
    REQUIRE(*val1 == 42);
    REQUIRE(val2 == 7);

    co_await Trinity::Asio::post(timerContext.get_executor(), Trinity::Asio::use_coro);

    Trinity::Asio::DeadlineTimer timer(timerContext, 1ms);
    auto result = co_await timer.async_wait(Trinity::Asio::as_expected(Trinity::Asio::use_coro));
    REQUIRE(result.has_value());
}

TEST_CASE_METHOD(CoroutineFixture, "Asio::use_coro rethrows exceptions", "[Coroutine][Asio]")
{
    bool caught = false;
    try
    {
        co_await Trinity::Asio::post(timerContext.get_executor(), Trinity::Asio::use_coro([]
        {
            throw std::runtime_error("test failure");
        }));
    }
    catch (std::runtime_error const&)
    {
        caught = true;
    }
    REQUIRE(caught);
}

TEST_CASE_METHOD(CoroutineFixture, "Asio::use_coro throws on cancelled asio operations", "[Coroutine][Asio]")
{
    REQUIRE_THROWS_WITH(co_await TestAsioAbandonedCompletion(Trinity::Asio::use_coro), Catch::Matchers::ContainsSubstring("asio operation cancelled"));
}

TEST_CASE_METHOD(CoroutineFixture, "Asio::use_coro supports cancellation after asio operation completes", "[Coroutine][Asio]")
{
    bool ran = false;
    bool cancelled = false;
    try
    {
        co_await Trinity::Asio::post(timerContext.get_executor(), Trinity::Asio::use_coro([&]
        {
            ran = true;
            cancelSource.request_stop();
        }));
    }
    catch (Trinity::Coro::CancelledException const&)
    {
        cancelled = true;
    }
    REQUIRE(ran);
    REQUIRE(cancelled);
}

TEST_CASE_METHOD(CoroutineFixture, "Coro::AwaitableValue resumes coroutine after obtaining value", "[Coroutine][AwaitableValue]")
{
    Trinity::Coro::AwaitableValue<int32> asyncValue;

    std::thread thrd([&asyncValue]
    {
        std::this_thread::sleep_for(0.5s);
        asyncValue.set_value(1);
    });

    int32 result = co_await asyncValue;

    thrd.join();

    REQUIRE(result == 1);
}

TEST_CASE_METHOD(CoroutineFixture, "Coro::AwaitableValue doesn't suspend coroutine when value is ready before co_await", "[Coroutine][AwaitableValue]")
{
    Trinity::Coro::AwaitableValue<int32> asyncValue;

    asyncValue.set_value(1);

    int32 result = co_await asyncValue;

    REQUIRE(result == 1);
}

TEST_CASE_METHOD(CoroutineFixture, "Coro::CurrentExecutor returns current executor associated with coroutine", "[Coroutine][AwaitableValue]")
{
    Trinity::unique_weak_ptr<Trinity::Coro::Executor> result = co_await Trinity::Coro::CurrentExecutor;

    REQUIRE(result.lock().get() == executor.get());
}

TEST_CASE("Coro::Start starts a new coroutine", "[Coroutine][Start]")
{
    Trinity::unique_trackable_ptr<Trinity::Coro::MultiThreadedExecutor> executor = Trinity::make_unique_trackable<Trinity::Coro::MultiThreadedExecutor>();
    bool executed = false;

    Trinity::Coro::Start(*executor, [&executor, &executed]() -> Trinity::Coro::Awaitable<void>
    {
        executed = true;
        executor->StopWaiting();
        co_return;
    });

    REQUIRE(executor->WaitForReadyCoroutinesAndResume(30s));
    REQUIRE(executed);
}

TEST_CASE("Coro::Start allows cancelling coroutines on initial suspend", "[Coroutine][Start]")
{
    Trinity::unique_trackable_ptr<Trinity::Coro::MultiThreadedExecutor> executor = Trinity::make_unique_trackable<Trinity::Coro::MultiThreadedExecutor>();
    advstd::stop_source cancelSource;

    Trinity::Coro::Start(*executor, [&executor]() -> Trinity::Coro::Awaitable<void>
    {
        executor->StopWaiting();
        co_return;
    }, cancelSource.get_token());

    cancelSource.request_stop();

    REQUIRE(executor->WaitForReadyCoroutinesAndResume(3s) == false);
}

TEST_CASE("Coro::Start allows cancelling coroutines in progress", "[Coroutine][Start]")
{
    Trinity::unique_trackable_ptr<Trinity::Coro::MultiThreadedExecutor> executor = Trinity::make_unique_trackable<Trinity::Coro::MultiThreadedExecutor>();
    advstd::stop_source cancelSource;

    Trinity::Coro::Start(*executor, [&executor, &cancelSource]() -> Trinity::Coro::Awaitable<void>
    {
        cancelSource.request_stop();
        co_await TestCoro1();
        executor->StopWaiting();
        co_return;
    }, cancelSource.get_token());

    REQUIRE(executor->WaitForReadyCoroutinesAndResume(3s) == false);
}

TEST_CASE("Coro::CoroutineExecutionContext cancellation caused by destroyed executor frees all coroutine frames", "[Coroutine][CoroutineExecutionContext]")
{
    // trivial test-only executor that is safe to destroy while ResumeReadyCoroutines is still executing
    class SimpleExecutor : public Trinity::Coro::Executor
    {
    public:
        void QueueCompletion(Trinity::Coro::CoroutineExecutionContext* context) override { Coro = context; }

        void ResumeReadyCoroutines() { if (Trinity::Coro::CoroutineExecutionContext* coro = std::exchange(Coro, nullptr)) coro->Resume(); }

        Trinity::Coro::CoroutineExecutionContext* Coro = nullptr;
    };

    Trinity::unique_trackable_ptr<SimpleExecutor> executor = Trinity::make_unique_trackable<SimpleExecutor>();

    std::shared_ptr<bool> counter = std::make_shared<bool>();
    std::array<std::size_t, 2> useCounts = { };

    Trinity::Coro::Start(*executor, [&executor, counter, &useCounts]() -> Trinity::Coro::Awaitable<void>
    {
        useCounts[0] = counter.use_count();
        co_await [](auto& executorPtr, std::array<std::size_t, 2>& useCounts, std::shared_ptr<bool> counter) -> Trinity::Coro::Awaitable<void>
        {
            useCounts[1] = counter.use_count();
            executorPtr.reset();
            co_return;
        }(executor, useCounts, counter);
        co_return;
    });

    TimePoint timeout = TimePoint::clock::now() + 3s;
    while (executor && TimePoint::clock::now() < timeout)
        executor->ResumeReadyCoroutines();

    REQUIRE(executor == nullptr);
    REQUIRE(useCounts[0] == 2);         // inside coroutine
    REQUIRE(useCounts[1] == 3);         // inside nested coroutine
    REQUIRE(counter.use_count() == 1);  // after coroutine destroyed
}

TEST_CASE_METHOD(CoroutineFixture, "Coro::SwitchToExecutor changes executor associated with coroutine", "[Coroutine][SwitchToExecutor]")
{
    Trinity::unique_trackable_ptr<Trinity::Coro::MultiThreadedExecutor> otherExecutor = Trinity::make_unique_trackable<Trinity::Coro::MultiThreadedExecutor>();
    std::thread otherExecutorThread([&otherExecutor] { otherExecutor->WaitForReadyCoroutinesAndResume(30s); });

    co_await Trinity::Coro::SwitchToExecutor(*otherExecutor);

    auto current = co_await Trinity::Coro::CurrentExecutor;

    REQUIRE(current.lock().get() == otherExecutor.get());

    co_await Trinity::Coro::SwitchToExecutor(*executor);

    current = co_await Trinity::Coro::CurrentExecutor;

    REQUIRE(current.lock().get() == executor.get());

    otherExecutor->StopWaiting();
    otherExecutorThread.join();
}

TEST_CASE_METHOD(CoroutineFixture, "Coro::SleepFor delays coroutine", "[Coroutine][Sleep]")
{
    Seconds sleepDuration = 1s;

    TimePoint start = TimePoint::clock::now();

    co_await Trinity::Coro::SleepFor(sleepDuration);

    TimePoint now = TimePoint::clock::now();

    REQUIRE(now >= start + sleepDuration);
}

TEST_CASE_METHOD(CoroutineFixture, "Coro::SleepUntil delays coroutine", "[Coroutine][Sleep]")
{
    Seconds sleepDuration = 1s;

    TimePoint expiry = TimePoint::clock::now() + sleepDuration;

    co_await Trinity::Coro::SleepUntil(expiry);

    TimePoint now = TimePoint::clock::now();

    REQUIRE(now >= expiry);
}

TEST_CASE_METHOD(CoroutineFixture, "Coro::AllOf starts all awaitables at the same time and finishes when all are done", "[Coroutine][AllOf]")
{
    bool startedFlags[3] = { };

    auto testCoro = [&]<typename T>(std::size_t flagIndex, std::type_identity<T>) -> Trinity::Coro::Awaitable<T>
    {
        startedFlags[flagIndex] = true;
        co_await Trinity::Coro::SleepFor(100ms);
        REQUIRE(std::ranges::contains(startedFlags, false) == false);

        if constexpr (std::is_same_v<T, void>)
            co_return;
        else
            co_return static_cast<T>(flagIndex);
    };

    Trinity::Coro::Awaitable<std::size_t> coro1 = testCoro(0, std::type_identity<std::size_t>());
    Trinity::Coro::Awaitable<std::size_t> coro2 = testCoro(1, std::type_identity<std::size_t>());
    Trinity::Coro::Awaitable<void> coro3 = testCoro(2, std::type_identity<void>());

    auto allOf = co_await Trinity::Coro::AllOf(coro1, std::move(coro2), coro3);

    using AllResultOfTuple = decltype(allOf);
    STATIC_REQUIRE(std::tuple_size_v<AllResultOfTuple> == 2);
    STATIC_REQUIRE(std::is_lvalue_reference_v<std::tuple_element_t<0, AllResultOfTuple>>);
    STATIC_REQUIRE(std::is_reference_v<std::tuple_element_t<1, AllResultOfTuple>> == false);
    REQUIRE(std::get<0>(allOf) == 0);
    REQUIRE(std::get<1>(allOf) == 1);
}

TEST_CASE_METHOD(CoroutineFixture, "Coro::AllOf rethrows exception from one of its nested awaitables", "[Coroutine][AllOf]")
{
    bool startedFlags[3] = { };

    auto testCoro = [&]<typename T>(std::size_t flagIndex, std::type_identity<T>, bool throws = false) -> Trinity::Coro::Awaitable<T>
    {
        startedFlags[flagIndex] = true;
        co_await Trinity::Coro::SleepFor(100ms);
        REQUIRE(std::ranges::contains(startedFlags, false) == false);

        if (throws)
            throw std::runtime_error("Controlled failure");

        if constexpr (std::is_same_v<T, void>)
            co_return;
        else
            co_return flagIndex;
    };

    Trinity::Coro::Awaitable<std::size_t> coro1 = testCoro(0, std::type_identity<std::size_t>());
    Trinity::Coro::Awaitable<std::size_t> coro2 = testCoro(1, std::type_identity<std::size_t>());
    Trinity::Coro::Awaitable<void> coro3 = testCoro(2, std::type_identity<void>(), true);

    REQUIRE_THROWS_WITH(co_await Trinity::Coro::AllOf(coro1, std::move(coro2), coro3), Catch::Matchers::ContainsSubstring("Controlled failure"));
}

TEST_CASE_METHOD(CoroutineFixture, "Coro::AllOf propagates cancellation from/to nested awaitables", "[Coroutine][AllOf]")
{
    auto testCoro = [&](bool cancels = false) -> Trinity::Coro::Awaitable<int32>
    {
        if (cancels)
            cancelSource.request_stop();

        co_await Trinity::Coro::SleepFor(100ms);

        co_return 1;
    };

    REQUIRE_THROWS_WITH(co_await Trinity::Coro::AllOf(testCoro(), testCoro(true)), Catch::Matchers::ContainsSubstring("Coroutine cancellation requested"));
}

TEST_CASE_METHOD(CoroutineFixture, "Coro:: cancellation works inside entry point function", "[Coroutine][AllOf]")
{
    cancelSource.request_stop();

    REQUIRE_THROWS_WITH(co_await Trinity::Coro::SleepFor(100ms), Catch::Matchers::ContainsSubstring("Coroutine cancellation requested"));
}
