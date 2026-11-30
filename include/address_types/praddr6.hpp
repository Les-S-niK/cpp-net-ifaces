#ifndef INCLUDE_ADDRESS_TYPES_PRADDR6_HPP_
#define INCLUDE_ADDRESS_TYPES_PRADDR6_HPP_

#include <array>
#include <string>

#include "address_types/addr.hpp"
#include "number_usings.hpp"
class PrAddr6 {
   public:
    static constexpr u8 size = 16;
    using array_t = std::array<u8, size>;

    explicit PrAddr6(array_t praddr6);
    [[nodiscard]] auto get() const noexcept -> array_t;
    [[nodiscard]] auto toString() const noexcept -> std::string;

   private:
    array_t _praddr6;
};

static_assert(NetAddr<PrAddr6, PrAddr6::array_t>);

#endif  // INCLUDE_ADDRESS_TYPES_PRADDR6_HPP_
