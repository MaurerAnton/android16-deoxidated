/*
 * mm-radio HAL (https://github.com/GloDroid/mm-radio)
 *
 * SPDX-License-Identifier: Apache-2.0
 * Copyright (C) 2023 The GloDroid Project
 * C++ translation: ModemManager D-Bus proxy stubs
 *
 * These are C++ equivalents of the zbus-generated proxy traits.
 * Uses sdbus-c++ for D-Bus communication.
 */

#pragma once

#include <sdbus-c++/sdbus-c++.h>
#include <string>
#include <vector>
#include <map>
#include <memory>
#include <cstdint>

namespace mm_radio::mm_zbus {

// ===== Base proxy wrapper =====
// Wraps sdbus-c++ IProxy with a builder pattern and path support

class MmProxyBase {
public:
    explicit MmProxyBase(std::unique_ptr<sdbus::IProxy> proxy)
        : proxy_(std::move(proxy)) {}

    sdbus::IProxy& operator*() { return *proxy_; }
    sdbus::IProxy* operator->() { return proxy_.get(); }

    const std::string& path() const { return proxy_->getObjectPath(); }
    const std::string& destination() const { return proxy_->getDestination(); }

protected:
    std::unique_ptr<sdbus::IProxy> proxy_;

    static std::unique_ptr<sdbus::IProxy> createProxy(
        sdbus::IConnection& connection,
        const std::string& destination,
        const std::string& object_path,
        const std::string& interface_name)
    {
        return sdbus::createProxy(connection, destination, object_path);
    }
};

// ===== ModemManager1.Modem proxy =====

class ModemProxy : public MmProxyBase {
public:
    ModemProxy(std::unique_ptr<sdbus::IProxy> proxy)
        : MmProxyBase(std::move(proxy)) {}

    // Builder
    class Builder {
    public:
        explicit Builder(sdbus::IConnection* conn) : conn_(conn) {}
        Builder& path(const std::string& p) { path_ = p; return *this; }
        std::unique_ptr<ModemProxy> build();
    private:
        sdbus::IConnection* conn_;
        std::string path_;
    };
    static Builder builder(sdbus::IConnection* conn) { return Builder(conn); }

    // sdbus::IConnection* connection() const;

    // Methods
    std::string command(const std::string& cmd, uint32_t timeout);
    sdbus::ObjectPath create_bearer(const std::map<std::string, sdbus::Variant>& props);
    void delete_bearer(const sdbus::ObjectPath& bearer);
    void enable(bool on);
    void factory_reset(const std::string& code);
    std::vector<sdbus::ObjectPath> list_bearers();
    void reset();
    void set_current_bands(const std::vector<uint32_t>& bands);
    void set_current_capabilities(uint32_t caps);
    void set_current_modes(const std::pair<uint32_t, uint32_t>& modes);
    void set_power_state(uint32_t state);
    void set_primary_sim_slot(uint32_t slot);

    // Signal: StateChanged
    using StateChangedSignal = std::function<void(int32_t old_state, int32_t new_state, uint32_t reason)>;

    // Properties
    uint32_t access_technologies();
    std::vector<sdbus::ObjectPath> bearers();
    std::string carrier_configuration();
    std::string carrier_configuration_revision();
    std::vector<uint32_t> current_bands();
    uint32_t current_capabilities();
    std::pair<uint32_t, uint32_t> current_modes();
    std::string device();
    std::string device_identifier();
    std::vector<std::string> drivers();
    std::string equipment_identifier();
    std::string hardware_revision();
    std::string manufacturer();
    uint32_t max_active_bearers();
    uint32_t max_active_multiplexed_bearers();
    uint32_t max_bearers();
    std::string model();
    std::vector<std::string> own_numbers();
    std::string plugin();
    std::string primary_port();
    uint32_t primary_sim_slot();
    std::string revision();
    std::pair<uint32_t, bool> signal_quality();
    sdbus::ObjectPath sim();
    std::vector<sdbus::ObjectPath> sim_slots();
    int32_t state();
    uint32_t state_failed_reason();
    std::vector<uint32_t> supported_bands();
    std::vector<uint32_t> supported_capabilities();
    uint32_t supported_ip_families();
    std::vector<std::pair<uint32_t, uint32_t>> supported_modes();
    uint32_t unlock_required();
    std::map<uint32_t, uint32_t> unlock_retries();
    uint32_t power_state();
    std::vector<std::pair<std::string, uint32_t>> ports();
    std::string primary_sim_slot_path();

    // Signal subscriptions via properties changed
    std::unique_ptr<sdbus::Signal> receive_state_changed();

private:
    static constexpr const char* DESTINATION = "org.freedesktop.ModemManager1";
    static constexpr const char* IFACE = "org.freedesktop.ModemManager1.Modem";
};

std::unique_ptr<ModemProxy> ModemProxy::Builder::build() {
    auto proxy = createProxy(*conn_, DESTINATION, path_, IFACE);
    return std::make_unique<ModemProxy>(std::move(proxy));
}

// ===== Sim proxy =====
class SimProxy : public MmProxyBase {
public:
    SimProxy(std::unique_ptr<sdbus::IProxy> proxy)
        : MmProxyBase(std::move(proxy)) {}

    class Builder {
    public:
        explicit Builder(sdbus::IConnection* conn) : conn_(conn) {}
        Builder& path(const std::string& p) { path_ = p; return *this; }
        std::unique_ptr<SimProxy> build();
    private:
        sdbus::IConnection* conn_;
        std::string path_;
    };
    static Builder builder(sdbus::IConnection* conn) { return Builder(conn); }

    std::string sim_identifier();
    std::string operator_identifier();
    std::string operator_name();
    std::string emergency_numbers();
    bool emergency_numbers_initialized();

    static constexpr const char* DESTINATION = "org.freedesktop.ModemManager1";
    static constexpr const char* IFACE = "org.freedesktop.ModemManager1.Sim";
};

std::unique_ptr<SimProxy> SimProxy::Builder::build() {
    auto proxy = createProxy(*conn_, DESTINATION, path_, IFACE);
    return std::make_unique<SimProxy>(std::move(proxy));
}

// ===== Messaging proxy =====
class MessagingProxy : public MmProxyBase {
public:
    MessagingProxy(std::unique_ptr<sdbus::IProxy> proxy)
        : MmProxyBase(std::move(proxy)) {}

    class Builder {
    public:
        explicit Builder(sdbus::IConnection* conn) : conn_(conn) {}
        Builder& path(const std::string& p) { path_ = p; return *this; }
        std::unique_ptr<MessagingProxy> build();
    private:
        sdbus::IConnection* conn_;
        std::string path_;
    };
    static Builder builder(sdbus::IConnection* conn) { return Builder(conn); }

    sdbus::ObjectPath create_sms(const std::map<std::string, sdbus::Variant>& props);
    void delete_sms(const sdbus::ObjectPath& sms);
    std::vector<sdbus::ObjectPath> list_sms();
    std::vector<sdbus::ObjectPath> list_sms_initialized();

    static constexpr const char* DESTINATION = "org.freedesktop.ModemManager1";
    static constexpr const char* IFACE = "org.freedesktop.ModemManager1.Messaging";
};

std::unique_ptr<MessagingProxy> MessagingProxy::Builder::build() {
    auto proxy = createProxy(*conn_, DESTINATION, path_, IFACE);
    return std::make_unique<MessagingProxy>(std::move(proxy));
}

// ===== Sms proxy =====
class SmsProxy : public MmProxyBase {
public:
    SmsProxy(std::unique_ptr<sdbus::IProxy> proxy)
        : MmProxyBase(std::move(proxy)) {}

    class Builder {
    public:
        explicit Builder(sdbus::IConnection* conn) : conn_(conn) {}
        Builder& path(const std::string& p) { path_ = p; return *this; }
        std::unique_ptr<SmsProxy> build();
    private:
        sdbus::IConnection* conn_;
        std::string path_;
    };
    static Builder builder(sdbus::IConnection* conn) { return Builder(conn); }

    void send_sms();
    void store_sms();
    uint32_t state();
    std::string number();
    std::string text();
    std::string smsc();
    std::string message_reference();
    std::string timestamp();
    std::vector<uint8_t> data_raw();

    static constexpr const char* DESTINATION = "org.freedesktop.ModemManager1";
    static constexpr const char* IFACE = "org.freedesktop.ModemManager1.Sms";
};

std::unique_ptr<SmsProxy> SmsProxy::Builder::build() {
    auto proxy = createProxy(*conn_, DESTINATION, path_, IFACE);
    return std::make_unique<SmsProxy>(std::move(proxy));
}

// ===== Modem3gpp proxy =====
class Modem3gppProxy : public MmProxyBase {
public:
    Modem3gppProxy(std::unique_ptr<sdbus::IProxy> proxy)
        : MmProxyBase(std::move(proxy)) {}

    class Builder {
    public:
        explicit Builder(sdbus::IConnection* conn) : conn_(conn) {}
        Builder& path(const std::string& p) { path_ = p; return *this; }
        std::unique_ptr<Modem3gppProxy> build();
    private:
        sdbus::IConnection* conn_;
        std::string path_;
    };
    static Builder builder(sdbus::IConnection* conn) { return Builder(conn); }

    std::string imei();
    std::string operator_name();
    std::string operator_code();
    uint32_t registration_state();
    uint32_t packet_service_state();
    std::vector<std::map<std::string, sdbus::Variant>> scan_networks();
    void register_with_network(const std::string& operator_id);
    void set_eps_ue_mode_operation(uint32_t mode);
    std::string facility_locks();
    uint32_t subscription_state();

    static constexpr const char* DESTINATION = "org.freedesktop.ModemManager1";
    static constexpr const char* IFACE = "org.freedesktop.ModemManager1.Modem3gpp";
};

std::unique_ptr<Modem3gppProxy> Modem3gppProxy::Builder::build() {
    auto proxy = createProxy(*conn_, DESTINATION, path_, IFACE);
    return std::make_unique<Modem3gppProxy>(std::move(proxy));
}

// ===== ModemCdma proxy =====
class ModemCdmaProxy : public MmProxyBase {
public:
    ModemCdmaProxy(std::unique_ptr<sdbus::IProxy> proxy)
        : MmProxyBase(std::move(proxy)) {}

    class Builder {
    public:
        explicit Builder(sdbus::IConnection* conn) : conn_(conn) {}
        Builder& path(const std::string& p) { path_ = p; return *this; }
        std::unique_ptr<ModemCdmaProxy> build();
    private:
        sdbus::IConnection* conn_;
        std::string path_;
    };
    static Builder builder(sdbus::IConnection* conn) { return Builder(conn); }

    std::string meid();
    std::string esn();
    uint32_t registration_state();
    uint32_t activation_state();

    static constexpr const char* DESTINATION = "org.freedesktop.ModemManager1";
    static constexpr const char* IFACE = "org.freedesktop.ModemManager1.Modem3gpp2";
};

std::unique_ptr<ModemCdmaProxy> ModemCdmaProxy::Builder::build() {
    auto proxy = createProxy(*conn_, DESTINATION, path_, IFACE);
    return std::make_unique<ModemCdmaProxy>(std::move(proxy));
}

// ===== Signal proxy =====
class SignalProxy : public MmProxyBase {
public:
    SignalProxy(std::unique_ptr<sdbus::IProxy> proxy)
        : MmProxyBase(std::move(proxy)) {}

    class Builder {
    public:
        explicit Builder(sdbus::IConnection* conn) : conn_(conn) {}
        Builder& path(const std::string& p) { path_ = p; return *this; }
        std::unique_ptr<SignalProxy> build();
    private:
        sdbus::IConnection* conn_;
        std::string path_;
    };
    static Builder builder(sdbus::IConnection* conn) { return Builder(conn); }

    void setup(uint32_t rate);
    void setup_thresholds(const std::map<std::string, sdbus::Variant>& thresholds);
    std::map<std::string, sdbus::Variant> lte();
    std::map<std::string, sdbus::Variant> cdma();
    std::map<std::string, sdbus::Variant> evdo();
    std::map<std::string, sdbus::Variant> gsm();
    std::map<std::string, sdbus::Variant> umts();
    uint32_t rate();

    // Signal subscription
    std::unique_ptr<sdbus::Signal> receive_lte_changed();

    static constexpr const char* DESTINATION = "org.freedesktop.ModemManager1";
    static constexpr const char* IFACE = "org.freedesktop.ModemManager1.Signal";
};

std::unique_ptr<SignalProxy> SignalProxy::Builder::build() {
    auto proxy = createProxy(*conn_, DESTINATION, path_, IFACE);
    return std::make_unique<SignalProxy>(std::move(proxy));
}

// ===== Voice proxy =====
class VoiceProxy : public MmProxyBase {
public:
    VoiceProxy(std::unique_ptr<sdbus::IProxy> proxy)
        : MmProxyBase(std::move(proxy)) {}

    class Builder {
    public:
        explicit Builder(sdbus::IConnection* conn) : conn_(conn) {}
        Builder& path(const std::string& p) { path_ = p; return *this; }
        std::unique_ptr<VoiceProxy> build();
    private:
        sdbus::IConnection* conn_;
        std::string path_;
    };
    static Builder builder(sdbus::IConnection* conn) { return Builder(conn); }

    sdbus::ObjectPath create_call(const std::map<std::string, sdbus::Variant>& props);
    void delete_call(const sdbus::ObjectPath& call);
    std::vector<sdbus::ObjectPath> list_calls();
    void hangup_all();
    void hangup_and_accept();
    void transfer();
    std::string emergency_only();
    bool emergency_only_initialized();

    // Signals
    std::unique_ptr<sdbus::Signal> receive_call_added();
    std::unique_ptr<sdbus::Signal> receive_call_deleted();

    static constexpr const char* DESTINATION = "org.freedesktop.ModemManager1";
    static constexpr const char* IFACE = "org.freedesktop.ModemManager1.Voice";
};

std::unique_ptr<VoiceProxy> VoiceProxy::Builder::build() {
    auto proxy = createProxy(*conn_, DESTINATION, path_, IFACE);
    return std::make_unique<VoiceProxy>(std::move(proxy));
}

// ===== Call proxy =====
class CallProxy : public MmProxyBase {
public:
    CallProxy(std::unique_ptr<sdbus::IProxy> proxy)
        : MmProxyBase(std::move(proxy)) {}

    class Builder {
    public:
        explicit Builder(sdbus::IConnection* conn) : conn_(conn) {}
        Builder& path(const std::string& p) { path_ = p; return *this; }
        std::unique_ptr<CallProxy> build();
    private:
        sdbus::IConnection* conn_;
        std::string path_;
    };
    static Builder builder(sdbus::IConnection* conn) { return Builder(conn); }

    void accept();
    void hangup();
    void start();
    void send_dtmf(const std::string& dtmf);
    int32_t state();
    int32_t direction();
    std::string number();
    bool multiparty();
    std::string audio_port();
    std::string audio_format();

    // Signals
    std::unique_ptr<sdbus::Signal> receive_state_changed();
    std::unique_ptr<sdbus::Signal> receive_dtmf_received();

    static constexpr const char* DESTINATION = "org.freedesktop.ModemManager1";
    static constexpr const char* IFACE = "org.freedesktop.ModemManager1.Call";
};

std::unique_ptr<CallProxy> CallProxy::Builder::build() {
    auto proxy = createProxy(*conn_, DESTINATION, path_, IFACE);
    return std::make_unique<CallProxy>(std::move(proxy));
}

// ===== Bearer proxy =====
class BearerProxy : public MmProxyBase {
public:
    BearerProxy(std::unique_ptr<sdbus::IProxy> proxy)
        : MmProxyBase(std::move(proxy)) {}

    class Builder {
    public:
        explicit Builder(sdbus::IConnection* conn) : conn_(conn) {}
        Builder& path(const std::string& p) { path_ = p; return *this; }
        std::unique_ptr<BearerProxy> build();
    private:
        sdbus::IConnection* conn_;
        std::string path_;
    };
    static Builder builder(sdbus::IConnection* conn) { return Builder(conn); }

    void connect_bearer();
    void disconnect_bearer();
    std::string interface_name();
    bool connected();
    bool suspended();
    std::string ip_type();
    bool ip_timeout();
    std::string ip4_config();
    std::string ip6_config();
    uint32_t mtu();

    // Signals
    std::unique_ptr<sdbus::Signal> receive_ip4_config_changed();
    std::unique_ptr<sdbus::Signal> receive_ip6_config_changed();

    static constexpr const char* DESTINATION = "org.freedesktop.ModemManager1";
    static constexpr const char* IFACE = "org.freedesktop.ModemManager1.Bearer";
};

std::unique_ptr<BearerProxy> BearerProxy::Builder::build() {
    auto proxy = createProxy(*conn_, DESTINATION, path_, IFACE);
    return std::make_unique<BearerProxy>(std::move(proxy));
}

// ===== Location proxy =====
class LocationProxy : public MmProxyBase {
public:
    LocationProxy(std::unique_ptr<sdbus::IProxy> proxy)
        : MmProxyBase(std::move(proxy)) {}

    class Builder {
    public:
        explicit Builder(sdbus::IConnection* conn) : conn_(conn) {}
        Builder& path(const std::string& p) { path_ = p; return *this; }
        std::unique_ptr<LocationProxy> build();
    private:
        sdbus::IConnection* conn_;
        std::string path_;
    };
    static Builder builder(sdbus::IConnection* conn) { return Builder(conn); }

    void setup(uint32_t sources, bool signal_location);
    std::map<std::string, sdbus::Variant> get_location();
    std::string gps_nmea();
    bool gps_nmea_initialized();
    uint32_t capabilities();
    uint32_t enabled();
    bool signals_location();

    static constexpr const char* DESTINATION = "org.freedesktop.ModemManager1";
    static constexpr const char* IFACE = "org.freedesktop.ModemManager1.Location";
};

std::unique_ptr<LocationProxy> LocationProxy::Builder::build() {
    auto proxy = createProxy(*conn_, DESTINATION, path_, IFACE);
    return std::make_unique<LocationProxy>(std::move(proxy));
}

// ===== Contacts / Firmware / Oma / Profile / Sar / Simple / Time / Ussd proxies =====

class FirmwareProxy : public MmProxyBase {
public:
    FirmwareProxy(std::unique_ptr<sdbus::IProxy> proxy)
        : MmProxyBase(std::move(proxy)) {}

    class Builder {
    public:
        explicit Builder(sdbus::IConnection* conn) : conn_(conn) {}
        Builder& path(const std::string& p) { path_ = p; return *this; }
        std::unique_ptr<FirmwareProxy> build();
    private:
        sdbus::IConnection* conn_;
        std::string path_;
    };
    static Builder builder(sdbus::IConnection* conn) { return Builder(conn); }

    void select(const std::string& id);
    void install(const std::string& id);
    std::vector<std::map<std::string, sdbus::Variant>> list();

    static constexpr const char* DESTINATION = "org.freedesktop.ModemManager1";
    static constexpr const char* IFACE = "org.freedesktop.ModemManager1.Firmware";
};

std::unique_ptr<FirmwareProxy> FirmwareProxy::Builder::build() {
    auto proxy = createProxy(*conn_, DESTINATION, path_, IFACE);
    return std::make_unique<FirmwareProxy>(std::move(proxy));
}

class OmaProxy : public MmProxyBase {
public:
    OmaProxy(std::unique_ptr<sdbus::IProxy> proxy)
        : MmProxyBase(std::move(proxy)) {}

    class Builder {
    public:
        explicit Builder(sdbus::IConnection* conn) : conn_(conn) {}
        Builder& path(const std::string& p) { path_ = p; return *this; }
        std::unique_ptr<OmaProxy> build();
    private:
        sdbus::IConnection* conn_;
        std::string path_;
    };
    static Builder builder(sdbus::IConnection* conn) { return Builder(conn); }

    void setup(uint32_t features);
    void start_client_initiated_session(uint32_t session_type);
    void accept_network_initiated_session(uint32_t session_id, bool accept);
    void cancel_session();
    uint32_t state();
    uint32_t session_type();
    uint32_t features();

    static constexpr const char* DESTINATION = "org.freedesktop.ModemManager1";
    static constexpr const char* IFACE = "org.freedesktop.ModemManager1.Oma";
};

std::unique_ptr<OmaProxy> OmaProxy::Builder::build() {
    auto proxy = createProxy(*conn_, DESTINATION, path_, IFACE);
    return std::make_unique<OmaProxy>(std::move(proxy));
}

class SarProxy : public MmProxyBase {
public:
    SarProxy(std::unique_ptr<sdbus::IProxy> proxy)
        : MmProxyBase(std::move(proxy)) {}

    class Builder {
    public:
        explicit Builder(sdbus::IConnection* conn) : conn_(conn) {}
        Builder& path(const std::string& p) { path_ = p; return *this; }
        std::unique_ptr<SarProxy> build();
    private:
        sdbus::IConnection* conn_;
        std::string path_;
    };
    static Builder builder(sdbus::IConnection* conn) { return Builder(conn); }

    void enable(bool enable);
    void set_sar_power_level(uint32_t level);
    bool state();
    uint32_t level();

    static constexpr const char* DESTINATION = "org.freedesktop.ModemManager1";
    static constexpr const char* IFACE = "org.freedesktop.ModemManager1.Sar";
};

std::unique_ptr<SarProxy> SarProxy::Builder::build() {
    auto proxy = createProxy(*conn_, DESTINATION, path_, IFACE);
    return std::make_unique<SarProxy>(std::move(proxy));
}

class SimpleProxy : public MmProxyBase {
public:
    SimpleProxy(std::unique_ptr<sdbus::IProxy> proxy)
        : MmProxyBase(std::move(proxy)) {}

    class Builder {
    public:
        explicit Builder(sdbus::IConnection* conn) : conn_(conn) {}
        Builder& path(const std::string& p) { path_ = p; return *this; }
        std::unique_ptr<SimpleProxy> build();
    private:
        sdbus::IConnection* conn_;
        std::string path_;
    };
    static Builder builder(sdbus::IConnection* conn) { return Builder(conn); }

    void connect(const std::map<std::string, sdbus::Variant>& props);
    void disconnect(const std::string& bearer_path);
    std::map<std::string, sdbus::Variant> get_status();

    static constexpr const char* DESTINATION = "org.freedesktop.ModemManager1";
    static constexpr const char* IFACE = "org.freedesktop.ModemManager1.Simple";
};

std::unique_ptr<SimpleProxy> SimpleProxy::Builder::build() {
    auto proxy = createProxy(*conn_, DESTINATION, path_, IFACE);
    return std::make_unique<SimpleProxy>(std::move(proxy));
}

class TimeProxy : public MmProxyBase {
public:
    TimeProxy(std::unique_ptr<sdbus::IProxy> proxy)
        : MmProxyBase(std::move(proxy)) {}

    class Builder {
    public:
        explicit Builder(sdbus::IConnection* conn) : conn_(conn) {}
        Builder& path(const std::string& p) { path_ = p; return *this; }
        std::unique_ptr<TimeProxy> build();
    private:
        sdbus::IConnection* conn_;
        std::string path_;
    };
    static Builder builder(sdbus::IConnection* conn) { return Builder(conn); }

    std::string get_network_time();
    std::string network_timezone();

    static constexpr const char* DESTINATION = "org.freedesktop.ModemManager1";
    static constexpr const char* IFACE = "org.freedesktop.ModemManager1.Time";
};

std::unique_ptr<TimeProxy> TimeProxy::Builder::build() {
    auto proxy = createProxy(*conn_, DESTINATION, path_, IFACE);
    return std::make_unique<TimeProxy>(std::move(proxy));
}

class UssdProxy : public MmProxyBase {
public:
    UssdProxy(std::unique_ptr<sdbus::IProxy> proxy)
        : MmProxyBase(std::move(proxy)) {}

    class Builder {
    public:
        explicit Builder(sdbus::IConnection* conn) : conn_(conn) {}
        Builder& path(const std::string& p) { path_ = p; return *this; }
        std::unique_ptr<UssdProxy> build();
    private:
        sdbus::IConnection* conn_;
        std::string path_;
    };
    static Builder builder(sdbus::IConnection* conn) { return Builder(conn); }

    std::string initiate(const std::string& command);
    std::string respond(const std::string& response);
    std::string cancel();
    uint32_t state();
    std::string network_request();
    bool network_notification();

    static constexpr const char* DESTINATION = "org.freedesktop.ModemManager1";
    static constexpr const char* IFACE = "org.freedesktop.ModemManager1.Ussd";
};

std::unique_ptr<UssdProxy> UssdProxy::Builder::build() {
    auto proxy = createProxy(*conn_, DESTINATION, path_, IFACE);
    return std::make_unique<UssdProxy>(std::move(proxy));
}

// Add remaining stubs in implementation
class ContactsProxy : public MmProxyBase {
public:
    ContactsProxy(std::unique_ptr<sdbus::IProxy> proxy)
        : MmProxyBase(std::move(proxy)) {}
    class Builder {
    public:
        explicit Builder(sdbus::IConnection* conn) : conn_(conn) {}
        Builder& path(const std::string& p) { path_ = p; return *this; }
        std::unique_ptr<ContactsProxy> build();
    private:
        sdbus::IConnection* conn_;
        std::string path_;
    };
    static Builder builder(sdbus::IConnection* conn) { return Builder(conn); }
    static constexpr const char* DESTINATION = "org.freedesktop.ModemManager1";
    static constexpr const char* IFACE = "org.freedesktop.ModemManager1.Contacts";
};

std::unique_ptr<ContactsProxy> ContactsProxy::Builder::build() {
    auto proxy = createProxy(*conn_, DESTINATION, path_, IFACE);
    return std::make_unique<ContactsProxy>(std::move(proxy));
}

class ProfileManagerProxy : public MmProxyBase {
public:
    ProfileManagerProxy(std::unique_ptr<sdbus::IProxy> proxy)
        : MmProxyBase(std::move(proxy)) {}
    class Builder {
    public:
        explicit Builder(sdbus::IConnection* conn) : conn_(conn) {}
        Builder& path(const std::string& p) { path_ = p; return *this; }
        std::unique_ptr<ProfileManagerProxy> build();
    private:
        sdbus::IConnection* conn_;
        std::string path_;
    };
    static Builder builder(sdbus::IConnection* conn) { return Builder(conn); }
    static constexpr const char* DESTINATION = "org.freedesktop.ModemManager1";
    static constexpr const char* IFACE = "org.freedesktop.ModemManager1.ProfileManager";
};

std::unique_ptr<ProfileManagerProxy> ProfileManagerProxy::Builder::build() {
    auto proxy = createProxy(*conn_, DESTINATION, path_, IFACE);
    return std::make_unique<ProfileManagerProxy>(std::move(proxy));
}

} // namespace mm_radio::mm_zbus
