
#ifndef LIB_MISC_TYPE_PACK_HPP_
#define LIB_MISC_TYPE_PACK_HPP_

#include <type_traits>
#include <cstddef>


template<typename... Ts>
struct types_unique : std::true_type {};

template<typename T, typename... Rest>
struct types_unique<T, Rest...> : std::bool_constant<(!std::is_same_v<T, Rest> && ...) && types_unique<Rest...>::value> {};

template <typename ... Ts>
inline constexpr bool types_unique_v = types_unique<Ts...>::value;



template<typename What, typename... Args>
inline constexpr bool types_contain = {(std::is_same_v<What, Args> || ...)};



template<typename T, typename... Ts>
requires types_contain<T, Ts...>
struct types_index;

template<typename T, typename... Rest>
struct types_index<T, T, Rest...> : std::integral_constant<size_t, 0> {};

template<typename T, typename First, typename... Rest>
struct types_index<T, First, Rest...> : std::integral_constant<size_t, 1 + types_index<T, Rest...>::value> {};

template <typename T, typename... Ts>
requires types_contain<T, Ts...>
inline constexpr size_t types_index_v = types_index<T, Ts...>::value;


#endif  // LIB_MISC_TYPE_PACK_HPP_
