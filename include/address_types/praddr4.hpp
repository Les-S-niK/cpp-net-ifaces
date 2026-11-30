
#ifndef INCLUDE_ADDRESS_TYPES_PRADDR4_HPP_
#define INCLUDE_ADDRESS_TYPES_PRADDR4_HPP_

#include <array>
#include <string>

#include "address_types/addr.hpp"
#include "number_usings.hpp"

class PrAddr4 {
   public:
    static constexpr u8 size = 4;
    using array_t = std::array<u8, size>;

    explicit PrAddr4(array_t praddr4) noexcept;
    [[nodiscard]] auto get() const noexcept -> array_t;
    [[nodiscard]] auto toString() const noexcept -> std::string;

   private:
    array_t _praddr4;
};

static_assert(NetAddr<PrAddr4, PrAddr4::array_t>);

#endif  // INCLUDE_ADDRESS_TYPES_PRADDR4_HPP_
