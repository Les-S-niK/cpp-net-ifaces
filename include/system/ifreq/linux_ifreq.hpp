
#ifndef INCLUDE_IFREQ_LINUX_IFREQ_HPP_
#define INCLUDE_IFREQ_LINUX_IFREQ_HPP_

#include <ifaddrs.h>
#include <linux/sockios.h>
#include <netinet/in.h>
#include <sys/ioctl.h>
#include <sys/socket.h>

#include <expected>
#include <optional>

#include "address_types/hwaddr.hpp"
#include "address_types/praddr4.hpp"
#include "address_types/praddr6.hpp"
#include "number_usings.hpp"
#include "system/ifreq/ifreq.hpp"
#include "system/sockets/linux_sockets.hpp"

namespace ifrequests {

class LinuxSysNetIfaceReq {
    using LinuxSocket4 = sockets::LinuxSocket4;
    using LinuxSocket6 = sockets::LinuxSocket6;

   public:
    [[nodiscard]] auto static create(std::string&& name) noexcept
        -> std::expected<LinuxSysNetIfaceReq, IfaceReqErrors>;
    [[nodiscard]] auto getName() const noexcept -> std::string;
    [[nodiscard]] auto getNameView() const noexcept -> std::string_view;
    [[nodiscard]] auto getHwAddr() const noexcept -> std::optional<HwAddr>;
    [[nodiscard]] auto getPrAddr4() const noexcept -> std::optional<PrAddr4>;
    [[nodiscard]] auto getPrAddr6() const noexcept -> std::optional<PrAddr6>;
    [[nodiscard]] auto getMTU() const noexcept -> std::optional<u32>;
    [[nodiscard]] auto getFlags() const noexcept -> std::optional<flags_t>;

   private:
    std::string _name;
    LinuxSocket4 _sock4;
    LinuxSocket6 _sock6;

    explicit LinuxSysNetIfaceReq(std::string&& name, LinuxSocket4&& sock4,
                                 LinuxSocket6&& sock6) noexcept;
    [[nodiscard]] auto getIfreq() const noexcept -> struct ifreq;
    [[nodiscard]] auto getPrAddr6FromIfaddrs(struct ifaddrs* ifa) const noexcept
        -> std::optional<PrAddr6>;

    [[nodiscard]] auto checkIfaddrIsPrAddr6(struct ifaddrs* ifa) const noexcept
        -> bool;
};

static_assert(
    SysNetIfaceReq<LinuxSysNetIfaceReq>,
    "`LinuxSysNetIfaceReq` does not satisfy `SysNetIfaceReq` concept.");
}  // namespace ifrequests

#endif  // INCLUDE_IFREQ_LINUX_IFREQ_HPP_
