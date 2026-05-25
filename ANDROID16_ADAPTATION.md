Android 15 -> 16 Adaptation Notes
================================

This file documents all changes needed to port GloDroid from Android 15
to Android 16 on the PinePhone.

1. Kernel Update (6.6 -> 6.12)
-------------------------------
Android 16 uses android16-6.12 GKI kernel.
Update the manifest:
  OLD: refs/tags/android15-6.6.56_r00
  NEW: refs/tags/android16-6.12.x_r00

PinePhone kernel patches (megi patches) need rebase:
  - glodroid-6.6  -> glodroid-6.12
  - glodroid-drm-6.6 -> glodroid-drm-6.12
  - megi-*-6.6 patches -> megi-*-6.12

Affected manifest file: manifests/glodroid.xml
Line: <project path="glodroid/kernel/common-android15-6.6-lts"

2. AIDL Radio HAL Interface Changes
-------------------------------------
Android 16 radio HAL may have:
  - New methods added to IRadio* interfaces
  - Deprecated methods removed
  - New enum values in RadioError, RadioTechnology, etc.

Action: Re-run aidl-cpp on the Android 16 AIDL definitions.
  $ aidl-cpp -o gen/ \
    -I hardware/interfaces/radio/aidl/ \
    hardware/interfaces/radio/aidl/**/*.aidl

New generated headers go to: gen/include/aidl/android/hardware/radio/

3. Binder NDK API Changes
--------------------------
Android 16 uses binder_ndk (C API via libbinder_ndk).
No changes needed from the C++ wrapper in binder_async.hpp.
ABinderProcess_joinThreadPool() and AServiceManager_addService()
are stable across Android 13-16.

4. sdbus-c++ Compatibility
----------------------------
Ensure sdbus-c++ v1.5+ is available in AOSP tree.
The library is fetched via CMake FetchContent for standalone builds
and must be added as a prebuilt or source library for AOSP builds.

5. ModemManager Version
------------------------
The current manifest pins ModemManager at a specific commit.
Android 16 may need a newer ModemManager version.
Check: https://gitlab.freedesktop.org/mobile-broadband/ModemManager

6. Compiler Flags
------------------
Android 16 AOSP uses Clang 18+.
C++20 continues to be supported.
No code changes required for the C++ translation.

7. Verified Boot / AVB
-----------------------
Android 16 may enforce stronger verified boot policies.
PinePhone uses U-Boot, not AOSP bootloader, so AVB is N/A.

8. SELinux Policy Updates
--------------------------
Android 16 may add new SELinux restrictions for vendor HALs.
Update: device/pinephone/sepolicy/vendor/
Ensure mm-radio-service has permissions for:
  - D-Bus socket access (/mnt/var/run/dbus/system_bus_socket)
  - Binder IPC with system_server
  - ModemManager interface

9. API Level
------------
Android 15: API 35 (VENDOR_API_LEVEL)
Android 16: API 36 (VENDOR_API_LEVEL)
Update any API-level conditionals in the build system.

10. Testing
-----------
After porting:
  1. Boot AOSP with the new kernel
  2. Verify mm-radio-service starts: `adb logcat -b radio | grep mm-radio`
  3. Run VTS tests: `atest VtsHalRadioTargetTest`
  4. Test modem functionality: calls, SMS, data, SIM detection
