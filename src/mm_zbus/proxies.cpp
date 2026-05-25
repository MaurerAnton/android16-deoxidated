/*
 * mm-radio HAL - ModemManager D-Bus proxy implementations
 * SPDX-License-Identifier: Apache-2.0
 */

#include "mm_radio/mm_zbus/proxies.hpp"
#include <android/log.h>

namespace mm_radio::mm_zbus {

// ===== ModemProxy =====

std::string ModemProxy::command(const std::string& cmd, uint32_t timeout) {
    return proxy_->callMethod("Command")
        .onInterface(IFACE)
        .withArguments(cmd, timeout)
        .storeResultsTo<std::string>();
}

sdbus::ObjectPath ModemProxy::create_bearer(const std::map<std::string, sdbus::Variant>& props) {
    return proxy_->callMethod("CreateBearer")
        .onInterface(IFACE)
        .withArguments(props)
        .storeResultsTo<sdbus::ObjectPath>();
}

void ModemProxy::delete_bearer(const sdbus::ObjectPath& bearer) {
    proxy_->callMethod("DeleteBearer")
        .onInterface(IFACE)
        .withArguments(bearer);
}

void ModemProxy::enable(bool on) {
    proxy_->callMethod("Enable")
        .onInterface(IFACE)
        .withArguments(on);
}

void ModemProxy::factory_reset(const std::string& code) {
    proxy_->callMethod("FactoryReset")
        .onInterface(IFACE)
        .withArguments(code);
}

std::vector<sdbus::ObjectPath> ModemProxy::list_bearers() {
    return proxy_->callMethod("ListBearers")
        .onInterface(IFACE)
        .storeResultsTo<std::vector<sdbus::ObjectPath>>();
}

void ModemProxy::reset() {
    proxy_->callMethod("Reset").onInterface(IFACE);
}

void ModemProxy::set_current_bands(const std::vector<uint32_t>& bands) {
    proxy_->callMethod("SetCurrentBands")
        .onInterface(IFACE)
        .withArguments(bands);
}

void ModemProxy::set_current_capabilities(uint32_t caps) {
    proxy_->callMethod("SetCurrentCapabilities")
        .onInterface(IFACE)
        .withArguments(caps);
}

void ModemProxy::set_current_modes(const std::pair<uint32_t, uint32_t>& modes) {
    proxy_->callMethod("SetCurrentModes")
        .onInterface(IFACE)
        .withArguments(modes);
}

void ModemProxy::set_power_state(uint32_t state) {
    proxy_->callMethod("SetPowerState")
        .onInterface(IFACE)
        .withArguments(state);
}

void ModemProxy::set_primary_sim_slot(uint32_t slot) {
    proxy_->callMethod("SetPrimarySimSlot")
        .onInterface(IFACE)
        .withArguments(slot);
}

// Properties
uint32_t ModemProxy::access_technologies() {
    return proxy_->getProperty("AccessTechnologies")
        .onInterface(IFACE);
}

std::vector<sdbus::ObjectPath> ModemProxy::bearers() {
    return proxy_->getProperty("Bearers")
        .onInterface(IFACE);
}

std::string ModemProxy::carrier_configuration() {
    return proxy_->getProperty("CarrierConfiguration")
        .onInterface(IFACE);
}

std::string ModemProxy::carrier_configuration_revision() {
    return proxy_->getProperty("CarrierConfigurationRevision")
        .onInterface(IFACE);
}

std::vector<uint32_t> ModemProxy::current_bands() {
    return proxy_->getProperty("CurrentBands")
        .onInterface(IFACE);
}

uint32_t ModemProxy::current_capabilities() {
    return proxy_->getProperty("CurrentCapabilities")
        .onInterface(IFACE);
}

std::pair<uint32_t, uint32_t> ModemProxy::current_modes() {
    return proxy_->getProperty("CurrentModes")
        .onInterface(IFACE);
}

std::string ModemProxy::device() {
    return proxy_->getProperty("Device").onInterface(IFACE);
}

std::string ModemProxy::device_identifier() {
    return proxy_->getProperty("DeviceIdentifier").onInterface(IFACE);
}

std::vector<std::string> ModemProxy::drivers() {
    return proxy_->getProperty("Drivers").onInterface(IFACE);
}

std::string ModemProxy::equipment_identifier() {
    return proxy_->getProperty("EquipmentIdentifier").onInterface(IFACE);
}

std::string ModemProxy::hardware_revision() {
    return proxy_->getProperty("HardwareRevision").onInterface(IFACE);
}

std::string ModemProxy::manufacturer() {
    return proxy_->getProperty("Manufacturer").onInterface(IFACE);
}

uint32_t ModemProxy::max_active_bearers() {
    return proxy_->getProperty("MaxActiveBearers").onInterface(IFACE);
}

uint32_t ModemProxy::max_active_multiplexed_bearers() {
    return proxy_->getProperty("MaxActiveMultiplexedBearers").onInterface(IFACE);
}

uint32_t ModemProxy::max_bearers() {
    return proxy_->getProperty("MaxBearers").onInterface(IFACE);
}

std::string ModemProxy::model() {
    return proxy_->getProperty("Model").onInterface(IFACE);
}

std::vector<std::string> ModemProxy::own_numbers() {
    return proxy_->getProperty("OwnNumbers").onInterface(IFACE);
}

std::string ModemProxy::plugin() {
    return proxy_->getProperty("Plugin").onInterface(IFACE);
}

std::string ModemProxy::primary_port() {
    return proxy_->getProperty("PrimaryPort").onInterface(IFACE);
}

uint32_t ModemProxy::primary_sim_slot() {
    return proxy_->getProperty("PrimarySimSlot").onInterface(IFACE);
}

std::string ModemProxy::revision() {
    return proxy_->getProperty("Revision").onInterface(IFACE);
}

std::pair<uint32_t, bool> ModemProxy::signal_quality() {
    return proxy_->getProperty("SignalQuality").onInterface(IFACE);
}

sdbus::ObjectPath ModemProxy::sim() {
    return proxy_->getProperty("Sim").onInterface(IFACE);
}

std::vector<sdbus::ObjectPath> ModemProxy::sim_slots() {
    return proxy_->getProperty("SimSlots").onInterface(IFACE);
}

int32_t ModemProxy::state() {
    return proxy_->getProperty("State").onInterface(IFACE);
}

uint32_t ModemProxy::state_failed_reason() {
    return proxy_->getProperty("StateFailedReason").onInterface(IFACE);
}

std::vector<uint32_t> ModemProxy::supported_bands() {
    return proxy_->getProperty("SupportedBands").onInterface(IFACE);
}

std::vector<uint32_t> ModemProxy::supported_capabilities() {
    return proxy_->getProperty("SupportedCapabilities").onInterface(IFACE);
}

uint32_t ModemProxy::supported_ip_families() {
    return proxy_->getProperty("SupportedIpFamilies").onInterface(IFACE);
}

std::vector<std::pair<uint32_t, uint32_t>> ModemProxy::supported_modes() {
    return proxy_->getProperty("SupportedModes").onInterface(IFACE);
}

uint32_t ModemProxy::unlock_required() {
    return proxy_->getProperty("UnlockRequired").onInterface(IFACE);
}

std::map<uint32_t, uint32_t> ModemProxy::unlock_retries() {
    return proxy_->getProperty("UnlockRetries").onInterface(IFACE);
}

uint32_t ModemProxy::power_state() {
    return proxy_->getProperty("PowerState").onInterface(IFACE);
}

std::vector<std::pair<std::string, uint32_t>> ModemProxy::ports() {
    return proxy_->getProperty("Ports").onInterface(IFACE);
}

std::unique_ptr<sdbus::Signal> ModemProxy::receive_state_changed() {
    return proxy_->createSignal("StateChanged").onInterface(IFACE);
}

// ===== SimProxy =====

std::string SimProxy::sim_identifier() {
    return proxy_->getProperty("SimIdentifier").onInterface(IFACE);
}

std::string SimProxy::operator_identifier() {
    return proxy_->getProperty("OperatorIdentifier").onInterface(IFACE);
}

std::string SimProxy::operator_name() {
    return proxy_->getProperty("OperatorName").onInterface(IFACE);
}

std::string SimProxy::emergency_numbers() {
    return proxy_->getProperty("EmergencyNumbers").onInterface(IFACE);
}

bool SimProxy::emergency_numbers_initialized() {
    return proxy_->getProperty("EmergencyNumbersInitialized").onInterface(IFACE);
}

// ===== MessagingProxy =====

sdbus::ObjectPath MessagingProxy::create_sms(const std::map<std::string, sdbus::Variant>& props) {
    return proxy_->callMethod("Create")
        .onInterface(IFACE)
        .withArguments(props)
        .storeResultsTo<sdbus::ObjectPath>();
}

void MessagingProxy::delete_sms(const sdbus::ObjectPath& sms) {
    proxy_->callMethod("Delete")
        .onInterface(IFACE)
        .withArguments(sms);
}

std::vector<sdbus::ObjectPath> MessagingProxy::list_sms() {
    return proxy_->callMethod("List")
        .onInterface(IFACE)
        .storeResultsTo<std::vector<sdbus::ObjectPath>>();
}

// ===== SmsProxy =====

void SmsProxy::send_sms() {
    proxy_->callMethod("Send").onInterface(IFACE);
}

void SmsProxy::store_sms() {
    proxy_->callMethod("Store").onInterface(IFACE);
}

uint32_t SmsProxy::state() {
    return proxy_->getProperty("State").onInterface(IFACE);
}

std::string SmsProxy::number() {
    return proxy_->getProperty("Number").onInterface(IFACE);
}

std::string SmsProxy::text() {
    return proxy_->getProperty("Text").onInterface(IFACE);
}

std::string SmsProxy::smsc() {
    return proxy_->getProperty("SMSC").onInterface(IFACE);
}

std::string SmsProxy::message_reference() {
    return proxy_->getProperty("MessageReference").onInterface(IFACE);
}

std::string SmsProxy::timestamp() {
    return proxy_->getProperty("Timestamp").onInterface(IFACE);
}

std::vector<uint8_t> SmsProxy::data_raw() {
    return proxy_->getProperty("Data").onInterface(IFACE);
}

// ===== Modem3gppProxy =====

std::string Modem3gppProxy::imei() {
    return proxy_->getProperty("Imei").onInterface(IFACE);
}

std::string Modem3gppProxy::operator_name() {
    return proxy_->getProperty("OperatorName").onInterface(IFACE);
}

std::string Modem3gppProxy::operator_code() {
    return proxy_->getProperty("OperatorCode").onInterface(IFACE);
}

uint32_t Modem3gppProxy::registration_state() {
    return proxy_->getProperty("RegistrationState").onInterface(IFACE);
}

uint32_t Modem3gppProxy::packet_service_state() {
    return proxy_->getProperty("PacketServiceState").onInterface(IFACE);
}

std::vector<std::map<std::string, sdbus::Variant>> Modem3gppProxy::scan_networks() {
    return proxy_->callMethod("Scan")
        .onInterface(IFACE)
        .storeResultsTo<std::vector<std::map<std::string, sdbus::Variant>>>();
}

void Modem3gppProxy::register_with_network(const std::string& operator_id) {
    proxy_->callMethod("Register")
        .onInterface(IFACE)
        .withArguments(operator_id);
}

void Modem3gppProxy::set_eps_ue_mode_operation(uint32_t mode) {
    proxy_->callMethod("SetEpsUeModeOperation")
        .onInterface(IFACE)
        .withArguments(mode);
}

std::string Modem3gppProxy::facility_locks() {
    return proxy_->getProperty("FacilityLocks").onInterface(IFACE);
}

uint32_t Modem3gppProxy::subscription_state() {
    return proxy_->getProperty("SubscriptionState").onInterface(IFACE);
}

// ===== ModemCdmaProxy =====

std::string ModemCdmaProxy::meid() {
    return proxy_->getProperty("Meid").onInterface(IFACE);
}

std::string ModemCdmaProxy::esn() {
    return proxy_->getProperty("Esn").onInterface(IFACE);
}

uint32_t ModemCdmaProxy::registration_state() {
    return proxy_->getProperty("RegistrationState").onInterface(IFACE);
}

uint32_t ModemCdmaProxy::activation_state() {
    return proxy_->getProperty("ActivationState").onInterface(IFACE);
}

// ===== SignalProxy =====

void SignalProxy::setup(uint32_t rate) {
    proxy_->callMethod("Setup")
        .onInterface(IFACE)
        .withArguments(rate);
}

void SignalProxy::setup_thresholds(const std::map<std::string, sdbus::Variant>& thresholds) {
    proxy_->callMethod("SetupThresholds")
        .onInterface(IFACE)
        .withArguments(thresholds);
}

std::map<std::string, sdbus::Variant> SignalProxy::lte() {
    return proxy_->getProperty("Lte").onInterface(IFACE);
}

std::map<std::string, sdbus::Variant> SignalProxy::cdma() {
    return proxy_->getProperty("Cdma").onInterface(IFACE);
}

std::map<std::string, sdbus::Variant> SignalProxy::evdo() {
    return proxy_->getProperty("Evdo").onInterface(IFACE);
}

std::map<std::string, sdbus::Variant> SignalProxy::gsm() {
    return proxy_->getProperty("Gsm").onInterface(IFACE);
}

std::map<std::string, sdbus::Variant> SignalProxy::umts() {
    return proxy_->getProperty("Umts").onInterface(IFACE);
}

uint32_t SignalProxy::rate() {
    return proxy_->getProperty("Rate").onInterface(IFACE);
}

std::unique_ptr<sdbus::Signal> SignalProxy::receive_lte_changed() {
    return proxy_->createSignal("PropertiesChanged").onInterface("org.freedesktop.DBus.Properties");
}

// ===== VoiceProxy =====

sdbus::ObjectPath VoiceProxy::create_call(const std::map<std::string, sdbus::Variant>& props) {
    return proxy_->callMethod("CreateCall")
        .onInterface(IFACE)
        .withArguments(props)
        .storeResultsTo<sdbus::ObjectPath>();
}

void VoiceProxy::delete_call(const sdbus::ObjectPath& call) {
    proxy_->callMethod("DeleteCall")
        .onInterface(IFACE)
        .withArguments(call);
}

std::vector<sdbus::ObjectPath> VoiceProxy::list_calls() {
    return proxy_->callMethod("ListCalls")
        .onInterface(IFACE)
        .storeResultsTo<std::vector<sdbus::ObjectPath>>();
}

void VoiceProxy::hangup_all() {
    proxy_->callMethod("HangupAll").onInterface(IFACE);
}

void VoiceProxy::hangup_and_accept() {
    proxy_->callMethod("HangupAndAccept").onInterface(IFACE);
}

void VoiceProxy::transfer() {
    proxy_->callMethod("Transfer").onInterface(IFACE);
}

std::unique_ptr<sdbus::Signal> VoiceProxy::receive_call_added() {
    return proxy_->createSignal("CallAdded").onInterface(IFACE);
}

std::unique_ptr<sdbus::Signal> VoiceProxy::receive_call_deleted() {
    return proxy_->createSignal("CallDeleted").onInterface(IFACE);
}

// ===== CallProxy =====

void CallProxy::accept() {
    proxy_->callMethod("Accept").onInterface(IFACE);
}

void CallProxy::hangup() {
    proxy_->callMethod("Hangup").onInterface(IFACE);
}

void CallProxy::start() {
    proxy_->callMethod("Start").onInterface(IFACE);
}

void CallProxy::send_dtmf(const std::string& dtmf) {
    proxy_->callMethod("SendDtmf")
        .onInterface(IFACE)
        .withArguments(dtmf);
}

int32_t CallProxy::state() {
    return proxy_->getProperty("State").onInterface(IFACE);
}

int32_t CallProxy::direction() {
    return proxy_->getProperty("Direction").onInterface(IFACE);
}

std::string CallProxy::number() {
    return proxy_->getProperty("Number").onInterface(IFACE);
}

bool CallProxy::multiparty() {
    return proxy_->getProperty("Multiparty").onInterface(IFACE);
}

std::string CallProxy::audio_port() {
    return proxy_->getProperty("AudioPort").onInterface(IFACE);
}

std::string CallProxy::audio_format() {
    return proxy_->getProperty("AudioFormat").onInterface(IFACE);
}

std::unique_ptr<sdbus::Signal> CallProxy::receive_state_changed() {
    return proxy_->createSignal("StateChanged").onInterface(IFACE);
}

std::unique_ptr<sdbus::Signal> CallProxy::receive_dtmf_received() {
    return proxy_->createSignal("DtmfReceived").onInterface(IFACE);
}

// ===== BearerProxy =====

void BearerProxy::connect_bearer() {
    proxy_->callMethod("Connect").onInterface(IFACE);
}

void BearerProxy::disconnect_bearer() {
    proxy_->callMethod("Disconnect").onInterface(IFACE);
}

std::string BearerProxy::interface_name() {
    return proxy_->getProperty("Interface").onInterface(IFACE);
}

bool BearerProxy::connected() {
    return proxy_->getProperty("Connected").onInterface(IFACE);
}

bool BearerProxy::suspended() {
    return proxy_->getProperty("Suspended").onInterface(IFACE);
}

std::string BearerProxy::ip_type() {
    return proxy_->getProperty("IpType").onInterface(IFACE);
}

uint32_t BearerProxy::mtu() {
    return proxy_->getProperty("Mtu").onInterface(IFACE);
}

std::unique_ptr<sdbus::Signal> BearerProxy::receive_ip4_config_changed() {
    return proxy_->createSignal("PropertiesChanged").onInterface("org.freedesktop.DBus.Properties");
}

// ===== LocationProxy =====

void LocationProxy::setup(uint32_t sources, bool signal_location) {
    proxy_->callMethod("Setup")
        .onInterface(IFACE)
        .withArguments(sources, signal_location);
}

std::map<std::string, sdbus::Variant> LocationProxy::get_location() {
    return proxy_->callMethod("GetLocation")
        .onInterface(IFACE)
        .storeResultsTo<std::map<std::string, sdbus::Variant>>();
}

std::string LocationProxy::gps_nmea() {
    return proxy_->getProperty("GpsNmea").onInterface(IFACE);
}

uint32_t LocationProxy::capabilities() {
    return proxy_->getProperty("Capabilities").onInterface(IFACE);
}

uint32_t LocationProxy::enabled() {
    return proxy_->getProperty("Enabled").onInterface(IFACE);
}

bool LocationProxy::signals_location() {
    return proxy_->getProperty("SignalsLocation").onInterface(IFACE);
}

} // namespace mm_radio::mm_zbus
