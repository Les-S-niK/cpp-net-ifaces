#ifndef INCLUDE_ADDRESS_TYPES_ADDR_HPP_
#define INCLUDE_ADDRESS_TYPES_ADDR_HPP_

#include <concepts>
#include <string>

template <typename Addr, typename array_t>
concept NetAddr = requires(Addr addr, array_t arr) {
    Addr::size;
    typename Addr::array_t;
    Addr{arr};
    { addr.get() } -> std::same_as<array_t>;
    { addr.toString() } -> std::same_as<std::string>;
};

#endif  // INCLUDE_ADDRESS_TYPES_ADDR_HPP_
