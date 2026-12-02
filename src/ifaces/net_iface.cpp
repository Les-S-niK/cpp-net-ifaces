
#include "ifaces/net_iface.hpp"

namespace ifaces {

[[nodiscard]] auto NetIface::getName() const noexcept -> std::string {
    return _name;
}

[[nodiscard]] auto NetIface::getNameView() const noexcept -> std::string_view {
    return _name;
}

[[nodiscard]] auto NetIface::getHwAddr() const noexcept -> HwAddr {
    return _hwaddr;
}

[[nodiscard]] auto NetIface::getPrAddr4() const noexcept -> PrAddr4 {
    return _praddr4;
}

[[nodiscard]] auto NetIface::getPrAddr6() const noexcept -> PrAddr6 {
    return _praddr6;
}

[[nodiscard]] auto NetIface::getMTU() const noexcept -> u32 { return _mtu; }

[[nodiscard]] auto NetIface::getFlags() const noexcept -> ifrequests::flags_t {
    return _flags;
}

NetIface::NetIface(std::string&& name, ifrequests::flags_t flags, HwAddr hwaddr,
                   PrAddr4 praddr4, PrAddr6 praddr6, u32 mtu) noexcept
    : _name(std::move(name)),
      _hwaddr(hwaddr),
      _praddr4(praddr4),
      _praddr6(praddr6),
      _mtu(mtu),
      _flags(flags) {}

}  // namespace ifaces
