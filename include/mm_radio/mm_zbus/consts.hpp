/*
 * mm-radio HAL (https://github.com/GloDroid/mm-radio)
 *
 * SPDX-License-Identifier: Apache-2.0
 * Copyright (C) 2023 The GloDroid Project
 * C++ translation: ModemManager state constants
 */

#pragma once

#include <cstdint>

namespace mm_radio::mm_zbus::consts {

// MMModemState
namespace mm_modem_state {
    constexpr int32_t FAILED        = -1;
    constexpr int32_t UNKNOWN       = 0;
    constexpr int32_t INITIALIZING  = 1;
    constexpr int32_t LOCKED        = 2;
    constexpr int32_t DISABLED      = 3;
    constexpr int32_t DISABLING     = 4;
    constexpr int32_t ENABLING      = 5;
    constexpr int32_t ENABLED       = 6;
    constexpr int32_t SEARCHING     = 7;
    constexpr int32_t REGISTERED    = 8;
    constexpr int32_t DISCONNECTING = 9;
    constexpr int32_t CONNECTING    = 10;
    constexpr int32_t CONNECTED     = 11;
}

// MMModem3gppUssdSessionState
namespace mm_modem_3gpp_ussd_session_state {
    constexpr uint32_t UNKNOWN       = 0;
    constexpr uint32_t IDLE          = 1;
    constexpr uint32_t ACTIVE        = 2;
    constexpr uint32_t USER_RESPONSE = 3;
}

// MMCallDirection
namespace mm_call_direction {
    constexpr int32_t UNKNOWN  = 0;
    constexpr int32_t INCOMING = 1;
    constexpr int32_t OUTGOING = 2;
}

// MMCallState
namespace mm_call_state {
    constexpr int32_t UNKNOWN      = 0;
    constexpr int32_t DIALING      = 1;
    constexpr int32_t RINGING_OUT  = 2;
    constexpr int32_t RINGING_IN   = 3;
    constexpr int32_t ACTIVE       = 4;
    constexpr int32_t HELD         = 5;
    constexpr int32_t WAITING      = 6;
    constexpr int32_t TERMINATED   = 7;
}

// MMSmsState
namespace mm_sms_state {
    constexpr uint32_t UNKNOWN   = 0;
    constexpr uint32_t STORED    = 1;
    constexpr uint32_t RECEIVING = 2;
    constexpr uint32_t RECEIVED  = 3;
    constexpr uint32_t SENDING   = 4;
    constexpr uint32_t SENT      = 5;
}

} // namespace mm_radio::mm_zbus::consts
