#include <gtest/gtest.h>
#include "cooling.hpp"

static void RunningStateStart(Cooling& cooling, float temp, uint8_t level)
{
    cooling.Init();
    cooling.SetIgnition(true);
    cooling.SetCoolantTemp(temp);
    cooling.SetLevelStatus(level);
    cooling.Process();  // Startup State
    cooling.Process();  // Running State
}

TEST(CoolingTest, CapMinTargetPwm)
{
    Cooling c;
    c.Init();
    c.SetTargetPWM(-10.0f);

    EXPECT_FLOAT_EQ(c.GetTargetPWM(), 0.0f);
}

TEST(CoolingTest, CapMaxTargetPwm)
{
    Cooling c;
    c.Init();
    c.SetTargetPWM(200.0f);

    EXPECT_FLOAT_EQ(c.GetTargetPWM(), 100.0f);
}

TEST(CoolingTest, ReservoirDryPumpState)
{
    Cooling c;
    c.Init();
    c.SetIgnition(true);
    c.SetCoolantTemp(25.0f);
    c.SetLevelStatus(0u);
    c.Process();

    EXPECT_EQ(c.GetPumpState(), 0u);
}

TEST(CoolingTest, ReservoirFullPumpState)
{
    Cooling c;
    c.Init();
    c.SetIgnition(true);
    c.SetCoolantTemp(25.0f);
    c.SetLevelStatus(1u);
    c.Process(); 

    EXPECT_EQ(c.GetPumpState(), 1u);
    EXPECT_LE(c.GetReservoirLevel(), 100.0f);
}

TEST(CoolingTest, TransitionToHighTemp)
{
    Cooling c;
    RunningStateStart(c, 30.0f, 1u);
    c.SetCoolantTemp(100.0f);
    c.Process();    // Running State with high temp
    c.Process();    // High Temp State transition

    EXPECT_EQ(c.GetPumpState(), 1u);
    EXPECT_FLOAT_EQ(c.GetTargetPWM(), 100.0f);
    EXPECT_EQ(c.GetCoolingState(), Cooling::State::kHighTemp);
}

TEST(CoolingTest, TransitionFromHighTempToRunning)
{
    Cooling c;
    RunningStateStart(c, 30.0f, 1u);
    c.SetCoolantTemp(100.0f);
    c.Process();    // Running State with high temp
    c.Process();    // High Temp State transition
    c.SetCoolantTemp(30.0f);
    c.Process();    // Transition back to Running State

    EXPECT_EQ(c.GetCoolingState(), Cooling::State::kRunning);
}

TEST(CoolingTest, TransitionFromHighTempToCooldown)
{
    Cooling c;
    RunningStateStart(c, 30.0f, 1u);
    c.SetCoolantTemp(100.0f);
    c.Process();    // Running State with high temp
    c.Process();    // High Temp State transition
    c.SetCoolantTemp(30.0f);
    c.SetIgnition(false);
    c.Process();    // Transition back to Running State

    EXPECT_EQ(c.GetCoolingState(), Cooling::State::kCooldown);
}

TEST(CoolingTest, TransitionToCooldownState)
{
    Cooling c;
    RunningStateStart(c, 30.0f, 1u);
    c.SetIgnition(false);
    c.Process();    // Cooldown State transition after ignition off

    EXPECT_EQ(c.GetCoolingState(), Cooling::State::kCooldown);
}

TEST(CoolingTest, TransitionToOffState)
{
    Cooling c;
    RunningStateStart(c, 30.0f, 1u);
    c.SetIgnition(false);
    c.Process(); // Cooldown State transition
    c.SetCoolantTemp(30.0f);
    c.Process(); // Off State transition

    EXPECT_FLOAT_EQ(c.GetTargetPWM(), 0.0f);
    EXPECT_EQ(c.GetCoolingState(), Cooling::State::kOff);
}