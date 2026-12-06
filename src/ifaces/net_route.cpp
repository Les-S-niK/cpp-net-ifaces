
#include "ifaces/net_route.hpp"

#include <fstream>
#include <optional>
#include <sstream>

namespace ifaces::net_route {

namespace {

auto openNetRouteFile() noexcept -> std::optional<std::ifstream>;
auto skipLine(std::ifstream& file) noexcept -> void;
auto readNetProcLine(std::string&& line) -> NetRouteLine;
auto checkIfInterfaceIsPrimary(const NetRouteLine& line) -> bool;

}  // namespace

auto getPrimaryIface() -> std::optional<NetRouteLine> {
    auto file = openNetRouteFile();
    if (not file.has_value()) {
        return std::nullopt;
    }
    skipLine(file.value());

    std::string line{};

    while (std::getline(file.value(), line)) {
        NetRouteLine read_line = readNetProcLine(std::move(line));
        if (checkIfInterfaceIsPrimary(read_line)) {
            return read_line;
        }
    }

    return std::nullopt;
}

namespace {

auto openNetRouteFile() noexcept -> std::optional<std::ifstream> {
    static constexpr std::string proc_net_route_path = "/proc/net/route";
    std::ifstream file(proc_net_route_path);

    if (not file.is_open()) {
        return std::nullopt;
    }
    return file;
}

auto skipLine(std::ifstream& file) noexcept -> void {
    file.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

auto readNetProcLine(std::string&& line) -> NetRouteLine {
    std::istringstream sstream{std::move(line)};
    std::string iface;
    std::string dest;
    std::string gateway;
    std::string flags;
    std::string refcnt;
    std::string use;
    std::string metric;
    std::string mask;

    sstream >> iface >> dest >> gateway >> flags >> refcnt >> use >> metric >>
        mask;

    return NetRouteLine{
        .iface = std::move(iface),
        .dest = std::move(dest),
        .gateway = std::move(gateway),
        .flags = std::move(flags),
        .refcnt = std::move(refcnt),
        .use = std::move(use),
        .metric = std::move(metric),
        .mask = std::move(mask),
    };
}

auto checkIfInterfaceIsPrimary(const NetRouteLine& line) -> bool {
    return line.dest == "00000000" && line.mask == "00000000";
}

}  // namespace

}  // namespace ifaces::net_route
