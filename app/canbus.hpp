#ifndef CANBUS_HPP_
#define CANBUS_HPP_

#include <iostream>
#include <cstdint>

namespace canbus
{
    // simplified PGN structs for CAN messages containing specific measurements
    typedef struct 
    {
        float temperature;        // -20degC to 160degC (set by sensor datasheet)
    }
    pgnXXXXX_temp_sensor;

    typedef struct 
    {
        uint8_t level_status;     // 0 = dry, 1 = submerged
    }
    pgnXXXXX_level_status;

    typedef struct
    {
        pgnXXXXX_temp_sensor rx_temp;
        pgnXXXXX_level_status rx_level;
    }
    rxMessages;

    rxMessages Process_Rx(float coolant_temp, int level_status);
    void Process_Tx(int pump_state, float target_pwm);
}
#endif //CANBUS_HPP_