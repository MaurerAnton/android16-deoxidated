/*
 * mm-radio-cpp tests - Error handling
 * SPDX-License-Identifier: Apache-2.0
 */

#include <gtest/gtest.h>
#include "mm_radio/utils/error.hpp"

using namespace mm_radio::utils;

TEST(ErrorTest, FromString) {
    auto err = Error::from_string("test error", __FILE__, __LINE__);
    EXPECT_EQ(err.kind(), ErrorKind::String);
    EXPECT_STREQ(err.what(), "test error");
}

TEST(ErrorTest, NoneOpt) {
    auto err = Error::none_opt(__FILE__, __LINE__);
    EXPECT_EQ(err.kind(), ErrorKind::OptNone);
}

TEST(ErrorTest, Poisoned) {
    auto err = Error::poisoned(__FILE__, __LINE__);
    EXPECT_EQ(err.kind(), ErrorKind::Poisoned);
}

TEST(ErrorTest, FromException) {
    std::runtime_error re("runtime error");
    auto err = Error::from_exception(re, __FILE__, __LINE__);
    EXPECT_EQ(err.kind(), ErrorKind::Error);
}

TEST(ErrorTest, LogDoesNotCrash) {
    auto err = Error::from_string("log test", __FILE__, __LINE__);
    EXPECT_NO_THROW(err.log());
}
