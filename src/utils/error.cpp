/*
 * mm-radio HAL (https://github.com/GloDroid/mm-radio)
 * SPDX-License-Identifier: Apache-2.0
 */

#include "mm_radio/utils/error.hpp"
#include <android/log.h>

namespace mm_radio::utils {

void Error::log() const {
    const char* kind_str;
    switch (kind_) {
        case ErrorKind::String:   kind_str = "String"; break;
        case ErrorKind::Error:    kind_str = "Error"; break;
        case ErrorKind::OptNone:  kind_str = "OptNone"; break;
        case ErrorKind::Poisoned: kind_str = "Poisoned"; break;
        default:                  kind_str = "Unknown"; break;
    }
    __android_log_print(ANDROID_LOG_ERROR, "mm-radio",
        "%s: %s at %s", kind_str, message_.c_str(), location_.c_str());
}

} // namespace mm_radio::utils
