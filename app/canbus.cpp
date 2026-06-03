#include "canbus.hpp"

namespace canbus
{

// Simulated CAN message handlers for testing purposes.
static void PgnXXXXX_TxHandler_PumpCmd(int pump_state)
{
    std::cout << "[CAN TX] PumpStateCmd = " << pump_state << std::endl; 
}

static void PgnXXXXX_TxHandler_FanCmd(float target_pwm)
{
    std::cout << "[CAN TX] FanPwmCmd = " << target_pwm << std::endl; 
}

static pgnXXXXX_temp_sensor PgnXXXXX_RxHandler_TempSense(float temperature)
{
    pgnXXXXX_temp_sensor pgn_XXXXX;
    pgn_XXXXX.temperature = temperature;
    std::cout << "[CAN RX] Temperature = " << temperature << std::endl;
    return pgn_XXXXX;
}

static pgnXXXXX_level_status PgnXXXXX_RxHandler_LevelSense(float level_status)
{
    pgnXXXXX_level_status pgn_XXXXX;
    pgn_XXXXX.level_status = level_status;
    std::cout << "[CAN RX] Level Status = " << level_status << std::endl;
    return pgn_XXXXX;
}

// Public functions implementations
rxMessages Process_Rx(float coolant_temp, int level_status)
{
    rxMessages messages;
    messages.rx_temp = PgnXXXXX_RxHandler_TempSense(coolant_temp);
    messages.rx_level = PgnXXXXX_RxHandler_LevelSense(level_status);
    return messages;
}

void Process_Tx(int pump_state, float target_pwm)
{
    PgnXXXXX_TxHandler_PumpCmd(pump_state);
    PgnXXXXX_TxHandler_FanCmd(target_pwm);
}

};