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

#ifndef TRINITYCORE_FLAT_MAP_H
#define TRINITYCORE_FLAT_MAP_H

#include <algorithm>
#include <functional>
#include <vector>

namespace Trinity::Containers
{
namespace Impl
{
template <bool Multi, typename Key, typename T, typename Compare, typename KeyContainer, typename MappedContainer>
class FlatMapBase;

template <typename KeyIterator, typename MappedIterator>
class FlatMapIterator;

template <typename KeyIterator, typename MappedIterator>
class FlatMapIterator
{
public:
    using iterator_category = std::input_iterator_tag;
    using iterator_concept = std::random_access_iterator_tag;
    using difference_type = std::ptrdiff_t;
    using value_type = std::pair<typename KeyIterator::value_type, typename MappedIterator::value_type>;
    using reference = std::pair<typename KeyIterator::reference, typename MappedIterator::reference>;

private:
    struct PointerProxy
    {
        reference const* operator->() const { return std::addressof(_reference); }
        reference _reference;
    };

    template <bool Multi, typename Key, typename T, typename Compare, typename KeyContainer, typename MappedContainer>
    friend class FlatMapBase;

    template <typename OtherKeyIterator, typename OtherMappedIterator>
    friend class FlatMapIterator;

    explicit FlatMapIterator(KeyIterator keyItr, MappedIterator mappedIterator) : _keyItr(keyItr), _mappedItr(mappedIterator) { }

public:
    using pointer = PointerProxy;

    FlatMapIterator() = default;

    template <std::convertible_to<KeyIterator> OtherKeyIterator, std::convertible_to<MappedIterator> OtherMappedIterator>
    FlatMapIterator(FlatMapIterator<OtherKeyIterator, OtherMappedIterator> const& other) : _keyItr(other._keyItr), _mappedItr(other._mappedItr) { }

    reference operator*() const { return reference{ *_keyItr, *_mappedItr }; }

    pointer operator->() const { return pointer{ **this }; }

    FlatMapIterator& operator+=(difference_type const offset)
    {
        _keyItr += offset;
        _mappedItr += offset;
        return *this;
    }

    FlatMapIterator& operator-=(difference_type const offset)
    {
        _keyItr -= offset;
        _mappedItr -= offset;
        return *this;
    }

    FlatMapIterator operator+(difference_type const offset) const
    {
        FlatMapIterator tmp = *this;
        tmp += offset;
        return tmp;
    }

    FlatMapIterator operator-(difference_type const offset) const
    {
        FlatMapIterator tmp = *this;
        tmp -= offset;
        return tmp;
    }

    difference_type operator-(FlatMapIterator const& right) const
    {
        return _keyItr - right._keyItr;
    }

    FlatMapIterator& operator++()
    {
        return *this += 1;
    }

    FlatMapIterator operator++(int)
    {
        return *this + 1;
    }

    FlatMapIterator& operator--()
    {
        return *this -= 1;
    }

    FlatMapIterator operator--(int)
    {
        return *this - 1;
    }

    reference operator[](difference_type const offset) const
    {
        return *(*this + offset);
    }

    bool operator==(FlatMapIterator const& right) const { return _keyItr == right._keyItr; }

    auto operator<=>(FlatMapIterator const& right) const { return _keyItr <=> right._keyItr; }

private:
    KeyIterator _keyItr;
    MappedIterator _mappedItr;
};

template <bool Multi, typename Key, typename T, typename Compare, typename KeyContainer, typename MappedContainer>
class FlatMapBase
{
    static constexpr bool is_transparent = requires { typename Compare::is_transparent; };

public:
    using value_type = std::pair<Key, T>;
    using iterator = FlatMapIterator<typename KeyContainer::const_iterator, typename MappedContainer::iterator>;
    using const_iterator = FlatMapIterator<typename KeyContainer::const_iterator, typename MappedContainer::const_iterator>;
    using insert_result = std::conditional_t<Multi, iterator, std::pair<iterator, bool>>;

    bool empty() const { return _keys.empty(); }
    auto size() const { return _keys.size(); }

    auto begin() { return iterator(_keys.cbegin(), _values.begin()); }
    auto begin() const { return const_iterator(_keys.cbegin(), _values.cbegin()); }

    auto end() { return iterator(_keys.cend(), _values.end()); }
    auto end() const { return const_iterator(_keys.cend(), _values.cend()); }

    KeyContainer const& keys() const { return this->_keys; }
    MappedContainer const& values() const { return this->_values; }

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
        auto itr = this->find_key(key);
        return const_iterator(itr, this->mapped_itr_for_key(itr));
    }

    auto find(Key const& key)
    {
        auto itr = this->find_key(key);
        return iterator(itr, this->mapped_itr_for_key(itr));
    }

    template <typename OtherKey>
    auto find(OtherKey const& key) const requires is_transparent
    {
        auto itr = this->find_key(key);
        return const_iterator(itr, this->mapped_itr_for_key(itr));
    }

    template <typename OtherKey>
    auto find(OtherKey const& key) requires is_transparent
    {
        auto itr = this->find_key(key);
        return iterator(itr, this->mapped_itr_for_key(itr));
    }

    auto equal_range(Key const& key) const
    {
        auto keyRange = this->equal_range_keys(key);
        return std::pair(const_iterator(keyRange.first, this->mapped_itr_for_key(keyRange.first)),
            const_iterator(keyRange.second, this->mapped_itr_for_key(keyRange.second)));
    }

    auto equal_range(Key const& key)
    {
        auto keyRange = this->equal_range_keys(key);
        return std::pair(iterator(keyRange.first, this->mapped_itr_for_key(keyRange.first)),
            iterator(keyRange.second, this->mapped_itr_for_key(keyRange.second)));
    }

    template <typename OtherKey>
    auto equal_range(OtherKey const& key) const requires is_transparent
    {
        auto keyRange = this->equal_range_keys(key);
        return std::pair(const_iterator(keyRange.first, this->mapped_itr_for_key(keyRange.first)),
            const_iterator(keyRange.second, this->mapped_itr_for_key(keyRange.second)));
    }

    template <typename OtherKey>
    auto equal_range(OtherKey const& key) requires is_transparent
    {
        auto keyRange = this->equal_range_keys(key);
        return std::pair(iterator(keyRange.first, this->mapped_itr_for_key(keyRange.first)),
            iterator(keyRange.second, this->mapped_itr_for_key(keyRange.second)));
    }

    template <class KeyArg, class... MappedArgs>
    insert_result try_emplace(KeyArg&& key, MappedArgs&&... args)
    {
        auto compare = Compare();
        auto begin = this->_keys.begin();
        auto end = this->_keys.end();
        if constexpr (Multi)
        {
            auto itr = std::upper_bound(begin, end, key, compare);
            auto mappedItr = this->mapped_itr_for_key(itr);

            itr = this->_keys.emplace(itr, std::forward<KeyArg>(key));
            mappedItr = this->_values.emplace(mappedItr, std::forward<MappedArgs>(args)...);
            return iterator(itr, mappedItr);
        }
        else
        {
            auto itr = std::lower_bound(begin, end, key, compare);
            auto mappedItr = this->mapped_itr_for_key(itr);

            if (itr != end && !compare(key, *itr))
                return { iterator(itr, mappedItr), false };

            itr = this->_keys.emplace(itr, std::forward<KeyArg>(key));
            mappedItr = this->_values.emplace(mappedItr, std::forward<MappedArgs>(args)...);
            return { iterator(itr, mappedItr), true };
        }
    }

    template <class... Args>
    insert_result emplace(Args&&... args)
    {
        value_type newElement(std::forward<Args>(args)...);
        return this->try_emplace(std::move(newElement.first), std::move(newElement.second));
    }

    insert_result insert(value_type const& value) { return this->emplace(value); }
    insert_result insert(value_type&& value) { return this->emplace(std::move(value)); }

    T& operator[](Key const& key) requires (!Multi)
    {
        return this->try_emplace(key).first->second;
    }

    template <typename OtherKey>
    T& operator[](OtherKey const& key) requires (!Multi && is_transparent)
    {
        return this->try_emplace(key).first->second;
    }

    std::size_t erase(Key const& key)
    {
        if constexpr (!Multi)
        {
            auto itr = this->find(key);
            if (itr._keyItr == this->_keys.end())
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
    auto erase(const_iterator itr) { return iterator(this->_keys.erase(itr._keyItr), this->_values.erase(itr._mappedItr)); }
    auto erase(const_iterator first, const_iterator last) { return iterator(this->_keys.erase(first._keyItr, last._keyItr), this->_values.erase(first._mappedItr, last._mappedItr)); }

    void clear() { this->_keys.clear(); this->_values.clear(); }

    void shrink_to_fit() { this->_keys.shrink_to_fit(); this->_values.shrink_to_fit(); }

    friend auto operator<=>(FlatMapBase const& left, FlatMapBase const& right)
    {
        if constexpr (std::three_way_comparable<typename const_iterator::reference>)
        {
            return std::lexicographical_compare_three_way(left.begin(), left.end(), right.begin(), right.end(), std::compare_three_way());
        }
        else
        {
            return std::lexicographical_compare_three_way(left.begin(), left.end(), right.begin(), right.end(), std::compare_weak_order_fallback);
        }
    }
    friend bool operator==(FlatMapBase const& left, FlatMapBase const& right) = default;

private:
    template <typename OtherKey>
    bool contains_key(OtherKey const& key) const
    {
        return std::binary_search(this->_keys.begin(), this->_keys.end(), key, Compare());
    }

    template <typename OtherKey>
    auto find_key(OtherKey const& key) const
    {
        auto compare = Compare();
        auto end = this->_keys.end();
        auto itr = std::lower_bound(this->_keys.begin(), end, key, compare);
        if (itr != end && compare(key, *itr))
            itr = end;

        return itr;
    }

    template <typename OtherKey>
    auto equal_range_keys(OtherKey const& key) const
    {
        return std::equal_range(this->_keys.begin(), this->_keys.end(), key, Compare());
    }

    typename MappedContainer::iterator mapped_itr_for_key(typename KeyContainer::const_iterator keyItr) { return this->_values.begin() + (keyItr - this->_keys.begin()); }
    typename MappedContainer::const_iterator mapped_itr_for_key(typename KeyContainer::const_iterator keyItr) const { return this->_values.begin() + (keyItr - this->_keys.begin()); }

    KeyContainer _keys;
    MappedContainer _values;
};
}

template <typename Key, typename T, typename Compare = std::less<Key>, typename KeyContainer = std::vector<Key>, typename MappedContainer = std::vector<T>>
class FlatMap : public Impl::FlatMapBase<false, Key, T, Compare, KeyContainer, MappedContainer> { };

template <typename Key, typename T, typename Compare = std::less<Key>, typename KeyContainer = std::vector<Key>, typename MappedContainer = std::vector<T>>
class FlatMultiMap : public Impl::FlatMapBase<true, Key, T, Compare, KeyContainer, MappedContainer> { };
}

#endif // TRINITYCORE_FLAT_MAP_H
