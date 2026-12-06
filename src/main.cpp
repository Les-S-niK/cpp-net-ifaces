
#include <cstdlib>
#include <print>

#include "ifaces/net_iface.hpp"
#include "ifaces/net_ifaces.hpp"
#include "system/ifreq/linux_ifreq.hpp"

using ifaces::NetIface;
using ifaces::NetIfaces;

auto main() -> int {
    auto ifaces = NetIfaces::create<ifrequests::LinuxSysNetIfaceReq>();
    if (not ifaces.has_value()) {
        std::println("Can not get system network interfaces.");
        std::println("Error: {}", ifaces.error());
        return EXIT_FAILURE;
    }

    NetIface active_iface = ifaces->getPrimaryIface();
    std::span<const NetIface> all_ifaces = ifaces->getAllIfacesView();

    std::println("All interfaces: ");
    for (const NetIface& iface : all_ifaces) {
        std::println("{}", iface.toString());
    }
    std::println();
    std::println("Primary interface: ");
    std::println("{}", active_iface.toString());

    return EXIT_SUCCESS;
}
