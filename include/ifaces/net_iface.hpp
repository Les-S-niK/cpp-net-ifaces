
#ifndef INCLUDE_IFACES_NET_IFACE_HPP_
#define INCLUDE_IFACES_NET_IFACE_HPP_

#include <expected>
#include <format>
#include <optional>
#include <string>

#include "address_types/hwaddr.hpp"
#include "address_types/praddr4.hpp"
#include "address_types/praddr6.hpp"
#include "number_usings.hpp"
#include "system/ifreq/ifreq.hpp"

namespace ifaces {

enum class NetIfaceErrors : u8 {
    CanNotInitializeIfreq,
    CanNotGetIfaceData,
    CanNotGetPrimaryIface,
};

class NetIface {
   private:
    u16 _index;
    std::string _name;
    HwAddr _hwaddr;
    PrAddr4 _praddr4;
    PrAddr6 _praddr6;
    u32 _mtu;
    ifrequests::flags_t _flags;

   public:
    template <ifrequests::SysNetIfaceReq IfaceReq>
    [[nodiscard]] static auto create(u16 index, std::string&& name) noexcept
        -> std::expected<NetIface, NetIfaceErrors>;

    [[nodiscard]] auto getName() const noexcept -> std::string;
    [[nodiscard]] auto getNameView() const noexcept -> std::string_view;
    [[nodiscard]] auto getHwAddr() const noexcept -> HwAddr;
    [[nodiscard]] auto getPrAddr4() const noexcept -> PrAddr4;
    [[nodiscard]] auto getPrAddr6() const noexcept -> PrAddr6;
    [[nodiscard]] auto getMTU() const noexcept -> u32;
    [[nodiscard]] auto getFlags() const noexcept -> ifrequests::flags_t;
    [[nodiscard]] auto toString() const noexcept -> std::string;

   private:
    NetIface(u16 index, std::string&& name, ifrequests::flags_t flags,
             HwAddr hwaddr, PrAddr4 praddr4, PrAddr6 praddr6, u32 mtu) noexcept;

    template <ifrequests::SysNetIfaceReq IfaceReq>
    [[nodiscard]] auto static getNetIfaceFieldsFromIfreq(u16 index,
                                                         std::string&& name,
                                                         IfaceReq&& ifreq)
        -> std::expected<NetIface, NetIfaceErrors>;
};

template <ifrequests::SysNetIfaceReq IfaceReq>
[[nodiscard]] inline auto NetIface::create(u16 index,
                                           std::string&& name) noexcept
    -> std::expected<NetIface, NetIfaceErrors> {
    std::expected<IfaceReq, ifrequests::IfaceReqErrors> ifreq =
        IfaceReq::create(std::string{name});
    if (not ifreq.has_value()) {
        return std::unexpected{NetIfaceErrors::CanNotInitializeIfreq};
    }
    return getNetIfaceFieldsFromIfreq(index, std::move(name),
                                      std::move(ifreq.value()));
}

template <ifrequests::SysNetIfaceReq IfaceReq>
[[nodiscard]] inline auto NetIface::getNetIfaceFieldsFromIfreq(
    u16 index, std::string&& name, IfaceReq&& ifreq)
    -> std::expected<NetIface, NetIfaceErrors> {
    std::optional<HwAddr> hwaddr = ifreq.getHwAddr();
    std::optional<PrAddr4> praddr4 = ifreq.getPrAddr4();
    std::optional<PrAddr6> praddr6 = ifreq.getPrAddr6();
    std::optional<u32> mtu = ifreq.getMTU();
    std::optional<ifrequests::flags_t> flags = ifreq.getFlags();

    if (not hwaddr.has_value() or not praddr4.has_value() or
        not praddr6.has_value() or not mtu.has_value() or
        not flags.has_value()) {
        return std::unexpected{NetIfaceErrors::CanNotGetIfaceData};
    }

    return {NetIface{index, std::move(name), flags.value(), hwaddr.value(),
                     praddr4.value(), praddr6.value(), mtu.value()}};
}

}  // namespace ifaces

template <>
struct std::formatter<ifaces::NetIfaceErrors>
    : std::formatter<std::string_view> {
    auto format(ifaces::NetIfaceErrors error, format_context& ctx) const {
        std::string_view name = "Unknown";
        switch (error) {
            case ifaces::NetIfaceErrors::CanNotGetPrimaryIface:
                name = "CanNotGetPrimaryIface";
                break;
            case ifaces::NetIfaceErrors::CanNotGetIfaceData:
                name = "CanNotGetIfaceData";
                break;
            case ifaces::NetIfaceErrors::CanNotInitializeIfreq:
                name = "CanNotInitializeIfreq";
                break;
        }
        return formatter<std::string_view>::format(name, ctx);
    }
};

#endif  // INCLUDE_IFACES_NET_IFACE_HPP_
