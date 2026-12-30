#include <gtest/gtest.h>
#include "embedded_logger.h"

// Test default log level is NONE
TEST(LoggerTest, DefaultLogLevel) {
    set_system_log_level(LOG_NAV, LOG_LEVEL_NONE);
    testing::internal::CaptureStdout();
    logger(LOG_NAV, LOG_LEVEL_INFO, "This should not be printed");
    std::string output = testing::internal::GetCapturedStdout();
    EXPECT_EQ(output, "");
}

TEST(LoggerTest, EnableLogLevel) {
    set_system_log_level(LOG_NAV, LOG_LEVEL_INFO);
    testing::internal::CaptureStdout();
    logger(LOG_NAV, LOG_LEVEL_INFO, "Satellites active");
    std::string output = testing::internal::GetCapturedStdout();
    EXPECT_EQ(output, "System: NAV    INFO: Satellites active\n");
}

TEST(LoggerTest, Filter) {
    set_system_log_level(LOG_NAV, LOG_LEVEL_WARNING);
    testing::internal::CaptureStdout();
    logger(LOG_NAV, LOG_LEVEL_INFO, "This should not be printed");
    logger(LOG_NAV, LOG_LEVEL_WARNING, "Battery low");
    std::string output = testing::internal::GetCapturedStdout();
    EXPECT_EQ(output, "System: NAV    WARNING: Battery low\n");
}

TEST(LoggerTest, FilterMotor) {
    set_system_log_level(LOG_NAV, LOG_LEVEL_WARNING);
    set_system_log_level(LOG_MOTOR, LOG_LEVEL_CRITICAL);
    testing::internal::CaptureStdout();
    logger(LOG_NAV, LOG_LEVEL_WARNING, "Slight buffering");
    logger(LOG_MOTOR, LOG_LEVEL_WARNING, "Increased rotation speed. No issues");
    std::string output = testing::internal::GetCapturedStdout();
    EXPECT_EQ(output, "System: NAV    WARNING: Slight buffering\n");
}

TEST(LoggerTest, LevelMAX) {
    set_system_log_level(LOG_NAV, LOG_LEVEL_CRITICAL);
    testing::internal::CaptureStdout();
    logger(LOG_MAX, LOG_LEVEL_CRITICAL, "Testing LOG_MAX");
    std::string output = testing::internal::GetCapturedStdout();
    EXPECT_EQ(output, "");
    EXPECT_FALSE(logger(LOG_MAX, LOG_LEVEL_NONE, "Testing LOG_MAX"));
}

TEST(LoggerTest, LevelNONE) {
    set_system_log_level(LOG_NAV, LOG_LEVEL_NONE);
    testing::internal::CaptureStdout();
    logger(LOG_NAV, LOG_LEVEL_NONE, "hello");
    std::string output = testing::internal::GetCapturedStdout();
    EXPECT_EQ(output, "");
}

TEST(LoggerTest, Nullptr) {
    set_system_log_level(LOG_NAV, LOG_LEVEL_NONE);
    testing::internal::CaptureStdout();
    logger(LOG_NAV, LOG_LEVEL_INFO, nullptr);
    std::string output = testing::internal::GetCapturedStdout();
    EXPECT_EQ(output, "System: NAV    ERROR: nullptr    try again\n");
    EXPECT_TRUE(logger(LOG_NAV, LOG_LEVEL_INFO, nullptr));
}