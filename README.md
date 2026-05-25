# android16-deoxidated

C++ rewrite of the Android Radio HAL — replacing Rust with native C++.

## What

A comprehensive C++ translation of the Android Radio Hardware Abstraction Layer
(HAL), removing all Rust code in favor of C++20 using native Android NDK
libraries. Targets Android 16 with backwards compatibility to Android 13.

The Radio HAL bridges the Android Telephony Framework (IRadioData, IRadioModem,
IRadioNetwork, IRadioSim, IRadioVoice, IRadioMessaging, IRadioConfig) to
ModemManager via D-Bus, enabling cellular connectivity on devices using the
ModemManager stack.

## Architecture

```
Android Telephony Framework (AIDL/Binder)
              │
    ┌─────────▼──────────┐
    │  mm-radio-service  │  ← C++ (this project)
    │  ┌───────────────┐ │
    │  │ RadioData      │ │
    │  │ RadioModem     │ │
    │  │ RadioNetwork   │ │  ← 7 HAL sub-interfaces
    │  │ RadioSim       │ │
    │  │ RadioVoice     │ │
    │  │ RadioMessaging │ │
    │  │ RadioConfig    │ │
    │  └───────┬───────┘ │
    │  RadioHalManager   │  ← modem hotplug + slot binding
    │  ┌───────┴───────┐ │
    │  │ 22 D-Bus      │ │
    │  │ proxies       │ │  ← sdbus-c++
    │  └───────────────┘ │
    └─────────┬──────────┘
              │ D-Bus
    ┌─────────▼──────────┐
    │   ModemManager     │
    └─────────┬──────────┘
              │ AT commands
    ┌─────────▼──────────┐
    │   Cellular Modem   │
    └────────────────────┘
```

## Rust → C++ Mapping

| Original (Rust) | Replacement (C++) |
|---|---|
| `zbus` D-Bus macros | `sdbus-c++` generated proxies |
| `binder` / `binder_ndk_sys` | `libbinder_ndk` (Android NDK) |
| `android_hardware_radio_*` AIDL crates | `aidl-cpp` generated headers |
| `async-std` / `futures` | `std::thread` / `std::mutex` |
| `Arc<RwLock<T>>` | `std::shared_mutex` |
| `Result<T, Error>` / `try{}` | exceptions + try-catch |
| `declare_async_iradio!` macro | `MM_ENTRY_CHECK` / `MM_OKAY` macros |

## Build

### Standalone (CMake)

```bash
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
make -j$(nproc)
```

### AOSP Integration (Soong)

Add to your manifest:

```xml
<project path="vendor/mm-radio-cpp"
         name="MaurerAnton/android16-deoxidated"
         revision="main"/>
```

Add to `device.mk`:

```makefile
PRODUCT_PACKAGES += android.hardware.mm-radio-service
```

The `Android.bp` in this repository registers the `android.hardware.mm-radio-service`
binary with all required Radio HAL AIDL interfaces.

## Dependencies (fetched at build time)

- `sdbus-c++` — D-Bus client library
- `libbinder_ndk` — Android Binder IPC (NDK)
- `aidl-cpp` — AIDL C++ code generator (AOSP build system)
- `spdlog` — structured logging (CMake builds)
- `nlohmann/json` — JSON handling (CMake builds)

## Version Coverage

One codebase covers Android 13 through 16. The build system generates
version-specific AIDL headers at compile time — no version-specific
code committed to the repository.

| Android | AIDL version | AIDL methods |
|---|---|---|
| 13 (API 33) | v1 | ~150 |
| 14 (API 34) | v3 | ~158 |
| 15 (API 35) | v3 | ~158 |
| 16 (API 36) | v4 | ~165 |

## License

Apache License 2.0
