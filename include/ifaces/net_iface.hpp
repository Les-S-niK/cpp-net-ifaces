
#ifndef INCLUDE_IFACES_NET_IFACE_HPP_
#define INCLUDE_IFACES_NET_IFACE_HPP_

#include <expected>
#include <string>

#include "address_types/hwaddr.hpp"
#include "address_types/praddr4.hpp"
#include "number_usings.hpp"
#include "system/ifreq/ifreq.hpp"

namespace ifaces {

class NetIface {
   private:
    std::string _name;
    HwAddr _hwaddr;
    PrAddr4 _praddr4;
    PrAddr6 _praddr6;
    u32 _mtu;
    ifrequests::flags_t _flags;

   public:
    [[nodiscard]] static auto create(std::string&& name) noexcept
        -> std::expected<NetIface, ifrequests::IfaceReqErrors>;
    [[nodiscard]] auto getName() const noexcept -> std::string;
    [[nodiscard]] auto getNameView() const noexcept -> std::string_view;
    [[nodiscard]] auto getHwAddr() const noexcept -> HwAddr;
    [[nodiscard]] auto getPrAddr4() const noexcept -> PrAddr4;
    [[nodiscard]] auto getPrAddr6() const noexcept -> PrAddr6;
    [[nodiscard]] auto getMTU() const noexcept -> u32;
    [[nodiscard]] auto getFlags() const noexcept -> ifrequests::flags_t;

   private:
    explicit NetIface(std::string&& name) noexcept;
};

}  // namespace ifaces

#endif  // INCLUDE_IFACES_NET_IFACE_HPP_
