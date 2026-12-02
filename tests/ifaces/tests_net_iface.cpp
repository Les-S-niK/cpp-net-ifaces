
#include <gtest/gtest.h>

#include <cstdint>
#include <expected>
#include <string_view>

#include "address_types/praddr4.hpp"
#include "ifaces/net_iface.hpp"

namespace {

class TestLinuxIfreq : public testing::Test {
    using NetIface = ifaces::NetIface;
    using IfaceReqErrors = ifrequests::IfaceReqErrors;

   protected:
    std::string loopback_ifname = "lo";
    std::expected<NetIface, IfaceReqErrors> _iface =
        NetIface::create(std::string{loopback_ifname});

    void SetUp() override { ASSERT_TRUE(_iface.has_value()); }
    void TearDown() override {}
};
}  // namespace

TEST_F(TestLinuxIfreq, testGetNamesReturnsCorrectValue) {
    ASSERT_EQ(_iface->getName(), loopback_ifname);
    ASSERT_EQ(_iface->getNameView(), loopback_ifname);
}

TEST_F(TestLinuxIfreq, testGetHwAddrReturnsCorrectValue) {
    constexpr HwAddr::array_t lo_hwaddr{0};

    auto result = _iface->getHwAddr();

    ASSERT_EQ(result.get(), lo_hwaddr);
}

TEST_F(TestLinuxIfreq, testGetPrAddr4ReturnsCorrectValue) {
    constexpr PrAddr4::array_t lo_praddr4 = {127, 0, 0, 1};

    auto result = _iface->getPrAddr4();

    ASSERT_EQ(result.get(), lo_praddr4);
}

TEST_F(TestLinuxIfreq, testGetPrAddr6ReturnsCorrectValue) {
    constexpr PrAddr6::array_t lo_praddr6 = {0, 0, 0, 0, 0, 0, 0, 0,
                                             0, 0, 0, 0, 0, 0, 0, 1};

    auto result = _iface->getPrAddr6();

    ASSERT_EQ(result.get(), lo_praddr6);
}

TEST_F(TestLinuxIfreq, testGetMTUReturnsCorrectValue) {
    constexpr u32 lo_mtu = UINT16_MAX + 1;

    auto result = _iface->getMTU();

    ASSERT_EQ(result, lo_mtu);
}

TEST_F(TestLinuxIfreq, testGetFlagsReturnsCorrectValue) {
    constexpr u32 lo_flags = 73;

    auto result = _iface->getFlags();

    ASSERT_EQ(result, lo_flags);
}
