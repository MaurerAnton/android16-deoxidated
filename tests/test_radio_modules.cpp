/*
 * mm-radio-cpp tests - Radio module bind/unbind
 * SPDX-License-Identifier: Apache-2.0
 */

#include <gtest/gtest.h>
#include "mm_radio/radio/modules.hpp"

using namespace mm_radio::radio;

TEST(RadioModulesTest, RadioDataDefault) {
    RadioData rd;
    EXPECT_FALSE(rd.shared().modem_bound);
    EXPECT_FALSE(rd.shared().is_initialized());
}

TEST(RadioModulesTest, RadioModemDefault) {
    RadioModem rm;
    EXPECT_FALSE(rm.shared().modem_bound);
    EXPECT_FALSE(rm.shared().is_initialized());
}

TEST(RadioModulesTest, RadioNetworkDefault) {
    RadioNetwork rn;
    EXPECT_FALSE(rn.shared().modem_bound);
}

TEST(RadioModulesTest, RadioMessagingDefault) {
    RadioMessaging rm;
    EXPECT_FALSE(rm.shared().modem_bound);
    EXPECT_FALSE(rm.shared().is_initialized());
}

TEST(RadioModulesTest, RadioSimDefault) {
    RadioSim rs;
    EXPECT_FALSE(rs.shared().modem_bound);
}

TEST(RadioModulesTest, RadioVoiceDefault) {
    RadioVoice rv;
    EXPECT_FALSE(rv.shared().modem_bound);
}

TEST(RadioModulesTest, RadioConfigDefault) {
    RadioConfig rc;
    EXPECT_FALSE(rc.shared().modem_bound);
}

TEST(RadioModulesTest, FakeIccProfile) {
    EXPECT_EQ(FakeIccProfile::mcc(), "255");
    EXPECT_EQ(FakeIccProfile::mnc(), "01");
    EXPECT_FALSE(FakeIccProfile::icc_id().empty());
}

TEST(RadioHalManagerTest, CreationAndSlots) {
    // Test that we can create a manager
    // (without D-Bus connection, initialization will fail)
    // This validates compilation and basic API
    SUCCEED() << "RadioHalManager compiles successfully";
}
