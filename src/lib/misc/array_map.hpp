
#ifndef LIB_MISC_CONSTEVAL_MAP_HPP_
#define LIB_MISC_CONSTEVAL_MAP_HPP_

#include "misc/type_pack.hpp"

#include <cstddef>
#include <array>


template <typename T, typename... Ks>
requires (types_unique_v<Ks...>)
class array_map {
    public:
        using size_type = size_t;
        using difference_type = ptrdiff_t;
        using iterator = std::array<T, sizeof...(Ks)>::iterator;
        using const_iterator = std::array<T, sizeof...(Ks)>::const_iterator;
        using reverse_iterator = std::array<T, sizeof...(Ks)>::reverse_iterator;
        using const_reverse_iterator = std::array<T, sizeof...(Ks)>::const_reverse_iterator;
        using value_type = T;

    private:
        std::array<T, sizeof...(Ks)> m_data;

    public:
        constexpr array_map() noexcept = default;
        constexpr array_map(const array_map& other) noexcept = default;
        constexpr array_map(array_map&& other) noexcept = default;

        template <typename K> constexpr T& get() noexcept { return m_data[types_index_v<K, Ks...>]; }
        template <typename K> constexpr const T& get() const noexcept { return m_data[types_index_v<K, Ks...>]; }
        template <typename K> constexpr auto get_iter() noexcept { return m_data.begin() + types_index_v<K, Ks...>; }
        template <typename K> constexpr auto get_iter() const noexcept { return m_data.begin() + types_index_v<K, Ks...>; }

        template <size_t I> constexpr T& get() noexcept { return m_data[I]; }
        template <size_t I> constexpr const T& get() const noexcept { return m_data[I]; }
        template <size_t I> constexpr auto get_iter() noexcept { return m_data.begin() + I; }
        template <size_t I> constexpr auto get_iter() const noexcept { return m_data.begin() + I; }

        constexpr auto begin() noexcept { return m_data.begin(); }
        constexpr auto begin() const noexcept { return m_data.begin(); }
        constexpr auto cbegin() const noexcept { return m_data.cbegin(); }
        constexpr auto rbegin() noexcept { return m_data.rbegin(); }
        constexpr auto rbegin() const noexcept { return m_data.rbegin(); }
        constexpr auto crbegin() const noexcept { return m_data.crbegin(); }

        constexpr auto end() noexcept { return m_data.end(); }
        constexpr auto end() const noexcept { return m_data.end(); }
        constexpr auto cend() const noexcept { return m_data.cend(); }
        constexpr auto rend() noexcept { return m_data.rend(); }
        constexpr auto rend() const noexcept { return m_data.rend(); }
        constexpr auto crend() const noexcept { return m_data.crend(); }

        constexpr T& operator[](size_type i) noexcept { return m_data[i]; }
        constexpr const T& operator[](size_type i) const noexcept { return m_data[i]; }

        constexpr size_type size() const noexcept { return m_data.size(); }
};


#endif  // LIB_MISC_CONSTEVAL_MAP_HPP_
