#include <gtest/gtest.h>
#include "pid.hpp"

TEST(PIDTest, ZeroError)
{
    PID pid(1.0f, 0.0f, 0.0f);
    float output = pid.Process(20.0f, 20.0f);
    EXPECT_FLOAT_EQ(output, 0.0f);
}

TEST(PIDTest, PositiveError)
{
    PID pid(1.0f, 0.0f, 0.0f);
    pid.Init();
    float output = pid.Process(10.0f, 25.0f);
    EXPECT_GT(output, 0.0f);
}

TEST(PIDTest, CapOutputMax)
{
    PID pid(100.0f, 0.0f, 0.0f);
    pid.Init();
    float output = pid.Process(0.0f, 100.0f);
    EXPECT_FLOAT_EQ(output, 100.0f);
}

TEST(PIDTest, CapOutputMin)
{
    PID pid(100.0f, 0.0f, 0.0f);
    pid.Init();
    float output = pid.Process(100.0f, 0.0f);
    EXPECT_FLOAT_EQ(output, 0.0f);
}

TEST(PIDTest, IntegralAntiWindup)
{
    PID pid(0.0f, 10.0f, 0.0f);
    pid.Init();
    // test that integrator doesn't wind up beyond max
    for (int i = 0; i < 50; ++i)
    {
        pid.Process(0.0f, 10.0f); 
    }
    float output = pid.Process(0.0f, 10.0f);

    EXPECT_FLOAT_EQ(output, 100.0f);
}
