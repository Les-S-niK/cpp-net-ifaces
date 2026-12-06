
#ifndef INCLUDE_IFACES_NET_ROUTE_HPP_
#define INCLUDE_IFACES_NET_ROUTE_HPP_

#include <optional>
#include <string>

namespace ifaces::net_route {

struct NetRouteLine {
    std::string iface;
    std::string dest;
    std::string gateway;
    std::string flags;
    std::string refcnt;
    std::string use;
    std::string metric;
    std::string mask;
};

auto getPrimaryIface() -> std::optional<NetRouteLine>;

}  // namespace ifaces::net_route

#endif  // INCLUDE_IFACES_NET_ROUTE_HPP_
