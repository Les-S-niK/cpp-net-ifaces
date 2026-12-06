#ifndef INCLUDE_IFACES_NET_IFACES_HPP_
#define INCLUDE_IFACES_NET_IFACES_HPP_

#include <net/if.h>

#include <expected>
#include <optional>
#include <print>
#include <span>
#include <vector>

#include "ifaces/net_iface.hpp"
#include "ifaces/net_route.hpp"
#include "system/ifreq/ifreq.hpp"

namespace ifaces {

class NetIfaces {
   private:
    std::vector<NetIface> _ifaces;
    NetIface _primary_iface;

   public:
    template <ifrequests::SysNetIfaceReq IfaceReq>
    [[nodiscard]] static auto create() noexcept
        -> std::expected<NetIfaces, NetIfaceErrors>;
    [[nodiscard]] auto getAllIfaces() const noexcept -> std::vector<NetIface>;
    [[nodiscard]] auto getAllIfacesView() const noexcept
        -> std::span<const NetIface>;
    [[nodiscard]] auto getPrimaryIface() const noexcept -> NetIface;
    [[nodiscard]] auto getPrimaryIfaceView() const noexcept -> const NetIface&;

   private:
    NetIfaces(std::vector<NetIface>&& ifaces,
              NetIface&& primary_iface) noexcept;

    template <ifrequests::SysNetIfaceReq IfaceReq>
    [[nodiscard]] static auto getNetIfacesFromIfNameIndex(
        struct if_nameindex* ifnameindex)
        -> std::expected<NetIfaces, NetIfaceErrors>;

    [[nodiscard]] static auto checkInterfaceIsPrimary(
        const NetIface& iface,
        const net_route::NetRouteLine& primary_iface_data) noexcept -> bool;

    template <ifrequests::SysNetIfaceReq IfaceReq>
    [[nodiscard]] static auto getNetIfaceFromIfNameIndex(
        std::vector<NetIface>& ifaces,
        const struct if_nameindex* iface) noexcept
        -> std::expected<NetIface, NetIfaceErrors>;
};

template <ifrequests::SysNetIfaceReq IfaceReq>
[[nodiscard]] inline auto NetIfaces::create() noexcept
    -> std::expected<NetIfaces, NetIfaceErrors> {
    struct if_nameindex* ifnameindex = if_nameindex();
    struct if_nameindex* ifnameindex_guard = ifnameindex;

    auto net_ifaces = getNetIfacesFromIfNameIndex<IfaceReq>(ifnameindex);

    if_freenameindex(ifnameindex_guard);

    return net_ifaces;
}

template <ifrequests::SysNetIfaceReq IfaceReq>
[[nodiscard]] inline auto NetIfaces::getNetIfacesFromIfNameIndex(
    struct if_nameindex* ifnameindex)
    -> std::expected<NetIfaces, NetIfaceErrors> {
    auto primary_iface_data = net_route::getPrimaryIface();
    if (not primary_iface_data.has_value()) {
        return std::unexpected{NetIfaceErrors::CanNotGetPrimaryIface};
    }

    std::vector<NetIface> ifaces{};
    std::optional<NetIface> primary_iface = std::nullopt;

    constexpr u8 ifaces_size_to_reserve = 5;
    ifaces.reserve(ifaces_size_to_reserve);

    for (const struct if_nameindex* iface = ifnameindex;
         iface->if_name != nullptr; std::advance(iface, 1)) {
        auto net_iface = getNetIfaceFromIfNameIndex<IfaceReq>(ifaces, iface);
        if (not net_iface.has_value()) {
            continue;
        }
        if (checkInterfaceIsPrimary(net_iface.value(),
                                    primary_iface_data.value())) {
            primary_iface = net_iface.value();
        }
    }

    if (not primary_iface.has_value()) {
        return std::unexpected{NetIfaceErrors::CanNotGetPrimaryIface};
    }

    return NetIfaces{std::move(ifaces), std::move(primary_iface.value())};
}

template <ifrequests::SysNetIfaceReq IfaceReq>
[[nodiscard]] inline auto NetIfaces::getNetIfaceFromIfNameIndex(
    std::vector<NetIface>& ifaces, const struct if_nameindex* iface) noexcept
    -> std::expected<NetIface, NetIfaceErrors> {
    auto net_iface =
        NetIface::create<IfaceReq>(iface->if_index, iface->if_name);

    if (not net_iface.has_value()) {
        std::println("Can not get data for interface {}", iface->if_name);
        return net_iface;
    }
    ifaces.push_back(net_iface.value());

    return net_iface;
}

}  // namespace ifaces

#endif  // INCLUDE_IFACES_NET_IFACES_HPP_
