/*
 * mm-radio HAL - Radio HAL Manager
 * SPDX-License-Identifier: Apache-2.0
 *
 * Manages modem discovery via ModemManager D-Bus ObjectManager,
 * binds modems to available SIM slots, and creates AIDL binder services.
 */

#pragma once

#include <memory>
#include <mutex>
#include <map>
#include <vector>
#include <string>
#include <thread>
#include <atomic>
#include <sdbus-c++/sdbus-c++.h>

#include "mm_radio/radio/modules.hpp"
#include "mm_radio/mm_zbus/proxies.hpp"
#include "mm_radio/utils/error.hpp"

namespace mm_radio {

using namespace mm_radio::radio;
using namespace mm_radio::mm_zbus;
using namespace mm_radio::utils;

/**
 * FrontendBinding: one per SIM slot.
 * Holds all radio module shared states and the modem path if bound.
 */
struct FrontendBinding {
    std::unique_ptr<RadioData>      radio_data;
    std::unique_ptr<RadioMessaging> radio_messaging;
    std::unique_ptr<RadioModem>     radio_modem;
    std::unique_ptr<RadioNetwork>   radio_network;
    std::unique_ptr<RadioSim>       radio_sim;
    std::unique_ptr<RadioVoice>     radio_voice;
    std::unique_ptr<RadioConfig>    radio_config;

    std::optional<std::string>      modem_path;

    FrontendBinding()
        : radio_data(std::make_unique<RadioData>())
        , radio_messaging(std::make_unique<RadioMessaging>())
        , radio_modem(std::make_unique<RadioModem>())
        , radio_network(std::make_unique<RadioNetwork>())
        , radio_sim(std::make_unique<RadioSim>())
        , radio_voice(std::make_unique<RadioVoice>())
        , radio_config(std::make_unique<RadioConfig>())
    {}

    bool is_free() const { return !modem_path.has_value(); }
};

/**
 * RadioHalManager: central manager.
 *
 * - Maintains a map of slot_id → FrontendBinding
 * - Listens to ModemManager ObjectManager for modem add/remove events
 * - Binds/unbinds modems to free slots
 * - Registers AIDL binder services for each slot
 */
class RadioHalManager {
public:
    RadioHalManager();
    ~RadioHalManager();

    /**
     * Initialize: connect to D-Bus and start modem discovery
     */
    bool initialize();

    /**
     * Register a frontend slot (SIM slot).
     * Returns true on success.
     */
    bool register_frontend(const std::string& slot_name);

    /**
     * Start binding modems — this spawns the D-Bus listener thread
     */
    bool start_binding();

    /**
     * Stop the D-Bus listener
     */
    void stop();

    /**
     * Get the number of registered slots
     */
    size_t slot_count() const;

private:
    /**
     * D-Bus ObjectManager listener thread function
     */
    void object_manager_thread();

    /**
     * Callback: modem added
     */
    bool on_modem_added(sdbus::IConnection& connection, const std::string& path);

    /**
     * Callback: modem removed
     */
    bool on_modem_removed(const std::string& path);

    /**
     * Find a free slot and bind a modem to it
     */
    bool bind_modem_to_slot(sdbus::IConnection& connection, const std::string& modem_path);

    /**
     * Unbind a modem from its slot
     */
    bool unbind_modem_from_slot(const std::string& modem_path);

    // State
    mutable std::mutex mutex_;
    std::map<std::string, FrontendBinding> frontends_;
    std::vector<std::string> known_modems_;  // tracked modem paths

    std::unique_ptr<sdbus::IConnection> dbus_connection_;
    std::unique_ptr<sdbus::IProxy> object_manager_proxy_;
    std::thread listener_thread_;
    std::atomic<bool> running_{false};

    static constexpr const char* MM_DESTINATION = "org.freedesktop.ModemManager1";
    static constexpr const char* MM_PATH = "/org/freedesktop/ModemManager1";
    static constexpr const char* DBUS_SOCKET = "unix:path=/mnt/var/run/dbus/system_bus_socket";
};

} // namespace mm_radio
