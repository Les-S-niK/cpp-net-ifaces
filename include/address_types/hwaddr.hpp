
#ifndef INCLUDE_ADDRESS_TYPES_HWADDR_HPP_
#define INCLUDE_ADDRESS_TYPES_HWADDR_HPP_

#include <array>
#include <string>

#include "address_types/addr.hpp"
#include "number_usings.hpp"
class HwAddr {
   public:
    static constexpr u8 size = 6;
    using array_t = std::array<u8, size>;

    explicit HwAddr(array_t hwaddr) noexcept;
    [[nodiscard]] auto get() const noexcept -> array_t;
    [[nodiscard]] auto toString() const noexcept -> std::string;

   private:
    array_t _hwaddr;
};

static_assert(NetAddr<HwAddr, HwAddr::array_t>);

#endif  // INCLUDE_ADDRESS_TYPES_HWADDR_HPP_
