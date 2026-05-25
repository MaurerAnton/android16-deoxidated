/*
 * mm-radio HAL - PDU Helper utilities for SMS encoding/decoding
 * SPDX-License-Identifier: Apache-2.0
 * 
 * C++ translation of Rust pdu_helpers/address.rs, gsm7.rs, time.rs,
 * sms_deliver_encode.rs, sms_submit_decode.rs
 */

#pragma once

#include <string>
#include <vector>
#include <cstdint>
#include <ctime>

namespace mm_radio::utils::pdu {

// ===== Address (phone number) encoding/decoding =====

/**
 * Address type-of-number (TON) constants
 */
enum class Ton : uint8_t {
    Unknown    = 0x00,
    International = 0x01,
    National   = 0x02,
    Network    = 0x03,
    Subscriber = 0x04,
    Alphanumeric = 0x05,
    Abbreviated  = 0x06,
    Reserved   = 0x07,
};

/**
 * Numbering plan identification (NPI) constants
 */
enum class Npi : uint8_t {
    Unknown    = 0x00,
    Isdn       = 0x01,
    Data       = 0x03,
    Telex      = 0x04,
    National   = 0x08,
    Private    = 0x09,
    Ermes      = 0x0A,
    Reserved   = 0x0F,
};

/**
 * Decode a semi-octet encoded phone number from PDU bytes
 * Returns the phone number string
 */
std::string decode_address(const std::vector<uint8_t>& data, size_t& offset, uint8_t length);

/**
 * Encode a phone number to semi-octet PDU format
 */
std::vector<uint8_t> encode_address(const std::string& number, Ton ton, Npi npi);

/**
 * Parse the address length octet (returns number of digits)
 */
inline uint8_t address_length(const std::vector<uint8_t>& data, size_t offset) {
    return data[offset];
}

/**
 * Parse TON/NPI from the type-of-address octet
 */
inline uint8_t address_type(const std::vector<uint8_t>& data, size_t offset) {
    return data[offset + 1];
}

inline Ton get_ton(uint8_t toa) { return static_cast<Ton>((toa >> 4) & 0x07); }
inline Npi get_npi(uint8_t toa) { return static_cast<Npi>(toa & 0x0F); }

// ===== GSM 7-bit encoding (GSM 03.38) =====

/**
 * GSM 7-bit default alphabet character set
 * Maps GSM 7-bit code points to Unicode characters
 */
extern const wchar_t GSM7_ALPHABET[128];
extern const wchar_t GSM7_EXTENDED[128];

/**
 * Decode GSM 7-bit packed data to UTF-8 string
 * @param data   Input bytes with 7-bit packed characters
 * @param length Number of septets (characters) to decode
 * @param offset Starting byte offset in data
 * @return Decoded UTF-8 string
 */
std::string gsm7_decode(const std::vector<uint8_t>& data, size_t offset, size_t length);

/**
 * Encode a UTF-8 string to GSM 7-bit packed data
 * @return Packed bytes (padded to septet boundary), and number of septets
 */
struct Gsm7EncodeResult {
    std::vector<uint8_t> data;
    size_t septet_count;
};
Gsm7EncodeResult gsm7_encode(const std::string& text);

/**
 * Check if a string can be encoded in GSM 7-bit default alphabet
 */
bool is_gsm7_encodable(const std::string& text);

/**
 * Get the default GSM alphabet character for a code point
 * Returns '\0' if not a valid GSM7 character
 */
wchar_t gsm7_default_char(uint8_t code);

/**
 * Reverses the nibbles in a byte
 */
inline uint8_t swap_nibbles(uint8_t b) {
    return ((b & 0x0F) << 4) | ((b & 0xF0) >> 4);
}

// ===== SMS Timestamp encoding (TP-SCTS) =====

/**
 * Decode a Service Centre Time Stamp (TP-SCTS) from PDU bytes
 * Format: YY MM DD HH MM SS TZ (7 bytes, semi-octets, BCD)
 * @return Unix timestamp
 */
time_t decode_timestamp(const std::vector<uint8_t>& data, size_t offset);

/**
 * Encode a Unix timestamp to TP-SCTS format (7 BCD bytes)
 */
std::vector<uint8_t> encode_timestamp(time_t ts);

// ===== SMS-DELIVER (incoming SMS) encoding =====

/**
 * Encode an SMS-DELIVER PDU for sending to the Android framework
 * This is used when the modem receives an SMS via D-Bus and the HAL
 * needs to present it as a PDU to the RIL layer.
 */
struct SmsDeliverPdu {
    std::string smsc;           // Service centre address
    std::string sender;         // Originating address
    std::string text;           // Message text (UTF-8)
    time_t      timestamp;      // SMSC timestamp
    
    /**
     * Encode to hex PDU string as expected by Android RIL
     * Returns the TPDU (without SMSC address) as hex
     */
    std::string to_pdu() const;
    
    /**
     * Encode full PDU (with SMSC address) as hex
     */
    std::string to_full_pdu() const;
};

// ===== SMS-SUBMIT (outgoing SMS) decoding =====

/**
 * Represents a decoded SMS-SUBMIT PDU (outgoing SMS from Android framework)
 */
struct SmsSubmitPdu {
    std::string destination;    // Destination address
    std::string text;           // Message text (UTF-8)
    int32_t     mr;             // Message Reference
    int32_t     pid;            // Protocol Identifier
    int32_t     dcs;            // Data Coding Scheme
    int32_t     vp;             // Validity Period
    bool        reject_duplicates;
    bool        status_report;
    bool        reply_path;
    
    /**
     * Parse from hex PDU string (as received from Android RIL)
     * @param hex_pdu Hex string of the full PDU (with SMSC address)
     */
    static SmsSubmitPdu from_pdu(const std::string& hex_pdu);
};

// ===== Utility functions =====

/**
 * Convert hex string to byte vector
 */
std::vector<uint8_t> hex_to_bytes(const std::string& hex);

/**
 * Convert byte vector to hex string
 */
std::string bytes_to_hex(const std::vector<uint8_t>& data);

/**
 * BCD decode: nibble-swapped BCD byte to integer
 */
inline int bcd_decode(uint8_t b) {
    return (swap_nibbles(b) >> 4) * 10 + (swap_nibbles(b) & 0x0F);
}

/**
 * BCD encode: integer to nibble-swapped BCD byte
 */
inline uint8_t bcd_encode(int val) {
    val = val % 100;
    return swap_nibbles(static_cast<uint8_t>(((val / 10) << 4) | (val % 10)));
}

} // namespace mm_radio::utils::pdu
