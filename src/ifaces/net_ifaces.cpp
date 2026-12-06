
#include "ifaces/net_ifaces.hpp"

namespace ifaces {

[[nodiscard]] auto NetIfaces::getAllIfaces() const noexcept
    -> std::vector<NetIface> {
    return _ifaces;
}
[[nodiscard]] auto NetIfaces::getAllIfacesView() const noexcept
    -> std::span<const NetIface> {
    return std::span{_ifaces};
}
[[nodiscard]] auto NetIfaces::getPrimaryIface() const noexcept -> NetIface {
    return _primary_iface;
}
[[nodiscard]] auto NetIfaces::getPrimaryIfaceView() const noexcept
    -> const NetIface& {
    return _primary_iface;
}

NetIfaces::NetIfaces(std::vector<NetIface>&& ifaces,
                     NetIface&& primary_iface) noexcept
    : _ifaces(std::move(ifaces)), _primary_iface(std::move(primary_iface)) {}
[[nodiscard]] auto NetIfaces::checkInterfaceIsPrimary(
    const NetIface& iface,
    const net_route::NetRouteLine& primary_iface_data) noexcept -> bool {
    return iface.getNameView() == primary_iface_data.iface;
}

};  // namespace ifaces
