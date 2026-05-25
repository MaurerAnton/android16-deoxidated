/*
 * mm-radio HAL - Radio HAL Manager implementation
 * SPDX-License-Identifier: Apache-2.0
 */

#include "mm_radio/radio_hal_manager.hpp"
#include <android/log.h>
#include <chrono>
#include <cstdlib>

#define LOG_TAG "mm-radio"

namespace mm_radio {

RadioHalManager::RadioHalManager() {}
RadioHalManager::~RadioHalManager() { stop(); }

bool RadioHalManager::initialize() {
    __android_log_print(ANDROID_LOG_INFO, LOG_TAG, "RadioHalManager::initialize");

    // Set D-Bus socket path (Android uses custom path)
    if (getenv("DBUS_SYSTEM_BUS_ADDRESS") == nullptr) {
        setenv("DBUS_SYSTEM_BUS_ADDRESS", DBUS_SOCKET, 1);
        __android_log_print(ANDROID_LOG_INFO, LOG_TAG, 
            "Set DBUS_SYSTEM_BUS_ADDRESS=%s", DBUS_SOCKET);
    }

    try {
        // Connect to system D-Bus
        dbus_connection_ = sdbus::createSystemBusConnection();
        __android_log_print(ANDROID_LOG_INFO, LOG_TAG, "Connected to D-Bus system bus");

        // Create ObjectManager proxy for ModemManager
        object_manager_proxy_ = sdbus::createProxy(
            *dbus_connection_, MM_DESTINATION, MM_PATH);
        __android_log_print(ANDROID_LOG_INFO, LOG_TAG, 
            "Created ObjectManager proxy for %s at %s", MM_DESTINATION, MM_PATH);

        return true;
    } catch (const sdbus::Error& e) {
        __android_log_print(ANDROID_LOG_ERROR, LOG_TAG,
            "Failed to connect to D-Bus: %s", e.what());
        return false;
    }
}

bool RadioHalManager::register_frontend(const std::string& slot_name) {
    std::unique_lock lock(mutex_);

    if (frontends_.count(slot_name)) {
        __android_log_print(ANDROID_LOG_ERROR, LOG_TAG,
            "Slot '%s' already registered", slot_name.c_str());
        return false;
    }

    frontends_.emplace(slot_name, FrontendBinding{});
    __android_log_print(ANDROID_LOG_INFO, LOG_TAG,
        "Registered frontend slot '%s' (total: %zu)", 
        slot_name.c_str(), frontends_.size());

    // In the real implementation, we would register AIDL binder services here:
    // - IRadioData/{slot_name}
    // - IRadioMessaging/{slot_name}
    // - IRadioModem/{slot_name}
    // - IRadioNetwork/{slot_name}
    // - IRadioSim/{slot_name}
    // - IRadioVoice/{slot_name}
    // - IRadioConfig/{slot_name}
    // Using ASBinder_addService or equivalent.

    return true;
}

bool RadioHalManager::start_binding() {
    if (running_) {
        __android_log_print(ANDROID_LOG_WARN, LOG_TAG, "Already running");
        return false;
    }

    running_ = true;
    listener_thread_ = std::thread(&RadioHalManager::object_manager_thread, this);

    __android_log_print(ANDROID_LOG_INFO, LOG_TAG, "Started modem binding thread");
    return true;
}

void RadioHalManager::stop() {
    running_ = false;
    if (listener_thread_.joinable()) {
        listener_thread_.join();
    }
    __android_log_print(ANDROID_LOG_INFO, LOG_TAG, "Stopped");
}

size_t RadioHalManager::slot_count() const {
    std::unique_lock lock(mutex_);
    return frontends_.size();
}

void RadioHalManager::object_manager_thread() {
    __android_log_print(ANDROID_LOG_INFO, LOG_TAG, 
        "ObjectManager thread started");

    while (running_) {
        try {
            // Get initial list of modems via GetManagedObjects
            auto result = object_manager_proxy_->callMethod("GetManagedObjects")
                .onInterface("org.freedesktop.DBus.ObjectManager")
                .storeResultsTo<std::map<sdbus::ObjectPath,
                    std::map<std::string, std::map<std::string, sdbus::Variant>>>>();

            __android_log_print(ANDROID_LOG_INFO, LOG_TAG,
                "Found %zu managed objects from ModemManager", result.size());

            // Process existing modems
            for (const auto& [path, ifaces] : result) {
                std::string path_str = path;
                if (ifaces.count("org.freedesktop.ModemManager1.Modem")) {
                    bool already_known = false;
                    {
                        std::unique_lock lock(mutex_);
                        for (const auto& m : known_modems_) {
                            if (m == path_str) { already_known = true; break; }
                        }
                    }
                    if (!already_known) {
                        on_modem_added(*dbus_connection_, path_str);
                    }
                }
            }

            // Subscribe to InterfacesAdded/InterfacesRemoved signals
            auto added_signal = object_manager_proxy_->createSignal("InterfacesAdded")
                .onInterface("org.freedesktop.DBus.ObjectManager");
            auto removed_signal = object_manager_proxy_->createSignal("InterfacesRemoved")
                .onInterface("org.freedesktop.DBus.ObjectManager");

            // Main event loop
            while (running_) {
                // Process D-Bus events (non-blocking with timeout)
                dbus_connection_->processPendingRequest();

                // Wait for signals with timeout
                bool got_added = added_signal->isValid();
                bool got_removed = removed_signal->isValid();

                if (got_added) {
                    sdbus::ObjectPath obj_path;
                    std::map<std::string, std::map<std::string, sdbus::Variant>> ifaces;
                    added_signal->read(obj_path, ifaces);
                    std::string path_str = obj_path;
                    if (ifaces.count("org.freedesktop.ModemManager1.Modem")) {
                        on_modem_added(*dbus_connection_, path_str);
                    }
                }

                if (got_removed) {
                    sdbus::ObjectPath obj_path;
                    std::vector<std::string> removed_ifaces;
                    removed_signal->read(obj_path, removed_ifaces);
                    on_modem_removed(std::string(obj_path));
                }

                std::this_thread::sleep_for(std::chrono::milliseconds(100));
            }
        } catch (const sdbus::Error& e) {
            __android_log_print(ANDROID_LOG_ERROR, LOG_TAG,
                "D-Bus error in ObjectManager thread: %s", e.what());
            __android_log_print(ANDROID_LOG_INFO, LOG_TAG,
                "Retrying in 10 seconds...");
            std::this_thread::sleep_for(std::chrono::seconds(10));
        }
    }

    __android_log_print(ANDROID_LOG_INFO, LOG_TAG, "ObjectManager thread exited");
}

bool RadioHalManager::on_modem_added(sdbus::IConnection& connection, 
                                      const std::string& path) {
    __android_log_print(ANDROID_LOG_INFO, LOG_TAG, "Modem added: %s", path.c_str());
    
    {
        std::unique_lock lock(mutex_);
        known_modems_.push_back(path);
    }

    return bind_modem_to_slot(connection, path);
}

bool RadioHalManager::on_modem_removed(const std::string& path) {
    __android_log_print(ANDROID_LOG_INFO, LOG_TAG, "Modem removed: %s", path.c_str());
    
    {
        std::unique_lock lock(mutex_);
        known_modems_.erase(
            std::remove(known_modems_.begin(), known_modems_.end(), path),
            known_modems_.end());
    }

    return unbind_modem_from_slot(path);
}

bool RadioHalManager::bind_modem_to_slot(sdbus::IConnection& connection, 
                                          const std::string& modem_path) {
    std::unique_lock lock(mutex_);

    // Find a free slot
    std::string free_slot;
    FrontendBinding* feb = nullptr;
    for (auto& [slot_name, binding] : frontends_) {
        if (binding.is_free()) {
            free_slot = slot_name;
            feb = &binding;
            break;
        }
    }

    if (!feb) {
        __android_log_print(ANDROID_LOG_ERROR, LOG_TAG,
            "No free slot for modem '%s'", modem_path.c_str());
        return false;
    }

    try {
        // Create ModemProxy
        auto modem_proxy = ModemProxy::builder(&connection)
            .path(modem_path)->build();

        if (!modem_proxy) {
            __android_log_print(ANDROID_LOG_ERROR, LOG_TAG,
                "Failed to create proxy for modem '%s'", modem_path.c_str());
            return false;
        }

        // Get the SIM path
        sdbus::ObjectPath sim_path;
        try {
            sim_path = modem_proxy->sim();
        } catch (...) {
            __android_log_print(ANDROID_LOG_WARN, LOG_TAG,
                "Modem '%s' has no SIM", modem_path.c_str());
        }

        // Create sub-proxies
        std::unique_ptr<SimProxy> sim_proxy;
        if (!sim_path.empty()) {
            sim_proxy = SimProxy::builder(&connection)
                .path(sim_path)->build();
        }

        auto modem_3gpp_proxy = Modem3gppProxy::builder(&connection)
            .path(modem_path)->build();
        auto signal_proxy = SignalProxy::builder(&connection)
            .path(modem_path)->build();
        auto messaging_proxy = MessagingProxy::builder(&connection)
            .path(modem_path)->build();
        auto voice_proxy = VoiceProxy::builder(&connection)
            .path(modem_path)->build();

        // Bind all radio modules
        feb->radio_data->bind(modem_proxy.get());
        feb->radio_messaging->bind(modem_proxy.get(), messaging_proxy.get());
        feb->radio_modem->bind(modem_proxy.get(), sim_proxy.get());
        feb->radio_network->bind(modem_proxy.get(), modem_3gpp_proxy.get(), signal_proxy.get());
        feb->radio_sim->bind(modem_proxy.get(), sim_proxy.get());
        feb->radio_voice->bind(modem_proxy.get(), voice_proxy.get());
        feb->radio_config->bind();

        feb->modem_path = modem_path;

        __android_log_print(ANDROID_LOG_INFO, LOG_TAG,
            "Modem '%s' bound to slot '%s'", modem_path.c_str(), free_slot.c_str());

        return true;
    } catch (const std::exception& e) {
        __android_log_print(ANDROID_LOG_ERROR, LOG_TAG,
            "Failed to bind modem '%s': %s", modem_path.c_str(), e.what());
        return false;
    }
}

bool RadioHalManager::unbind_modem_from_slot(const std::string& modem_path) {
    std::unique_lock lock(mutex_);

    for (auto& [slot_name, binding] : frontends_) {
        if (binding.modem_path == modem_path) {
            binding.radio_data->unbind();
            binding.radio_messaging->unbind();
            binding.radio_modem->unbind();
            binding.radio_network->unbind();
            binding.radio_sim->unbind();
            binding.radio_voice->unbind();
            binding.radio_config->unbind();

            binding.modem_path.reset();

            __android_log_print(ANDROID_LOG_INFO, LOG_TAG,
                "Modem '%s' unbound from slot '%s'", 
                modem_path.c_str(), slot_name.c_str());
            return true;
        }
    }

    __android_log_print(ANDROID_LOG_WARN, LOG_TAG,
        "Modem '%s' was not bound to any slot", modem_path.c_str());
    return false;
}

} // namespace mm_radio
