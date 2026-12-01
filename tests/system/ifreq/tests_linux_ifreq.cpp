
#include <gtest/gtest.h>

#include <cstdint>
#include <expected>
#include <string_view>

#include "address_types/praddr4.hpp"
#include "system/ifreq/linux_ifreq.hpp"

namespace {

class TestLinuxIfreq : public testing::Test {
    using LinuxSysNetIfaceReq = ifrequests::LinuxSysNetIfaceReq;
    using IfaceReqErrors = ifrequests::IfaceReqErrors;

   protected:
    std::string loopback_ifname = "lo";
    std::expected<LinuxSysNetIfaceReq, IfaceReqErrors> _ifreq =
        LinuxSysNetIfaceReq::create(std::string{loopback_ifname});

    void SetUp() override { ASSERT_TRUE(_ifreq.has_value()); }
    void TearDown() override {}
};
}  // namespace

TEST_F(TestLinuxIfreq, testGetNamesReturnsCorrectValue) {
    ASSERT_EQ(_ifreq->getName(), loopback_ifname);
    ASSERT_EQ(_ifreq->getNameView(), loopback_ifname);
}

TEST_F(TestLinuxIfreq, testGetHwAddrReturnsCorrectValue) {
    constexpr HwAddr::array_t lo_hwaddr{0};

    auto result = _ifreq->getHwAddr();

    ASSERT_TRUE(result.has_value());
    ASSERT_EQ(result.value().get(), lo_hwaddr);
}

TEST_F(TestLinuxIfreq, testGetPrAddr4ReturnsCorrectValue) {
    constexpr PrAddr4::array_t lo_praddr4 = {127, 0, 0, 1};

    auto result = _ifreq->getPrAddr4();

    ASSERT_TRUE(result.has_value());
    ASSERT_EQ(result.value().get(), lo_praddr4);
}

TEST_F(TestLinuxIfreq, testGetPrAddr6ReturnsCorrectValue) {
    constexpr PrAddr6::array_t lo_praddr6 = {0, 0, 0, 0, 0, 0, 0, 0,
                                             0, 0, 0, 0, 0, 0, 0, 1};

    auto result = _ifreq->getPrAddr6();

    ASSERT_TRUE(result.has_value());
    ASSERT_EQ(result.value().get(), lo_praddr6);
}

TEST_F(TestLinuxIfreq, testGetMTUReturnsCorrectValue) {
    constexpr u32 lo_mtu = UINT16_MAX + 1;

    auto result = _ifreq->getMTU();

    ASSERT_TRUE(result.has_value());
    ASSERT_EQ(result.value(), lo_mtu);
}

TEST_F(TestLinuxIfreq, testGetFlagsReturnsCorrectValue) {
    constexpr u32 lo_flags = 73;

    auto result = _ifreq->getFlags();

    ASSERT_TRUE(result.has_value());
    ASSERT_EQ(result.value(), lo_flags);
}
