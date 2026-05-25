/*
 * mm-radio HAL - PDU Helper implementations
 * SPDX-License-Identifier: Apache-2.0
 */

#include "mm_radio/utils/pdu_helpers.hpp"
#include <algorithm>
#include <sstream>
#include <iomanip>
#include <cstring>

namespace mm_radio::utils::pdu {

// ===== GSM 7-bit alphabet =====
// GSM 03.38 default 7-bit alphabet (code points 0x00-0x7F)
const wchar_t GSM7_ALPHABET[128] = {
    L'@', L'\u00a3', L'$', L'\u00a5', L'\u00e8', L'\u00e9', L'\u00f9', L'\u00ec',  // 0x00
    L'\u00f2', L'\u00c7', L'\n', L'\u00d8', L'\u00f8', L'\r', L'\u00c5', L'\u00e5', // 0x08
    L'\u0394', L'_', L'\u03a6', L'\u0393', L'\u039b', L'\u03a9', L'\u03a0', L'\u03a8', // 0x10
    L'\u03a3', L'\u0398', L'\u039e', '\x1b', L'\u00c6', L'\u00e6', L'\u00df', L'\u00c9', // 0x18
    L' ', L'!', L'"', L'#', L'\u00a4', L'%', L'&', L'\'', // 0x20
    L'(', L')', L'*', L'+', L',', L'-', L'.', L'/',      // 0x28
    L'0', L'1', L'2', L'3', L'4', L'5', L'6', L'7',      // 0x30
    L'8', L'9', L':', L';', L'<', L'=', L'>', L'?',      // 0x38
    L'\u00a1', L'A', L'B', L'C', L'D', L'E', L'F', L'G', // 0x40
    L'H', L'I', L'J', L'K', L'L', L'M', L'N', L'O',      // 0x48
    L'P', L'Q', L'R', L'S', L'T', L'U', L'V', L'W',      // 0x50
    L'X', L'Y', L'Z', L'\u00c4', L'\u00d6', L'\u00d1', L'\u00dc', L'\u00a7', // 0x58
    L'\u00bf', L'a', L'b', L'c', L'd', L'e', L'f', L'g', // 0x60
    L'h', L'i', L'j', L'k', L'l', L'm', L'n', L'o',      // 0x68
    L'p', L'q', L'r', L's', L't', L'u', L'v', L'w',      // 0x70
    L'x', L'y', L'z', L'\u00e4', L'\u00f6', L'\u00f1', L'\u00fc', L'\u00e0', // 0x78
};

// GSM 7-bit extension table (preceded by 0x1B escape)
const wchar_t GSM7_EXTENDED[128] = {
    L'\0', L'\0', L'\0', L'\0', L'\0', L'\0', L'\0', L'\0',     // 0x00
    L'\0', L'\0', L'\f',  L'\0', L'\0', L'\0', L'\0', L'\0',     // 0x08
    L'\0', L'\0', L'\0', L'\0', L'^',  L'\0', L'\0', L'\0',     // 0x10
    L'\0', L'\0', L'\0', L'\0', L'\0', L'\0', L'\0', L'\0',     // 0x18
    L'\0', L'\0', L'\0', L'\0', L'\0', L'\0', L'\0', L'\0',     // 0x20
    L'{',  L'}',  L'\0', L'\0', L'\0', L'\0', L'\0', L'\\',     // 0x28
    L'\0', L'\0', L'\0', L'\0', L'\0', L'\0', L'\0', L'\0',     // 0x30
    L'\0', L'\0', L'\0', L'\0', L'[',  L'~',  L']',  L'\0',     // 0x38
    L'|',  L'\0', L'\0', L'\0', L'\0', L'\0', L'\0', L'\0',     // 0x40
    L'\0', L'\0', L'\0', L'\0', L'\0', L'\0', L'\0', L'\0',     // 0x48
    L'\0', L'\0', L'\0', L'\0', L'\0', L'\0', L'\0', L'\0',     // 0x50
    L'\0', L'\0', L'\0', L'\0', L'\0', L'\0', L'\0', L'\0',     // 0x58
    L'\0', L'\0', L'\0', L'\0', L'\0', L'\u20ac', L'\0', L'\0', // 0x60 (0x65 = Euro)
    L'\0', L'\0', L'\0', L'\0', L'\0', L'\0', L'\0', L'\0',     // 0x68
    L'\0', L'\0', L'\0', L'\0', L'\0', L'\0', L'\0', L'\0',     // 0x70
    L'\0', L'\0', L'\0', L'\0', L'\0', L'\0', L'\0', L'\0',     // 0x78
};

// Build reverse lookup map for encoding
static std::map<wchar_t, uint8_t> build_reverse_gsm7() {
    std::map<wchar_t, uint8_t> m;
    for (int i = 0; i < 128; i++) {
        if (GSM7_ALPHABET[i] != L'\0') {
            m[GSM7_ALPHABET[i]] = static_cast<uint8_t>(i);
        }
    }
    return m;
}

// ===== Address encoding/decoding =====

std::string decode_address(const std::vector<uint8_t>& data, size_t& offset, uint8_t length) {
    if (length == 0) return "";
    
    std::string result;
    result.reserve(length);
    
    // length octet already consumed, now at Type Of Address octet
    uint8_t toa = data[offset];
    offset++;
    
    // Calculate number of bytes for semi-octet data
    size_t byte_count = (length + 1) / 2;
    
    for (size_t i = 0; i < byte_count; i++) {
        uint8_t b = data[offset + i];
        // Low nibble first, then high nibble
        result += static_cast<char>('0' + (b & 0x0F));
        uint8_t high = (b >> 4) & 0x0F;
        if (result.length() < static_cast<size_t>(length)) {
            result += static_cast<char>('0' + high);
        }
    }
    offset += byte_count;
    
    // Prepend '+' for international numbers
    if (get_ton(toa) == Ton::International) {
        result = "+" + result;
    }
    
    return result;
}

std::vector<uint8_t> encode_address(const std::string& number, Ton ton, Npi npi) {
    std::vector<uint8_t> result;
    
    std::string digits = number;
    if (!digits.empty() && digits[0] == '+') {
        digits = digits.substr(1);
        ton = Ton::International;
    }
    
    uint8_t toa = (static_cast<uint8_t>(ton) << 4) | static_cast<uint8_t>(npi);
    uint8_t len = static_cast<uint8_t>(digits.length());
    
    result.push_back(len);
    result.push_back(toa);
    
    // Semi-octet encoding (swap pairs)
    for (size_t i = 0; i < digits.length(); i += 2) {
        uint8_t low = static_cast<uint8_t>(digits[i] - '0');
        uint8_t high = (i + 1 < digits.length()) ? 
            static_cast<uint8_t>(digits[i + 1] - '0') : 0x0F;
        result.push_back((high << 4) | low);
    }
    
    return result;
}

// ===== GSM 7-bit decoding =====

std::string gsm7_decode(const std::vector<uint8_t>& data, size_t offset, size_t length) {
    std::string result;
    result.reserve(length);
    
    size_t bit_pos = 0;
    bool extended = false;
    
    for (size_t i = 0; i < length; i++) {
        size_t byte_idx = offset + (bit_pos / 8);
        size_t bit_off = bit_pos % 8;
        
        if (byte_idx >= data.size()) break;
        
        uint8_t septet = 0;
        if (bit_off <= 1) {
            septet = (data[byte_idx] >> bit_off) & 0x7F;
        } else {
            septet = ((data[byte_idx] >> bit_off) | 
                      (data[byte_idx + 1] << (8 - bit_off))) & 0x7F;
        }
        
        bit_pos += 7;
        
        if (extended) {
            if (septet < 128 && GSM7_EXTENDED[septet] != L'\0') {
                // Convert wchar_t to UTF-8
                wchar_t wc = GSM7_EXTENDED[septet];
                if (wc < 0x80) {
                    result += static_cast<char>(wc);
                } else {
                    // Simple UTF-8 encoding for BMP
                    result += static_cast<char>(0xC0 | (wc >> 6));
                    result += static_cast<char>(0x80 | (wc & 0x3F));
                }
            }
            extended = false;
        } else if (septet == 0x1B) {
            extended = true;
        } else {
            wchar_t wc = GSM7_ALPHABET[septet];
            if (wc < 0x80) {
                result += static_cast<char>(wc);
            } else {
                result += static_cast<char>(0xC0 | (wc >> 6));
                result += static_cast<char>(0x80 | (wc & 0x3F));
            }
        }
    }
    
    return result;
}

Gsm7EncodeResult gsm7_encode(const std::string& text) {
    Gsm7EncodeResult result;
    result.septet_count = 0;
    
    static auto reverse = build_reverse_gsm7();
    
    // Determine if all characters are GSM7 encodable
    for (size_t i = 0; i < text.length(); i++) {
        wchar_t wc = static_cast<unsigned char>(text[i]);
        if (wc >= 0x80) {
            // Non-ASCII, check if in extended table
            bool found = false;
            for (int j = 0; j < 128; j++) {
                if (GSM7_EXTENDED[j] == wc) { found = true; break; }
            }
            if (!found) {
                // Not encodable in GSM7, fall through to UCS2 (not implemented here)
                // For now, skip non-encodable characters
                continue;
            }
            result.septet_count += 2; // escape + code
        } else if (reverse.count(wc)) {
            result.septet_count++;
        } else if (wc == L'\n') {
            result.septet_count++;
        } else {
            result.septet_count++; // best effort
        }
    }
    
    // Pack septets
    size_t byte_count = (result.septet_count * 7 + 7) / 8;
    result.data.resize(byte_count, 0);
    
    size_t bit_pos = 0;
    size_t septet_idx = 0;
    
    for (size_t i = 0; i < text.length() && septet_idx < result.septet_count; i++) {
        wchar_t wc = static_cast<unsigned char>(text[i]);
        uint8_t code;
        bool is_ext = false;
        
        if (wc >= 0x80) {
            for (int j = 0; j < 128; j++) {
                if (GSM7_EXTENDED[j] == wc) {
                    code = static_cast<uint8_t>(j);
                    is_ext = true;
                    break;
                }
            }
        } else if (reverse.count(wc)) {
            code = reverse[wc];
        } else {
            code = 0x20; // space fallback
        }
        
        if (is_ext) {
            // Write escape character
            size_t byte_idx = bit_pos / 8;
            size_t bit_off = bit_pos % 8;
            result.data[byte_idx] |= (0x1B << bit_off);
            if (bit_off > 1) {
                result.data[byte_idx + 1] |= (0x1B >> (8 - bit_off));
            }
            bit_pos += 7;
            septet_idx++;
        }
        
        size_t byte_idx = bit_pos / 8;
        size_t bit_off = bit_pos % 8;
        result.data[byte_idx] |= (code << bit_off);
        if (bit_off > 1) {
            result.data[byte_idx + 1] |= (code >> (8 - bit_off));
        }
        bit_pos += 7;
        septet_idx++;
    }
    
    return result;
}

bool is_gsm7_encodable(const std::string& text) {
    static auto reverse = build_reverse_gsm7();
    for (auto c : text) {
        wchar_t wc = static_cast<unsigned char>(c);
        if (wc >= 0x80) return false;
        if (!reverse.count(wc) && wc != L'\n' && wc != L'\r') return false;
    }
    return true;
}

// ===== Timestamp =====

time_t decode_timestamp(const std::vector<uint8_t>& data, size_t offset) {
    struct tm tm_val = {};
    
    tm_val.tm_year = bcd_decode(data[offset]) + 100; // +2000
    tm_val.tm_mon  = bcd_decode(data[offset + 1]) - 1;
    tm_val.tm_mday = bcd_decode(data[offset + 2]);
    tm_val.tm_hour = bcd_decode(data[offset + 3]);
    tm_val.tm_min  = bcd_decode(data[offset + 4]);
    tm_val.tm_sec  = bcd_decode(data[offset + 5]);
    
    // Timezone byte (quarters of an hour, signed)
    int8_t tz = static_cast<int8_t>(data[offset + 6]);
    int tz_minutes = (tz & 0x7F) * 15 * ((tz & 0x80) ? -1 : 1);
    
    time_t ts = timegm(&tm_val);
    ts -= tz_minutes * 60;
    
    return ts;
}

std::vector<uint8_t> encode_timestamp(time_t ts) {
    struct tm tm_val;
    gmtime_r(&ts, &tm_val);
    
    std::vector<uint8_t> result(7);
    result[0] = bcd_encode(tm_val.tm_year % 100);
    result[1] = bcd_encode(tm_val.tm_mon + 1);
    result[2] = bcd_encode(tm_val.tm_mday);
    result[3] = bcd_encode(tm_val.tm_hour);
    result[4] = bcd_encode(tm_val.tm_min);
    result[5] = bcd_encode(tm_val.tm_sec);
    result[6] = 0; // UTC
    
    return result;
}

// ===== SMS-DELIVER encode =====

std::string SmsDeliverPdu::to_pdu() const {
    std::ostringstream pdu;
    
    // First octet: SMS-DELIVER flags
    uint8_t fo = 0x04; // TP-MTI = 00 (SMS-DELIVER), TP-MMS=0, TP-SRI=0, TP-UDHI=0, TP-RP=1
    
    // Originating address
    std::string digits = sender;
    if (!digits.empty() && digits[0] == '+') digits = digits.substr(1);
    uint8_t oa_len = static_cast<uint8_t>(digits.length());
    uint8_t oa_type = 0x91; // International, ISDN
    
    // Create address bytes (semi-octets)
    std::vector<uint8_t> oa_bytes;
    for (size_t i = 0; i < digits.length(); i += 2) {
        uint8_t low = static_cast<uint8_t>(digits[i] - '0') & 0x0F;
        uint8_t high = (i + 1 < digits.length()) ? 
            static_cast<uint8_t>(digits[i + 1] - '0') & 0x0F : 0x0F;
        oa_bytes.push_back((high << 4) | low);
    }
    
    // Protocol ID
    uint8_t pid = 0x00;
    
    // Data Coding Scheme (GSM 7-bit default alphabet)
    uint8_t dcs = 0x00;
    
    // Timestamp
    auto ts_bytes = encode_timestamp(timestamp);
    
    // User data
    auto encoded = gsm7_encode(text);
    uint8_t udl = static_cast<uint8_t>(encoded.septet_count);
    
    // Assemble PDU
    pdu << std::hex << std::uppercase << std::setfill('0');
    pdu << std::setw(2) << static_cast<int>(fo);
    pdu << std::setw(2) << static_cast<int>(oa_len);
    pdu << std::setw(2) << static_cast<int>(oa_type);
    for (auto b : oa_bytes) pdu << std::setw(2) << static_cast<int>(b);
    pdu << std::setw(2) << static_cast<int>(pid);
    pdu << std::setw(2) << static_cast<int>(dcs);
    for (auto b : ts_bytes) pdu << std::setw(2) << static_cast<int>(b);
    pdu << std::setw(2) << static_cast<int>(udl);
    for (auto b : encoded.data) pdu << std::setw(2) << static_cast<int>(b);
    
    return pdu.str();
}

std::string SmsDeliverPdu::to_full_pdu() const {
    std::ostringstream pdu;
    pdu << std::hex << std::uppercase << std::setfill('0');
    
    // SMSC address (length + type + digits)
    std::string smsc_digits = smsc;
    if (!smsc_digits.empty() && smsc_digits[0] == '+') {
        smsc_digits = smsc_digits.substr(1);
    }
    if (smsc_digits.empty()) {
        pdu << "00"; // No SMSC address
    } else {
        uint8_t smsc_len = static_cast<uint8_t>(smsc_digits.length());
        pdu << std::setw(2) << static_cast<int>(smsc_len);
        pdu << "91"; // International, ISDN
        for (size_t i = 0; i < smsc_digits.length(); i += 2) {
            uint8_t low = static_cast<uint8_t>(smsc_digits[i] - '0') & 0x0F;
            uint8_t high = (i + 1 < smsc_digits.length()) ? 
                static_cast<uint8_t>(smsc_digits[i + 1] - '0') & 0x0F : 0x0F;
            pdu << std::setw(2) << static_cast<int>((high << 4) | low);
        }
    }
    
    pdu << to_pdu();
    return pdu.str();
}

// ===== SMS-SUBMIT decode =====

SmsSubmitPdu SmsSubmitPdu::from_pdu(const std::string& hex_pdu) {
    SmsSubmitPdu result = {};
    auto bytes = hex_to_bytes(hex_pdu);
    
    if (bytes.size() < 2) return result;
    
    size_t offset = 0;
    
    // Skip SMSC address
    uint8_t smsc_len = bytes[offset];
    offset += 1 + smsc_len;
    
    if (offset >= bytes.size()) return result;
    
    // First octet (TP-MTI and flags)
    uint8_t fo = bytes[offset++];
    result.reject_duplicates = (fo & 0x04) != 0;
    result.reply_path = (fo & 0x80) != 0;
    result.status_report = (fo & 0x20) != 0;
    
    // Message Reference
    result.mr = bytes[offset++];
    
    // Destination address
    uint8_t da_len = bytes[offset++];
    uint8_t da_type = bytes[offset++];
    
    size_t da_byte_count = (da_len + 1) / 2;
    result.destination = decode_address(bytes, offset, da_len);
    offset = offset - da_byte_count + da_byte_count; // adjust for decode_address side effects
    
    // Actually, decode_address already consumed the bytes. Let's recalculate:
    // decode_address consumed toa + da_byte_count bytes
    offset = offset + da_byte_count;
    
    // Protocol Identifier
    result.pid = bytes[offset++];
    
    // Data Coding Scheme
    result.dcs = bytes[offset++];
    
    // Validity Period
    if (offset < bytes.size()) {
        result.vp = bytes[offset++];
    }
    
    // User Data Length
    uint8_t udl = bytes[offset++];
    
    // User Data (GSM 7-bit)
    result.text = gsm7_decode(bytes, offset, udl);
    
    return result;
}

// ===== Hex/bytes utility =====

std::vector<uint8_t> hex_to_bytes(const std::string& hex) {
    std::vector<uint8_t> bytes;
    for (size_t i = 0; i + 1 < hex.length(); i += 2) {
        std::string byte_str = hex.substr(i, 2);
        bytes.push_back(static_cast<uint8_t>(std::stoul(byte_str, nullptr, 16)));
    }
    return bytes;
}

std::string bytes_to_hex(const std::vector<uint8_t>& data) {
    std::ostringstream oss;
    oss << std::hex << std::uppercase << std::setfill('0');
    for (auto b : data) {
        oss << std::setw(2) << static_cast<int>(b);
    }
    return oss.str();
}

} // namespace mm_radio::utils::pdu
