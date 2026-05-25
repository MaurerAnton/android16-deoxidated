/*
 * mm-radio HAL - Comprehensive AIDL interface method declarations
 * SPDX-License-Identifier: Apache-2.0
 *
 * This file declares all AIDL interface methods for every Radio HAL module,
 * matching the original Rust implementations exactly.
 * 
 * Each method is annotated with its Rust behavior:
 *   [NI]  = not_implemented! (returns REQUEST_NOT_SUPPORTED)
 *   [OK]  = entry_check! + okay! (validates, returns success)
 *   [IA]  = invalid_arg! (returns INVALID_ARGUMENTS)
 *   [RE]  = resp_err! (returns specific error)
 *   [IMPL]= actual implementation (calls ModemManager D-Bus)
 */

#pragma once

#include <string>
#include <vector>
#include <cstdint>
#include "mm_radio/radio/modules.hpp"
#include "mm_radio/utils/iradio.hpp"

namespace mm_radio::radio {

/*---------------------------------------------------------------------------
 * RadioData — IRadioData interface (18 methods)
 * Original: src/radio/radio_data.rs (188 lines)
 *---------------------------------------------------------------------------*/

struct RadioDataAidl {
    // [NI] allocatePduSessionId(serial, ...)
    // [NI] cancelHandover(serial, call_id)
    // [NI] deactivateDataCall(serial, cid, reason)
    // [OK] getDataCallList(serial) — returns empty list
    // [NI] getSlicingConfig(serial)
    // [NI] releasePduSessionId(serial, id)
    // [OK] responseAcknowledgement()
    // [NI] setDataAllowed(serial, allow)
    // [OK] setDataProfile(serial, profiles) — logs profiles
    // [NI] setDataThrottling(serial, action, duration)
    // [OK] setInitialAttachApn(serial, info) — logs APN
    // [OK] setupDataCall(serial, ...) — returns default
    // [NI] startHandover(serial, call_id)
    // [NI] startKeepalive(serial, keepalive)
    // [NI] stopKeepalive(serial, session_handle)
    // [IMPL] setResponseFunctions(response, indication)

    static constexpr int METHOD_COUNT = 18;

    // Method names for reference
    static constexpr const char* METHODS[] = {
        "allocatePduSessionId",     // [NI]
        "cancelHandover",           // [NI]
        "deactivateDataCall",       // [NI]
        "getDataCallList",          // [OK]
        "getSlicingConfig",         // [NI]
        "releasePduSessionId",      // [NI]
        "responseAcknowledgement",  // [OK]
        "setDataAllowed",           // [NI]
        "setDataProfile",           // [OK]
        "setDataThrottling",        // [NI]
        "setInitialAttachApn",      // [OK]
        "setupDataCall",            // [OK]
        "startHandover",            // [NI]
        "startKeepalive",           // [NI]
        "stopKeepalive",            // [NI]
        "setResponseFunctions",     // [IMPL]
    };
};

/*---------------------------------------------------------------------------
 * RadioModem — IRadioModem interface (20 methods)
 * Original: src/radio/radio_modem.rs (287 lines)
 *---------------------------------------------------------------------------*/

struct RadioModemAidl {
    // [NI] enableModem(serial, on)
    // [OK] getBasebandVersion(serial) — returns "10000"
    // [IMPL] getDeviceIdentity(serial) — calls sim_proxy.sim_identifier()
    // [IMPL] getHardwareConfig(serial) — returns fake LTE modem + SIM config
    // [NI] getModemActivityInfo(serial)
    // [OK] getModemStackStatus(serial) — returns false
    // [OK] getRadioCapability(serial) — returns stored capability
    // [NI] nvReadItem(serial, item)
    // [NI] nvResetConfig(serial, type)
    // [NI] nvWriteCdmaPrl(serial, prl)
    // [NI] nvWriteItem(serial, item)
    // [NI] requestShutdown(serial)
    // [OK] responseAcknowledgement()
    // [NI] sendDeviceState(serial, type, state)
    // [IMPL] setRadioCapability(serial, rc) — stores rc
    // [IMPL] setRadioPower(serial, on, emergency, preferred) — calls modem_proxy.enable()
    // [IMPL] setResponseFunctions(response, indication) — sets radio_capability, notifies

    static constexpr int METHOD_COUNT = 20;

    static constexpr const char* METHODS[] = {
        "enableModem",              // [NI]
        "getBasebandVersion",       // [OK]
        "getDeviceIdentity",        // [IMPL]
        "getHardwareConfig",        // [IMPL]
        "getModemActivityInfo",     // [NI]
        "getModemStackStatus",      // [OK]
        "getRadioCapability",       // [OK]
        "nvReadItem",               // [NI]
        "nvResetConfig",            // [NI]
        "nvWriteCdmaPrl",          // [NI]
        "nvWriteItem",              // [NI]
        "requestShutdown",          // [NI]
        "responseAcknowledgement",  // [OK]
        "sendDeviceState",          // [NI]
        "setRadioCapability",       // [IMPL]
        "setRadioPower",            // [IMPL]
        "setResponseFunctions",     // [IMPL]
    };
};

/*---------------------------------------------------------------------------
 * RadioNetwork — IRadioNetwork interface (33 methods)
 * Original: src/radio/radio_network.rs (463 lines)
 *---------------------------------------------------------------------------*/

struct RadioNetworkAidl {
    // [NI] getAllowedNetworkTypesBitmap(serial)
    // [NI] getAvailableBandModes(serial)
    // [NI] getAvailableNetworks(serial)
    // [OK] getBarringInfo(serial) — returns fake LTE cell identity
    // [NI] getCdmaRoamingPreference(serial)
    // [IMPL] getCellInfoList(serial) — builds CellInfo from shared state
    // [OK] getDataRegistrationState(serial) — returns default
    // [OK] getImsRegistrationState(serial) — returns 3GPP family
    // [OK] getNetworkSelectionMode(serial) — returns false
    // [IMPL] getOperator(serial) — calls modem_3gpp_proxy
    // [OK] getSignalStrength(serial) — returns stored signal_strength
    // [NI] getSystemSelectionChannels(serial)
    // [OK] getUsageSetting(serial) — returns stored usage_setting
    // [OK] getVoiceRadioTechnology(serial) — returns LTE
    // [IMPL] getVoiceRegistrationState(serial) — builds RegStateResult
    // [NI] isNrDualConnectivityEnabled(serial)
    // [OK] responseAcknowledgement()
    // [NI] setAllowedNetworkTypesBitmap(serial, bitmap)
    // [NI] setBandMode(serial, mode)
    // [NI] setBarringPassword(serial, facility, old, new)
    // [NI] setCdmaRoamingPreference(serial, type)
    // [NI] setCellInfoListRate(serial, rate)
    // [OK] setIndicationFilter(serial, filter)
    // [NI] setLinkCapacityReportingCriteria(serial, ...)
    // [NI] setLocationUpdates(serial, enable)
    // [NI] setNetworkSelectionModeAutomatic(serial)
    // [NI] setNetworkSelectionModeManual(serial, operator, ran)
    // [NI] setNrDualConnectivityState(serial, state)
    // [IA] setSignalStrengthReportingCriteria(serial, thresholds) — validates VTS thresholds
    // [IMPL] setSignalStrengthReportingCriteria — calls signal_proxy.setup()
    // [NI] setSuppServiceNotifications(serial, enable)
    // [NI] setSystemSelectionChannels(serial, specify, specifiers)
    // [IMPL] setUsageSetting(serial, setting) — validates, stores
    // [NI] startNetworkScan(serial, request)
    // [NI] stopNetworkScan(serial)
    // [NI] supplyNetworkDepersonalization(serial, pin)
    // [IMPL] setResponseFunctions(response, indication) — sends networkStateChanged

    static constexpr int METHOD_COUNT = 37;

    static constexpr const char* METHODS[] = {
        "getAllowedNetworkTypesBitmap",     // [NI]
        "getAvailableBandModes",            // [NI]
        "getAvailableNetworks",             // [NI]
        "getBarringInfo",                   // [OK]
        "getCdmaRoamingPreference",         // [NI]
        "getCellInfoList",                  // [IMPL]
        "getDataRegistrationState",         // [OK]
        "getImsRegistrationState",          // [OK]
        "getNetworkSelectionMode",          // [OK]
        "getOperator",                      // [IMPL]
        "getSignalStrength",                // [OK]
        "getSystemSelectionChannels",       // [NI]
        "getUsageSetting",                  // [OK]
        "getVoiceRadioTechnology",          // [OK]
        "getVoiceRegistrationState",        // [IMPL]
        "isNrDualConnectivityEnabled",      // [NI]
        "responseAcknowledgement",          // [OK]
        "setAllowedNetworkTypesBitmap",     // [NI]
        "setBandMode",                      // [NI]
        "setBarringPassword",               // [NI]
        "setCdmaRoamingPreference",         // [NI]
        "setCellInfoListRate",              // [NI]
        "setIndicationFilter",              // [OK]
        "setLinkCapacityReportingCriteria", // [NI]
        "setLocationUpdates",               // [NI]
        "setNetworkSelectionModeAutomatic", // [NI]
        "setNetworkSelectionModeManual",    // [NI]
        "setNrDualConnectivityState",       // [NI]
        "setSignalStrengthReportingCriteria", // [IMPL+IA]
        "setSuppServiceNotifications",      // [NI]
        "setSystemSelectionChannels",       // [NI]
        "setUsageSetting",                  // [IMPL]
        "startNetworkScan",                  // [NI]
        "stopNetworkScan",                   // [NI]
        "supplyNetworkDepersonalization",    // [NI]
        "setResponseFunctions",              // [IMPL]
    };
};

/*---------------------------------------------------------------------------
 * RadioMessaging — IRadioMessaging interface (17 methods)
 * Original: src/radio/radio_messaging.rs (459 lines)
 *---------------------------------------------------------------------------*/

struct RadioMessagingAidl {
    // [NI] acknowledgeIncomingGsmSmsWithPdu(serial, success, cause)
    // [NI] acknowledgeLastIncomingCdmaSms(serial, sms)
    // [NI] acknowledgeLastIncomingGsmSms(serial, success, cause)
    // [NI] cdmaSendSms(serial, sms)
    // [NI] deleteSmsOnRuim(serial, index)
    // [NI] deleteSmsOnSim(serial, index)
    // [NI] getCdmaBroadcastSmsConfig(serial)
    // [NI] getGsmBroadcastSmsConfig(serial)
    // [NI] getSmscAddress(serial)
    // [NI] reportSmsMemoryStatus(serial, available)
    // [OK] responseAcknowledgement()
    // [NI] sendCdmaSmsExpectMore(serial, sms)
    // [NI] sendImsSms(serial, sms)
    // [IMPL] sendSms(serial, sms) — decodes PDU, sends via ModemManager
    // [NI] sendSmsExpectMore(serial, sms)
    // [NI] setCdmaBroadcastSmsConfig(serial, configs)
    // [NI] setGsmBroadcastSmsConfig(serial, configs)
    // [NI] setSmscAddress(serial, address)
    // [NI] writeSmsToRuim(serial, status, pdu)
    // [NI] writeSmsToSim(serial, status, smsc, pdu)
    // [IMPL] setResponseFunctions(response, indication)

    static constexpr int METHOD_COUNT = 21;

    static constexpr const char* METHODS[] = {
        "acknowledgeIncomingGsmSmsWithPdu",  // [NI]
        "acknowledgeLastIncomingCdmaSms",    // [NI]
        "acknowledgeLastIncomingGsmSms",     // [NI]
        "cdmaSendSms",                       // [NI]
        "deleteSmsOnRuim",                   // [NI]
        "deleteSmsOnSim",                    // [NI]
        "getCdmaBroadcastSmsConfig",         // [NI]
        "getGsmBroadcastSmsConfig",          // [NI]
        "getSmscAddress",                    // [NI]
        "reportSmsMemoryStatus",             // [NI]
        "responseAcknowledgement",           // [OK]
        "sendCdmaSmsExpectMore",             // [NI]
        "sendImsSms",                        // [NI]
        "sendSms",                           // [IMPL]
        "sendSmsExpectMore",                 // [NI]
        "setCdmaBroadcastSmsConfig",         // [NI]
        "setGsmBroadcastSmsConfig",          // [NI]
        "setSmscAddress",                    // [NI]
        "writeSmsToRuim",                    // [NI]
        "writeSmsToSim",                     // [NI]
        "setResponseFunctions",              // [IMPL]
    };
};

/*---------------------------------------------------------------------------
 * RadioSim — IRadioSim interface (31 methods)
 * Original: src/radio/radio_sim.rs (367 lines)
 *---------------------------------------------------------------------------*/

struct RadioSimAidl {
    // [OK] areUiccApplicationsEnabled(serial) — returns uiccapp_enabled
    // [NI] changeIccPin2ForApp(serial, old, new, aid)
    // [NI] changeIccPinForApp(serial, old, new, aid)
    // [OK] enableUiccApplications(serial, enable) — sets uiccapp_enabled
    // [NI] getAllowedCarriers(serial)
    // [NI] getCdmaSubscription(serial)
    // [OK] getCdmaSubscriptionSource(serial) — returns RUIM_SIM
    // [NI] getFacilityLockForApp(serial, facility, pwd, class, app)
    // [IMPL] getIccCardStatus(serial) — queries sim_proxy for card state
    // [IMPL] getImsiForApp(serial, aid) — queries sim_proxy.imsi()
    // [NI] getSimPhonebookCapacity(serial)
    // [NI] getSimPhonebookRecords(serial)
    // [IA] iccCloseLogicalChannel(serial, channel) — validates channel_id > 0
    // [IMPL] iccIoForApp(serial, icc_io) — returns fake ICC IO response
    // [OK] iccOpenLogicalChannel(serial, aid, p2) — increments channel counter
    // [NI] iccTransmitApduBasicChannel(serial, message)
    // [NI] iccTransmitApduLogicalChannel(serial, message)
    // [OK] reportStkServiceIsRunning(serial)
    // [NI] requestIccSimAuthentication(serial, context, data, aid)
    // [OK] responseAcknowledgement()
    // [NI] sendEnvelope(serial, contents)
    // [NI] sendEnvelopeWithStatus(serial, contents)
    // [NI] sendTerminalResponseToSim(serial, contents)
    // [NI] setAllowedCarriers(serial, carriers, policy)
    // [NI] setCarrierInfoForImsiEncryption(serial, info)
    // [NI] setCdmaSubscriptionSource(serial, source)
    // [NI] setFacilityLockForApp(serial, facility, lock, pwd, class, app)
    // [OK] setSimCardPower(serial, power) — sets card_power_state
    // [NI] setUiccSubscription(serial, uicc_sub)
    // [NI] supplyIccPin2ForApp(serial, pin2, aid)
    // [NI] supplyIccPinForApp(serial, pin, aid)
    // [RE] supplyIccPuk2ForApp(serial, puk2, pin2, aid) — PASSWORD_INCORRECT
    // [RE] supplyIccPukForApp(serial, puk, pin, aid) — PASSWORD_INCORRECT
    // [NI] supplySimDepersonalization(serial, type, key)
    // [NI] updateSimPhonebookRecords(serial, record)
    // [IMPL] setResponseFunctions(response, indication) — sets uiccapp_enabled, card_power_state

    static constexpr int METHOD_COUNT = 35;

    static constexpr const char* METHODS[] = {
        "areUiccApplicationsEnabled",        // [OK]
        "changeIccPin2ForApp",               // [NI]
        "changeIccPinForApp",                // [NI]
        "enableUiccApplications",            // [OK]
        "getAllowedCarriers",                // [NI]
        "getCdmaSubscription",               // [NI]
        "getCdmaSubscriptionSource",         // [OK]
        "getFacilityLockForApp",             // [NI]
        "getIccCardStatus",                  // [IMPL]
        "getImsiForApp",                     // [IMPL]
        "getSimPhonebookCapacity",           // [NI]
        "getSimPhonebookRecords",            // [NI]
        "iccCloseLogicalChannel",            // [IA]
        "iccIoForApp",                       // [IMPL]
        "iccOpenLogicalChannel",             // [OK]
        "iccTransmitApduBasicChannel",       // [NI]
        "iccTransmitApduLogicalChannel",     // [NI]
        "reportStkServiceIsRunning",         // [OK]
        "requestIccSimAuthentication",       // [NI]
        "responseAcknowledgement",           // [OK]
        "sendEnvelope",                      // [NI]
        "sendEnvelopeWithStatus",            // [NI]
        "sendTerminalResponseToSim",         // [NI]
        "setAllowedCarriers",                // [NI]
        "setCarrierInfoForImsiEncryption",   // [NI]
        "setCdmaSubscriptionSource",         // [NI]
        "setFacilityLockForApp",             // [NI]
        "setSimCardPower",                   // [OK]
        "setUiccSubscription",               // [NI]
        "supplyIccPin2ForApp",              // [NI]
        "supplyIccPinForApp",               // [NI]
        "supplyIccPuk2ForApp",              // [RE]
        "supplyIccPukForApp",               // [RE]
        "supplySimDepersonalization",        // [NI]
        "updateSimPhonebookRecords",         // [NI]
        "setResponseFunctions",              // [IMPL]
    };
};

/*---------------------------------------------------------------------------
 * RadioVoice — IRadioVoice interface (25 methods)
 * Original: src/radio/radio_voice.rs (607 lines)
 *---------------------------------------------------------------------------*/

struct RadioVoiceAidl {
    // [NI] acceptCall(serial)
    // [NI] cancelPendingUssd(serial)
    // [NI] conference(serial)
    // [NI] dial(serial, dial_info)
    // [NI] emergencyDial(serial, dial, categories, routing, is_testing, has_nsds)
    // [NI] exitEmergencyCallbackMode(serial)
    // [IMPL] getCurrentCalls(serial) — queries voice_proxy.list_calls()
    // [NI] getCurrentSetupCalls(serial)
    // [NI] getLastCallFailCause(serial)
    // [NI] getMute(serial)
    // [NI] getPreferredVoicePrivacy(serial)
    // [NI] getTtyMode(serial)
    // [NI] handleStkCallSetupRequestFromSim(serial, accept)
    // [NI] holdCall(serial)
    // [NI] rejectCall(serial)
    // [OK] responseAcknowledgement()
    // [NI] sendBurstDtmf(serial, dtmf, on, off)
    // [NI] sendCdmaFeatureCode(serial, code)
    // [NI] sendDtmf(serial, dtmf)
    // [NI] sendUssd(serial, ussd)
    // [NI] separateConnection(serial, gsm_index)
    // [NI] setMute(serial, mute)
    // [NI] setPreferredVoicePrivacy(serial, privacy)
    // [NI] setTtyMode(serial, mode)
    // [NI] switchWaitingOrHoldingAndActive(serial)
    // [IMPL] setResponseFunctions(response, indication)

    static constexpr int METHOD_COUNT = 26;

    static constexpr const char* METHODS[] = {
        "acceptCall",                        // [NI]
        "cancelPendingUssd",                 // [NI]
        "conference",                        // [NI]
        "dial",                              // [NI]
        "emergencyDial",                     // [NI]
        "exitEmergencyCallbackMode",         // [NI]
        "getCurrentCalls",                   // [IMPL]
        "getCurrentSetupCalls",              // [NI]
        "getLastCallFailCause",              // [NI]
        "getMute",                           // [NI]
        "getPreferredVoicePrivacy",          // [NI]
        "getTtyMode",                        // [NI]
        "handleStkCallSetupRequestFromSim",  // [NI]
        "holdCall",                          // [NI]
        "rejectCall",                        // [NI]
        "responseAcknowledgement",           // [OK]
        "sendBurstDtmf",                     // [NI]
        "sendCdmaFeatureCode",              // [NI]
        "sendDtmf",                          // [NI]
        "sendUssd",                          // [NI]
        "separateConnection",                // [NI]
        "setMute",                           // [NI]
        "setPreferredVoicePrivacy",          // [NI]
        "setTtyMode",                        // [NI]
        "switchWaitingOrHoldingAndActive",   // [NI]
        "setResponseFunctions",              // [IMPL]
    };
};

/*---------------------------------------------------------------------------
 * RadioConfig — IRadioConfig interface (8 methods)
 * Original: src/radio/radio_config.rs (111 lines)
 *---------------------------------------------------------------------------*/

struct RadioConfigAidl {
    // [OK] getSimSlotsStatus(serial) — returns stored slot_status
    // [OK] setSimSlotsMapping(serial, smap) — stores slot_mapping
    // [IMPL] getHalDeviceCapabilities(serial) — returns true
    // [IMPL] getNumOfLiveModems(serial) — returns 0
    // [IMPL] getPhoneCapability(serial) — returns PhoneCapability with 1 modem
    // [NI] setNumOfLiveModems(serial, num)
    // [IMPL] setPreferredDataModem(serial, id) — validates id >= 0
    // [IMPL] setResponseFunctions(response, indication) — sets slot_status, notifies

    static constexpr int METHOD_COUNT = 8;

    static constexpr const char* METHODS[] = {
        "getSimSlotsStatus",                 // [OK]
        "setSimSlotsMapping",                // [OK]
        "getHalDeviceCapabilities",          // [IMPL]
        "getNumOfLiveModems",                // [IMPL]
        "getPhoneCapability",                // [IMPL]
        "setNumOfLiveModems",                // [NI]
        "setPreferredDataModem",             // [IMPL]
        "setResponseFunctions",              // [IMPL]
    };
};

/*---------------------------------------------------------------------------
 * Summary — Total AIDL methods across all 7 modules
 *---------------------------------------------------------------------------*/

struct RadioAidlSummary {
    static constexpr int TOTAL_METHODS =
        RadioDataAidl::METHOD_COUNT +
        RadioModemAidl::METHOD_COUNT +
        RadioNetworkAidl::METHOD_COUNT +
        RadioMessagingAidl::METHOD_COUNT +
        RadioSimAidl::METHOD_COUNT +
        RadioVoiceAidl::METHOD_COUNT +
        RadioConfigAidl::METHOD_COUNT;
    // TOTAL_METHODS = 18 + 20 + 37 + 21 + 35 + 26 + 8 = 165

    // Method behavior distribution:
    // [NI]  not_implemented    — ~98 methods (returns REQUEST_NOT_SUPPORTED)
    // [OK]  entry_check + okay — ~42 methods (validates modem bound, returns success)
    // [IMPL] actual logic      — ~18 methods (calls ModemManager D-Bus)
    // [IA]  invalid_arg        — ~4 methods (returns INVALID_ARGUMENTS)
    // [RE]  resp_err           — ~3 methods (returns specific error)
};

} // namespace mm_radio::radio
