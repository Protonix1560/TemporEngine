
#ifndef LIB_MAT_CONTIGUOUS_LAYOUT_HPP_
#define LIB_MAT_CONTIGUOUS_LAYOUT_HPP_

#include "mat/interval_union.hpp"

#include <concepts>
#include <iterator>
#include <type_traits>
#include <vector>
#include <cassert>
#include <ranges>
#include <cstddef>


template <std::ranges::range C> using range_const_iterator_t = decltype(std::ranges::cbegin(std::declval<C&>()));

template <typename C> concept range_has_reverse_iterator = std::ranges::range<C> && requires(C& c) {
    std::ranges::rbegin(c);
    std::ranges::rend(c);
};

template <std::ranges::range C> requires range_has_reverse_iterator<C> using range_reverse_iterator_t = decltype(std::ranges::rbegin(std::declval<C&>()));
template <std::ranges::range C> requires range_has_reverse_iterator<C> using range_reverse_const_iterator_t = decltype(std::ranges::crbegin(std::declval<C&>()));

template <typename C>
concept range_supports_insert_erase =
    std::ranges::range<C> && std::ranges::random_access_range<C> &&
    std::ranges::random_access_range<const C> && std::ranges::sized_range<C> &&
    requires(C& c, range_const_iterator_t<C>& it, std::ranges::range_value_t<C>& v, std::ranges::range_size_t<C>& n) {
        { c.insert(it, n, v) } -> std::same_as<std::ranges::iterator_t<C>>;
        { c.insert(it, v) } -> std::same_as<std::ranges::iterator_t<C>>;
        { c.erase(it, it) } -> std::same_as<std::ranges::iterator_t<C>>;
        { c.erase(it) } -> std::same_as<std::ranges::iterator_t<C>>;
        { c.clear() } -> std::same_as<void>;
    };

template <typename C, typename It>
concept range_supports_range_insert =
    range_supports_insert_erase<C> && std::input_or_output_iterator<It> &&
    requires(C& c, range_const_iterator_t<C>& it, It first, It last) {
        { c.insert(it, first, last) } -> std::same_as<std::ranges::iterator_t<C>>;
    };

template <typename C>
concept range_supports_memory_management = std::ranges::range<C> && requires(C& c, std::ranges::range_size_t<C> n) {
    { c.shrink_to_fit() } -> std::same_as<void>;
    { c.capacity() } -> std::same_as<std::ranges::range_size_t<C>>;
    { c.reserve(n) } -> std::same_as<void>;
};

template <typename C>
concept range_iterator_not_proxy = std::ranges::range<C> && requires(std::ranges::iterator_t<C>& it, range_const_iterator_t<C>& cit) {
    { *it } -> std::same_as<std::ranges::range_value_t<C>&>;
    { *cit } -> std::same_as<const std::ranges::range_value_t<C>&>;
};

template <typename C>
concept range_elements_indexable = std::ranges::range<C> && requires(C& c, const C& cc, std::ranges::range_size_t<C>& i) {
    { c[i] } -> std::same_as<std::ranges::range_value_t<C>&>;
    { cc[i] } -> std::same_as<const std::ranges::range_value_t<C>&>;
};

template <typename C, typename K>
concept range_elements_type_gettable = std::ranges::range<C> && requires(C& c, const C& cc) {
    { c.template get<K>() } -> std::same_as<std::ranges::range_value_t<C>&>;
    { cc.template get<K>() } -> std::same_as<const std::ranges::range_value_t<C>&>;
    { c.template get_iter<K>() } -> std::same_as<std::ranges::iterator_t<C>>;
    { cc.template get_iter<K>() } -> std::same_as<range_const_iterator_t<C>>;
};

template <typename C, size_t I>
concept range_elements_index_gettable = std::ranges::range<C> && requires(C& c, const C& cc) {
    { c.template get<I>() } -> std::same_as<std::ranges::range_value_t<C>&>;
    { cc.template get<I>() } -> std::same_as<const std::ranges::range_value_t<C>&>;
    { c.template get_iter<I>() } -> std::same_as<std::ranges::iterator_t<C>>;
    { cc.template get_iter<I>() } -> std::same_as<range_const_iterator_t<C>>;
};

template <typename B, typename C = std::vector<mat::interval<B>>>
requires (
    std::is_arithmetic_v<B> &&
    std::same_as<mat::interval<B>, std::ranges::range_value_t<C>> &&
    range_iterator_not_proxy<C> &&
    std::ranges::bidirectional_range<C>
)
class contiguous_layout {
    private:
        C m_data;

    public:
        using const_iterator = range_const_iterator_t<C>;
        using difference_type = std::ranges::range_difference_t<C>;
        using boundary_type = B;
        using size_type = std::ranges::range_size_t<C>;

        constexpr contiguous_layout() = default;
        constexpr contiguous_layout(const contiguous_layout& l) = default;
        constexpr contiguous_layout(contiguous_layout&& l) = default;

        constexpr const_iterator begin() const { return std::ranges::cbegin(m_data); }
        constexpr const_iterator cbegin() { return std::ranges::cbegin(m_data); }
        constexpr auto rbegin() const requires(range_has_reverse_iterator<C>) { return std::ranges::crbegin(m_data); }
        constexpr auto crbegin() requires(range_has_reverse_iterator<C>) { return std::ranges::crbegin(m_data); }

        constexpr const_iterator end() const { return std::ranges::cend(m_data); }
        constexpr const_iterator cend() { return std::ranges::cend(m_data); }
        constexpr auto rend() const requires(range_has_reverse_iterator<C>) { return std::ranges::crend(m_data); }
        constexpr auto crend() requires(range_has_reverse_iterator<C>) { return std::ranges::crend(m_data); }

        constexpr const mat::interval<B>& front() const { return *begin(); }
        constexpr const mat::interval<B>& back() const { return *std::prev(end()); }

        constexpr const mat::interval<B>& operator[](size_type i) const requires(range_elements_indexable<C>) { return m_data[i]; }

        template <typename K> constexpr const mat::interval<B>& get() const requires(range_elements_type_gettable<C, K>) { return m_data.template get<K>(); }
        template <typename K> constexpr const auto get_iter() const requires(range_elements_type_gettable<C, K>) { return m_data.template get_iter<K>(); }

        template <size_t I> constexpr const mat::interval<B>& get() const requires(range_elements_index_gettable<C, I>) { return m_data.template get<I>(); }
        template <size_t I> constexpr const auto get_iter() const requires(range_elements_index_gettable<C, I>) { return m_data.template get_iter<I>(); }

        constexpr B length() const {
            if (std::ranges::empty(m_data)) return 0;
            return std::prev(end())->set_end();
        }

        constexpr size_type size() const { return std::ranges::size(m_data); }

        constexpr const_iterator insert(const_iterator pos, B size) requires(range_supports_insert_erase<C>) {
            assert(size >= B{});
            assert(size <= std::numeric_limits<B>::max() - length());
            auto it = m_data.insert(pos, {size});
            if (it != std::ranges::begin(m_data)) it->set_offset(std::prev(it)->set_end());
            for (auto jt = std::next(it); jt != std::ranges::end(m_data); jt++) (*jt) >>= size;
            return it;
        }

        template <typename It>
        requires (std::input_iterator<It> && !std::forward_iterator<It> && requires(It& it) {
            { *it } -> std::convertible_to<B>;
        })
        constexpr const_iterator insert(const_iterator pos, It begin, It end) requires(range_supports_insert_erase<C> && range_supports_range_insert<C, It>) {
            size_type prev_size = std::ranges::size(m_data);
            B old_length = length();
            auto it = m_data.insert(pos, begin, end);
            size_type n = std::ranges::size(m_data) - prev_size;
            if (n == 0) return it;
            assert(n <= std::numeric_limits<difference_type>::max());
            assert(it->length() >= B{});
            assert(it->length() <= std::numeric_limits<B>::max());
            if (it != std::ranges::begin(m_data)) it->set_offset(std::prev(it)->set_end());
            B inserted_size = it->length();
            for (auto jt = std::next(it); jt != it + static_cast<difference_type>(n); jt++) {
                jt->set_offset(std::prev(jt)->set_end());
                assert(jt->length() >= B{});
                assert(jt->length() <= std::numeric_limits<B>::max() - inserted_size);
                inserted_size += jt->length();
            }
            assert(inserted_size <= std::numeric_limits<B>::max() - old_length);
            for (auto jt = it + static_cast<difference_type>(n); jt != std::ranges::end(m_data); jt++) (*jt) >>= inserted_size;
            return it;
        }

        template <std::forward_iterator It>
        requires requires(It& it) {
            { *it } -> std::convertible_to<B>;
        }
        constexpr const_iterator insert(const_iterator pos, It begin, It end) requires(
            range_supports_insert_erase<C> && range_supports_range_insert<C, It>
        ) {
            size_type n = std::distance(begin, end);
            if (n == 0) return pos;
            assert(n <= std::numeric_limits<difference_type>::max());
            B inserted_size = {};
            for (auto jt = begin; jt != end; jt++) {
                assert(*jt >= B{});
                assert(*jt <= std::numeric_limits<B>::max() - inserted_size);
                inserted_size += *jt;
            }
            assert(inserted_size <= std::numeric_limits<B>::max() - length());
            auto it = m_data.insert(pos, begin, end);
            if (it != std::ranges::begin(m_data)) it->set_offset(std::prev(it)->set_end());
            for (auto jt = std::next(it); jt != it + static_cast<difference_type>(n); jt++) jt->set_offset(std::prev(jt)->set_end());
            for (auto jt = it + static_cast<difference_type>(n); jt != std::ranges::end(m_data); jt++) (*jt) >>= inserted_size;
            return it;
        }

        constexpr const_iterator insert(const_iterator pos, size_type n, B value) requires(range_supports_insert_erase<C>) {
            assert(value >= B{});
            assert(value <= std::numeric_limits<B>::max());
            if (n == 0) return pos;
            assert(n <= std::numeric_limits<difference_type>::max());
            B old_length = length();
            auto it = m_data.insert(pos, n, {value});
            if (it != std::ranges::begin(m_data)) it->set_offset(std::prev(it)->set_end());
            B inserted_size = value;
            for (auto jt = std::next(it); jt != it + static_cast<difference_type>(n); jt++) {
                jt->set_offset(std::prev(jt)->set_end());
                assert(jt->size() <= std::numeric_limits<B>::max() - inserted_size);
                inserted_size += jt->length();
            }
            assert(inserted_size <= std::numeric_limits<B>::max() - old_length);
            for (auto jt = it + static_cast<difference_type>(n); jt != std::ranges::end(m_data); jt++) (*jt) >>= inserted_size;
            return it;
        }

        constexpr const_iterator erase(const_iterator pos) requires(range_supports_insert_erase<C>) {
            B size = pos->length();
            auto it = m_data.erase(pos);
            for (auto jt = it; jt != std::ranges::end(m_data); jt++) (*jt) <<= size;
            return it;
        }

        constexpr const_iterator erase(const_iterator begin, const_iterator end) requires(range_supports_insert_erase<C>) {
            B inserted_size = {};
            for (auto jt = begin; jt != end; jt++) inserted_size += jt->length();
            assert(inserted_size <= std::numeric_limits<B>::max() - length());
            auto it = m_data.erase(begin, end);
            for (auto jt = it; jt != std::ranges::end(m_data); jt++) (*jt) <<= inserted_size;
            return it;
        }

        constexpr void resize(const_iterator pos, B new_size) requires(std::ranges::random_access_range<C> && std::ranges::random_access_range<const C>) {
            assert(new_size >= B{});
            assert(new_size <= std::numeric_limits<B>::max() - length());
            if (new_size == pos->length()) return;
            auto it = std::ranges::begin(m_data) + static_cast<std::ranges::range_difference_t<C>>(pos - begin());
            auto old_size = it->length();
            *it = mat::interval<B>{it->set_begin(), it->set_begin() + new_size};
            for (auto jt = std::next(it); jt != std::ranges::end(m_data); jt++) {
                if (new_size > old_size) (*jt) >>= (new_size - old_size);
                else (*jt) <<= (old_size - new_size);
            }
        }

        constexpr void push_back(B value) requires(range_supports_insert_erase<C>) { insert(end(), value); }
        constexpr void push_front(B value) requires(range_supports_insert_erase<C>) { insert(begin(), value); }

        constexpr void clear() requires(range_supports_insert_erase<C>) { m_data.clear(); }

        constexpr void reserve(size_type n) requires(range_supports_memory_management<C>) { m_data.reserve(n); }
        constexpr void shrink_to_fit() requires(range_supports_memory_management<C>) { m_data.shrink_to_fit(); }
        constexpr size_type capacity() const requires(range_supports_memory_management<C>) { return m_data.capacity(); }
};


#endif  // LIB_MAT_CONTIGUOUS_LAYOUT_HPP_
