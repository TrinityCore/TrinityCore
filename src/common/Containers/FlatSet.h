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

#ifndef TRINITYCORE_FLAT_SET_H
#define TRINITYCORE_FLAT_SET_H

#include <algorithm>
#include <functional>
#include <vector>

namespace Trinity::Containers
{
namespace Impl
{
template <bool Multi, class Key, class Compare, class KeyContainer>
class FlatSetBase
{
    static constexpr bool is_transparent = requires { typename Compare::is_transparent; };

public:
    using iterator = typename KeyContainer::const_iterator;
    using const_iterator = typename KeyContainer::const_iterator;
    using insert_result = std::conditional_t<Multi, iterator, std::pair<iterator, bool>>;

    bool empty() const { return _storage.empty(); }
    auto size() const { return _storage.size(); }

    auto begin() const { return _storage.begin(); }

    auto end() const { return _storage.end(); }

    bool contains(Key const& key) const
    {
        return this->contains_key(key);
    }

    template <typename OtherKey>
    bool contains(OtherKey const& key) const requires is_transparent
    {
        return this->contains_key(key);
    }

    auto find(Key const& key) const
    {
        return this->find_key(key);
    }

    template <typename OtherKey>
    auto find(OtherKey const& key) const requires is_transparent
    {
        return this->find_key(key);
    }

    auto equal_range(Key const& key) const
    {
        return this->equal_range_keys(key);
    }

    template <typename OtherKey>
    auto equal_range(OtherKey const& key) const requires is_transparent
    {
        return this->equal_range_keys(key);
    }

    template <class... Args>
    insert_result emplace(Args&&... args)
    {
        Key newElement(std::forward<Args>(args)...);
        auto compare = Compare();
        auto end = this->end();
        if constexpr (Multi)
        {
            auto itr = std::upper_bound(this->begin(), end, newElement, compare);
            return this->_storage.emplace(itr, std::move(newElement));
        }
        else
        {
            auto itr = std::lower_bound(this->begin(), end, newElement, compare);
            if (itr != end && !compare(newElement, *itr))
                return { itr, false };

            return { this->_storage.emplace(itr, std::move(newElement)), true };
        }
    }

    insert_result insert(Key const& key) { return this->emplace(key); }
    insert_result insert(Key&& key) { return this->emplace(std::move(key)); }

    std::size_t erase(Key const& key)
    {
        if constexpr (!Multi)
        {
            auto itr = this->find(key);
            if (itr == this->end())
                return 0;

            this->erase(itr);
            return 1;
        }
        else
        {
            auto range = this->equal_range(key);
            std::size_t count = std::distance(range.first, range.second);
            this->erase(range.first, range.second);
            return count;
        }
    }
    auto erase(const_iterator itr) { return this->_storage.erase(itr); }
    auto erase(const_iterator first, const_iterator last) { return this->_storage.erase(first, last); }

    void clear() { this->_storage.clear(); }

    void shrink_to_fit() { this->_storage.shrink_to_fit(); }

    friend auto operator<=>(FlatSetBase const& left, FlatSetBase const& right) { return left._storage <=> right._storage; }
    friend bool operator==(FlatSetBase const& left, FlatSetBase const& right) = default;

private:
    template <typename OtherKey>
    bool contains_key(OtherKey const& key) const
    {
        return std::binary_search(this->_storage.begin(), this->_storage.end(), key, Compare());
    }

    template <typename OtherKey>
    auto find_key(OtherKey const& value) const
    {
        auto compare = Compare();
        auto end = this->end();
        auto itr = std::lower_bound(this->begin(), end, value, compare);
        if (itr != end && compare(value, *itr))
            itr = end;

        return itr;
    }

    template <typename OtherKey>
    auto equal_range_keys(OtherKey const& key) const
    {
        return std::equal_range(this->_storage.begin(), this->_storage.end(), key, Compare());
    }

    KeyContainer _storage;
};
}

template <class Key, class Compare = std::less<Key>, class KeyContainer = std::vector<Key>>
class FlatSet : public Impl::FlatSetBase<false, Key, Compare, KeyContainer> { };

template <class Key, class Compare = std::less<Key>, class KeyContainer = std::vector<Key>>
class FlatMultiSet : public Impl::FlatSetBase<true, Key, Compare, KeyContainer> { };
}

#endif // TRINITYCORE_FLAT_SET_H
