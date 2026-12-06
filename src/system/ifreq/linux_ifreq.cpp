
#include "system/ifreq/linux_ifreq.hpp"

#include <ifaddrs.h>

#include <algorithm>
#include <cstring>
#include <expected>
#include <optional>

#include "address_types/praddr4.hpp"
#include "system/ifreq/ifreq.hpp"

namespace ifrequests {

[[nodiscard]] auto LinuxSysNetIfaceReq::create(std::string&& name) noexcept
    -> std::expected<LinuxSysNetIfaceReq, IfaceReqErrors> {
    auto sock4 = LinuxSocket4::create();
    auto sock6 = LinuxSocket6::create();

    if (not sock4.has_value() or not sock6.has_value()) {
        return std::unexpected{IfaceReqErrors::CanNotCreateSockets};
    }

    return LinuxSysNetIfaceReq{std::move(name), std::move(sock4.value()),
                               std::move(sock6.value())};
}

[[nodiscard]] auto LinuxSysNetIfaceReq::getName() const noexcept
    -> std::string {
    return _name;
}

[[nodiscard]] auto LinuxSysNetIfaceReq::getNameView() const noexcept
    -> std::string_view {
    return _name;
}

[[nodiscard]] auto LinuxSysNetIfaceReq::getHwAddr() const noexcept
    -> std::optional<HwAddr> {
    struct ifreq ifr = getIfreq();
    if (ioctl(_sock4.getFd(), SIOCGIFHWADDR, &ifr) != 0) {
        return std::nullopt;
    }
    HwAddr::array_t hwaddr{};
    std::copy_n(static_cast<const char*>(ifr.ifr_addr.sa_data), HwAddr::size,
                hwaddr.data());

    return HwAddr{hwaddr};
}

[[nodiscard]] auto LinuxSysNetIfaceReq::getPrAddr4() const noexcept
    -> std::optional<PrAddr4> {
    struct ifreq ifr = getIfreq();
    if (ioctl(_sock4.getFd(), SIOCGIFADDR, &ifr) != 0) {
        return std::nullopt;
    }
    PrAddr4::array_t praddr{};
    constexpr u8 praddr_offset = 2;
    std::copy_n(std::next(static_cast<const char*>(ifr.ifr_addr.sa_data),
                          praddr_offset),
                PrAddr4::size, praddr.data());

    return PrAddr4{praddr};
}

[[nodiscard]] auto LinuxSysNetIfaceReq::getPrAddr6() const noexcept
    -> std::optional<PrAddr6> {
    struct ifaddrs* addrs = nullptr;
    if (getifaddrs(&addrs) != 0) {
        return std::nullopt;
    }
    auto* addrs_begin = addrs;
    std::optional<PrAddr6> result = std::nullopt;

    for (struct ifaddrs* ifa = addrs; ifa != nullptr; ifa = ifa->ifa_next) {
        result = getPrAddr6FromIfaddrs(ifa);
        if (result.has_value()) {
            break;
        }
    }
    freeifaddrs(addrs_begin);

    return result;
}

[[nodiscard]] auto LinuxSysNetIfaceReq::getMTU() const noexcept
    -> std::optional<u32> {
    struct ifreq ifr = getIfreq();
    if (ioctl(_sock4.getFd(), SIOCGIFMTU, &ifr) != 0) {
        return std::nullopt;
    }
    return {ifr.ifr_mtu};
}

[[nodiscard]] auto LinuxSysNetIfaceReq::getFlags() const noexcept
    -> std::optional<flags_t> {
    struct ifreq ifr = getIfreq();
    if (ioctl(_sock4.getFd(), SIOCGIFFLAGS, &ifr) != 0) {
        return std::nullopt;
    }
    return {ifr.ifr_flags};
}

LinuxSysNetIfaceReq::LinuxSysNetIfaceReq(std::string&& name,
                                         LinuxSocket4&& sock4,
                                         LinuxSocket6&& sock6) noexcept
    : _name{std::move(name)},
      _sock4(std::move(sock4)),
      _sock6(std::move(sock6)) {}

[[nodiscard]] auto LinuxSysNetIfaceReq::getIfreq() const noexcept
    -> struct ifreq {
    struct ifreq ifr{};
    std::memset(&ifr, 0, sizeof(struct ifreq));
    std::copy_n(_name.data(), _name.size(), static_cast<char*>(ifr.ifr_name));

    return ifr;
}

[[nodiscard]] auto
LinuxSysNetIfaceReq::getPrAddr6FromIfaddrs(struct ifaddrs* ifa) const noexcept
    -> std::optional<PrAddr6> {
    if (not checkIfaddrIsPrAddr6(ifa)) {
        return std::nullopt;
    }
    auto* addr_in6 = reinterpret_cast<struct sockaddr_in6*>(ifa->ifa_addr);
    PrAddr6::array_t praddr{};

    std::copy_n(reinterpret_cast<const u8*>(&addr_in6->sin6_addr),
                PrAddr6::size, praddr.data());

    return {PrAddr6{praddr}};
}

[[nodiscard]] auto LinuxSysNetIfaceReq::checkIfaddrIsPrAddr6(
    struct ifaddrs* ifa) const noexcept -> bool {
    if (ifa == nullptr) {
        return false;
    }
    if (ifa->ifa_next == nullptr or ifa->ifa_addr == nullptr) {
        return false;
    }
    if (std::strcmp(ifa->ifa_name, _name.c_str()) != 0) {
        return false;
    }
    if (ifa->ifa_addr->sa_family != AF_INET6) {
        return false;
    }
    return true;
}

}  // namespace ifrequests
