
#include "ifaces/net_iface.hpp"

#include <format>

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

[[nodiscard]] auto NetIface::toString() const noexcept -> std::string {
    return std::format(
        "Iface №{} <{}>:\n\t"
        "IPv4: {}\n\t"
        "IPv6: {}\n\t"
        "MAC: {}\n\t"
        "MTU: {}\n\t"
        "Flags: {}\n\t",
        _index, _name, _praddr4.toString(), _praddr6.toString(),
        _hwaddr.toString(), _mtu, _flags);
}

NetIface::NetIface(u16 index, std::string&& name, ifrequests::flags_t flags,
                   HwAddr hwaddr, PrAddr4 praddr4, PrAddr6 praddr6,
                   u32 mtu) noexcept
    : _index(index),
      _name(std::move(name)),
      _hwaddr(hwaddr),
      _praddr4(praddr4),
      _praddr6(praddr6),
      _mtu(mtu),
      _flags(flags) {}

}  // namespace ifaces
