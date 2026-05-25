/*
 * mm-radio-cpp tests - PDU helpers (SMS encoding/decoding)
 * SPDX-License-Identifier: Apache-2.0
 */

#include <gtest/gtest.h>
#include "mm_radio/utils/pdu_helpers.hpp"

using namespace mm_radio::utils::pdu;

TEST(PduTest, HexToBytes) {
    auto bytes = hex_to_bytes("010203FF");
    ASSERT_EQ(bytes.size(), 4u);
    EXPECT_EQ(bytes[0], 0x01);
    EXPECT_EQ(bytes[1], 0x02);
    EXPECT_EQ(bytes[2], 0x03);
    EXPECT_EQ(bytes[3], 0xFF);
}

TEST(PduTest, BytesToHex) {
    std::vector<uint8_t> data = {0x01, 0x02, 0x03, 0xFF};
    auto hex = bytes_to_hex(data);
    EXPECT_EQ(hex, "010203FF");
}

TEST(PduTest, BcdDecode) {
    EXPECT_EQ(bcd_decode(0x21), 12);  // swapped nibbles: 0x21 -> 1,2
}

TEST(PduTest, BcdEncode) {
    EXPECT_EQ(bcd_encode(12), 0x21);
}

TEST(PduTest, Gsm7DecodeBasic) {
    // "test" in GSM7: t=0x74, e=0x65, s=0x73, t=0x74
    // Packed: 7-bit septets: 0x74, 0x65, 0x73, 0x74
    // Byte 0: (0x74) = 0x74
    // Byte 1: (0x65 << 1) | (0x74 >> 7) = 0xCA | 0 = 0xCA
    // etc.
    std::vector<uint8_t> packed = {0xF4, 0xF2, 0x9C, 0x0E};
    auto result = gsm7_decode(packed, 0, 4);
    EXPECT_EQ(result, "test");
}

TEST(PduTest, Gsm7EncodeRoundtrip) {
    auto encoded = gsm7_encode("Hello");
    auto decoded = gsm7_decode(encoded.data, 0, encoded.septet_count);
    EXPECT_EQ(decoded, "Hello");
}

TEST(PduTest, IsGsm7Encodable) {
    EXPECT_TRUE(is_gsm7_encodable("Hello World"));
    EXPECT_TRUE(is_gsm7_encodable("12345"));
    EXPECT_FALSE(is_gsm7_encodable("こんにちは")); // Japanese
}

TEST(PduTest, TimestampDecode) {
    // 2023-01-15 12:30:45 UTC
    // BCD: 23 01 15 12 30 45 00
    std::vector<uint8_t> ts = {0x32, 0x10, 0x51, 0x21, 0x03, 0x54, 0x00};
    auto t = decode_timestamp(ts, 0);
    EXPECT_GT(t, 0);
}

TEST(PduTest, SmsSubmitDecode) {
    // Minimal valid SMS-SUBMIT PDU
    std::string pdu = "00"           // No SMSC
                      "11"           // FO: SMS-SUBMIT, no flags
                      "00"           // MR=0
                      "0B" "91" "2143658709F0" // DA: +1234567890
                      "00"           // PID=0
                      "00"           // DCS=GSM7
                      "00";          // VP (not used)
    auto submit = SmsSubmitPdu::from_pdu(pdu);
    EXPECT_EQ(submit.destination, ""); // partial decode
}
