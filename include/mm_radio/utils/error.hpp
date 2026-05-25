/*
 * mm-radio HAL (https://github.com/GloDroid/mm-radio)
 *
 * SPDX-License-Identifier: Apache-2.0
 * Copyright (C) 2023 The GloDroid Project
 * C++ translation: mm-radio-cpp
 */

#pragma once

#include <string>
#include <stdexcept>
#include <memory>

namespace mm_radio::utils {

enum class ErrorKind {
    String,
    Error,
    OptNone,
    Poisoned,
};

class Error : public std::exception {
public:
    // Constructors
    static Error from_string(const std::string& msg,
                             const char* file, int line) {
        return Error(ErrorKind::String, msg, file, line);
    }

    static Error from_exception(const std::exception& e,
                                const char* file, int line) {
        return Error(ErrorKind::Error, e.what(), file, line);
    }

    static Error none_opt(const char* file, int line) {
        return Error(ErrorKind::OptNone, "Option was None", file, line);
    }

    static Error poisoned(const char* file, int line) {
        return Error(ErrorKind::Poisoned, "Mutex poisoned", file, line);
    }

    // Create Error from any exception using template conversion
    template<typename E>
    static Error from(const E& e, const char* file, int line) {
        try {
            std::rethrow_if_nested(e);
        } catch (...) {}
        return Error(ErrorKind::Error, e.what(), file, line);
    }

    const char* what() const noexcept override {
        return message_.c_str();
    }

    ErrorKind kind() const { return kind_; }
    const std::string& message() const { return message_; }
    const std::string& location() const { return location_; }

    void log() const;

private:
    Error(ErrorKind kind, const std::string& msg,
          const char* file, int line)
        : kind_(kind)
        , message_(msg)
        , location_(std::string(file) + ":" + std::to_string(line)) {}

    ErrorKind kind_;
    std::string message_;
    std::string location_;
};

// Helper macros for error creation with source location
#define MM_ERR_STRING(msg) \
    mm_radio::utils::Error::from_string(msg, __FILE__, __LINE__)

#define MM_ERR_NONEOPT() \
    mm_radio::utils::Error::none_opt(__FILE__, __LINE__)

#define MM_ERR_POISONED() \
    mm_radio::utils::Error::poisoned(__FILE__, __LINE__)

#define MM_ERR_FROM(e) \
    mm_radio::utils::Error::from(e, __FILE__, __LINE__)

} // namespace mm_radio::utils
