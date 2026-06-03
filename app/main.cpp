/**
 * Description:
 *  @brief Main.cpp file for the purpose of testing state changes and control logic 
 *      - Provides initialization and main process function
 *      - Primary logic found in cooling module
 * 
 *  TODO:
 *  1. Simulate sending and receiving data over CANBUS.
 *  2. Use a PID loop.
 *  3. Create a state machine.
 *  4. Pass command line arguments for setpoints. 
 *  5. Use external dependencies managed by CMake or Vcpkg.
 *  6. Build on Linux, use a shell script to launch and pass params at runtime or use MSYS2 and python.
 *  7. Use Gtest to implement unit testing.
 *  8. “DO NOT” ship dependencies in your project, use static linking or use your build system.
 */

/**********************************************************************************
 * Includes
 **********************************************************************************/
#include <cstdlib>
#include <chrono>
#include <thread>
#include "pid.hpp"
#include "cooling.hpp"
#include "canbus.hpp"

// Objects
static Cooling cooling_c;
static PID PID_c(4.0f, 0.1f, 0.5f);

// local function prototypes
static void MainProcessInputs();
static void MainProcessFunctions();
static void MainProcessOutputs();

// All run-time values below are arbitrary
// reservoir simulation thresholds
static constexpr float kDryLevelThreshold = 20.0f;
static constexpr float kSubmergedLevelThreshold = 30.0f;
// temperature increase to simulate engine heat generation
static constexpr float temperature_delta = 0.3f;
// degrees of cooling at 100% PWM
static constexpr float max_fan_cooling = 0.8f;

float setpoint = 30.0f; // Default temperature setpoint (degC)
float simulated_temp = 25.0f; // Simulate initial coolant temperature (degC)
uint8_t level_status = 1; // Simulate level status (0 = dry, 1 = submerged)
static bool inputs_are_ready = false;

/**********************************************************************************
 * Public function definitions
 **********************************************************************************/

void MainInit()
{
    cooling_c.Init();
    PID_c.Init();
    cooling_c.SetIgnition(true);
    cooling_c.SetTargetPWM(0.0f);
    cooling_c.SetCoolantTemp(simulated_temp);
    cooling_c.SetLevelStatus(level_status);

}

void MainRun()
{
    while(1)
    {
        MainProcessInputs();
        if (inputs_are_ready)
        {
            MainProcessFunctions();
            MainProcessOutputs();
        }
        // delay to make output readable (decrease to simulate faster)
        std::this_thread::sleep_for(std::chrono::milliseconds(1000));
    }
}

/**********************************************************************************
 * Local function definitions
 **********************************************************************************/

/************************************************************************************
 * @brief Simulate receiving CAN messages and processing them, including updating
 *        coolant temperature and level status based on simulated conditions
 * 
 ***********************************************************************************/
static void MainProcessInputs()
{
    // Simulate receiving CAN messages and processing them

    // Simulate temperature change based on temperature increase and fan cooling effect
    float fan_cooling = cooling_c.GetTargetPWM() * 0.01f * max_fan_cooling;
    simulated_temp += temperature_delta - fan_cooling;

    // pump control simulated by reservoir level change
    if (cooling_c.GetReservoirLevel() < kDryLevelThreshold) {
        level_status = 0u; // dry
    }
    else if (cooling_c.GetReservoirLevel() > kSubmergedLevelThreshold) 
    {
        level_status = 1u; // submerged
    }
    std::cout << "\nReservoir Level: " << cooling_c.GetReservoirLevel() << "%" << std::endl;

    // Receive CAN messages and update cooling system state
    canbus::rxMessages rx_data = canbus::Process_Rx(simulated_temp, level_status);
    cooling_c.SetCoolantTemp(rx_data.rx_temp.temperature);
    cooling_c.SetLevelStatus(rx_data.rx_level.level_status);

    inputs_are_ready = true;
}

/************************************************************************************
 * @brief Execute all processing functions, including state machine and PID loop
 * 
 ***********************************************************************************/
static void MainProcessFunctions()
{
    cooling_c.SetCoolantTemp(simulated_temp);
    float fan_pwm = PID_c.Process(setpoint, simulated_temp);
    cooling_c.SetTargetPWM(fan_pwm);
    cooling_c.Process();
}

/************************************************************************************
 * @brief Execute all output tasks 
 * 
 ***********************************************************************************/
static void MainProcessOutputs()
{
    // Simulate processing and sending CAN messages
    canbus::Process_Tx(static_cast<int>(cooling_c.GetPumpState()), cooling_c.GetTargetPWM());
}

/************************************************************************************
 * @brief Main function to initialize and run the cooling system
 *
 ***********************************************************************************/
int main(int argc, char* argv[])
{
    if (argc == 2)
    {
        setpoint = atof(argv[1]);
        std::cout << "Temperature setpoint is: " << setpoint << "degC\n";
    }
    else
    {
        std::cout << "No setpoint provided, using default.\n";
    }

    MainInit();
    MainRun();

    return 0;
}