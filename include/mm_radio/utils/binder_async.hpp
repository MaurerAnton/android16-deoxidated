/*
 * mm-radio-cpp — Binder async runtime adapter (C++ native)
 * SPDX-License-Identifier: Apache-2.0
 *
 * In the original Rust code, binder_async.rs bridges async-std with the 
 * Android binder thread pool. In C++ with NDK binder_ndk, this is handled 
 * natively by ABinderProcess — no adapter needed.
 *
 * This header documents the mapping and provides the Android NDK include.
 */

#pragma once

// Android NDK Binder headers (available in Android 13+ NDK)
#include <android/binder_process.h>
#include <android/binder_manager.h>
#include <android/binder_auto_utils.h>

namespace mm_radio::utils::binder {

/**
 * The Rust original (binder_async.rs) provided:
 *   1. AsyncStdRuntime — implements BinderAsyncRuntime using async_std::block_on
 *   2. Async pool — spawns work on async_std runtime
 *
 * In C++/NDK:
 *   - Blocking binder threads: ABinderProcess_joinThreadPool() handles all threading
 *   - Service registration: AServiceManager_addService() replaces binder::add_service()
 *   - Async dispatch: The binder framework invokes callbacks on its own thread pool
 *
 * No manual async runtime bridging is needed. The NDK binder implementation
 * already integrates with the Android process model.
 */

/**
 * Register a binder service (equivalent to Rust's add_binder_service! macro)
 *
 * Rust macro:
 *   add_binder_service!($inst, $obj, $name) => {
 *     let service = $obj::new_native_binder($inst);
 *     let service_name = $obj::get_descriptor() + "/" + $name;
 *     binder::add_service(&service_name, service.as_binder())
 *   }
 */
template<typename ServiceInterface>
inline bool add_binder_service(const char* instance_name,
                                std::shared_ptr<ServiceInterface> service) {
    auto descriptor = ServiceInterface::descriptor;
    std::string full_name = std::string(descriptor) + "/" + instance_name;

    binder_status_t status = AServiceManager_addService(
        service->asBinder().get(), full_name.c_str());

    return status == STATUS_OK;
}

/**
 * Join the binder thread pool (blocking call, equivalent to Rust's:
 *   binder::ProcessState::join_thread_pool()
 */
inline void join_thread_pool() {
    ABinderProcess_joinThreadPool();
}

} // namespace mm_radio::utils::binder
