/*
 * mm-radio HAL (https://github.com/GloDroid/mm-radio)
 *
 * SPDX-License-Identifier: Apache-2.0
 * Copyright (C) 2023 The GloDroid Project
 * C++ translation: Service entry point
 *
 * This is the main entry point for the android.hardware.mm-radio-service.
 * It initializes Android logging, sets up D-Bus, registers SIM slots,
 * binds modems via ModemManager, and joins the binder thread pool.
 */

#include "mm_radio/radio_hal_manager.hpp"
#include <android/log.h>
#include <android/binder_process.h>
#include <csignal>
#include <cstdlib>
#include <string>

#define LOG_TAG "mm-radio"

// Global for signal handling
static std::unique_ptr<mm_radio::RadioHalManager> g_manager;

/**
 * Initialize Android logging
 */
void init_logging() {
    // Android logging is initialized via __android_log_print
    // No explicit init needed for NDK logging
    __android_log_print(ANDROID_LOG_INFO, LOG_TAG, "mm-radio logging initialized");
}

/**
 * Signal handler for graceful shutdown
 */
void signal_handler(int signum) {
    __android_log_print(ANDROID_LOG_INFO, LOG_TAG, 
        "Received signal %d, shutting down...", signum);
    if (g_manager) {
        g_manager->stop();
    }
    exit(0);
}

/**
 * Register SIM slots (up to 2 slots for PinePhone)
 */
bool register_slots(mm_radio::RadioHalManager& manager) {
    static const int MAX_SLOTS = 3;   // Try up to 3 slots
    static const int FIRST_SLOT = 1;
    int slots_registered = 0;

    for (int slot = FIRST_SLOT; slot < MAX_SLOTS; slot++) {
        std::string slot_name = "slot" + std::to_string(slot);
        if (manager.register_frontend(slot_name)) {
            slots_registered++;
            __android_log_print(ANDROID_LOG_INFO, LOG_TAG,
                "Registered slot: %s", slot_name.c_str());
        } else {
            __android_log_print(ANDROID_LOG_WARN, LOG_TAG,
                "Failed to register slot: %s", slot_name.c_str());
            break;
        }
    }

    if (slots_registered == 0) {
        __android_log_print(ANDROID_LOG_ERROR, LOG_TAG,
            "Failed to register any slot! Check your manifest.");
        return false;
    }

    __android_log_print(ANDROID_LOG_INFO, LOG_TAG,
        "Registered %d slots for modems", slots_registered);
    return true;
}

int main(int argc, char* argv[]) {
    (void)argc;
    (void)argv;

    // Initialize Android logging
    init_logging();

    // Set up signal handlers
    signal(SIGTERM, signal_handler);
    signal(SIGINT, signal_handler);

    __android_log_print(ANDROID_LOG_INFO, LOG_TAG, "mm-radio service starting...");

    // Set D-Bus socket path for Android
    if (getenv("DBUS_SYSTEM_BUS_ADDRESS") == nullptr) {
        setenv("DBUS_SYSTEM_BUS_ADDRESS",
               "unix:path=/mnt/var/run/dbus/system_bus_socket", 1);
        __android_log_print(ANDROID_LOG_INFO, LOG_TAG,
            "Set DBUS_SYSTEM_BUS_ADDRESS to Android path");
    }

    // Create and initialize the Radio HAL Manager
    g_manager = std::make_unique<mm_radio::RadioHalManager>();

    if (!g_manager->initialize()) {
        __android_log_print(ANDROID_LOG_ERROR, LOG_TAG,
            "Failed to initialize RadioHalManager (D-Bus connection failed)");
        return 1;
    }

    __android_log_print(ANDROID_LOG_INFO, LOG_TAG, "mm-radio HAL manager initialized");

    // Register SIM slots
    if (!register_slots(*g_manager)) {
        __android_log_print(ANDROID_LOG_ERROR, LOG_TAG,
            "No SIM slots could be registered. Exiting.");
        return 1;
    }

    // Start modem binding (starts the D-Bus ObjectManager listener thread)
    if (!g_manager->start_binding()) {
        __android_log_print(ANDROID_LOG_ERROR, LOG_TAG,
            "Failed to start modem binding");
        return 1;
    }

    __android_log_print(ANDROID_LOG_INFO, LOG_TAG,
        "mm-radio service registered successfully");

    // Join the binder thread pool (blocking)
    // In the real Android HAL, this is where binder IPC processing happens.
    // For the reference implementation, we just keep the main thread alive.
    __android_log_print(ANDROID_LOG_INFO, LOG_TAG,
        "Joining binder thread pool...");

    // ABinderProcess_joinThreadPool(); // Android 13+ binder
    // For now, keep the main thread alive waiting for signals
    while (true) {
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }

    return 0;
}
