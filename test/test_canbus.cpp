#include <gtest/gtest.h>
#include <iostream>
#include <string>
#include "canbus.hpp"

TEST(CanbusTest, ProcessRxReturnsTemperatureAndLevel)
{
    canbus::rxMessages rx_msg = canbus::Process_Rx(65.0f, 1u);

    EXPECT_FLOAT_EQ(rx_msg.rx_temp.temperature, 65.0f);
    EXPECT_EQ(rx_msg.rx_level.level_status, 1u);
}

TEST(CanbusTest, ProcessTxPrintsPumpAndFanCommands)
{
    testing::internal::CaptureStdout();
    canbus::Process_Tx(1u, 25.25f);
    std::string output = testing::internal::GetCapturedStdout();

    // Confirm output does equal expected output, otherwise not found
    EXPECT_NE(output.find("[CAN TX] PumpStateCmd = 1"), std::string::npos);
    EXPECT_NE(output.find("[CAN TX] FanPwmCmd = 25.25"), std::string::npos);
}