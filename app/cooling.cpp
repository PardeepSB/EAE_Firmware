/**
 * Ported over from "EAE_Coding" control loop
 */

/**********************************************************************************
 * Includes
 **********************************************************************************/
#include "cooling.hpp"
#include <iostream>

/**********************************************************************************
 * Class Public Methods
 **********************************************************************************/

void Cooling::Init()
{
    state_ = State::kStartup;
    pump_ = PumpCmd::kOff;
    fan_ = FanCmd::kOff;
    ignition_ = IgnitionState::kOff;
    coolant_temp_deg_c_ = 0;
    target_fan_pwm_ = 0.0f;
    level_status_ = 1; // default to submerged
    reservoir_level_ = 100.0f;
}

void Cooling::Process()
{
    SimulateReservoir();
    TickStateMachine();
}

/**********************************************************************************
 * Public Setters
 **********************************************************************************/

void Cooling::SetIgnition(bool ignition_status)
{
    ignition_ = static_cast<IgnitionState>(ignition_status);
}

void Cooling::SetCoolantTemp(float coolant_temp_deg_c)
{
    coolant_temp_deg_c_ = coolant_temp_deg_c;
}

void Cooling::SetLevelStatus(uint8_t level_status)
{
    level_status_ = level_status;
}

void Cooling::SetTargetPWM(float pwm)
{
    target_fan_pwm_ = pwm;
} 


/************************************************************************************
 * Private Methods - state machine
 ***********************************************************************************/

/************************************************************************************
 * @brief initial state upon startup, stay here for minimum one tick after init
 * 
 ***********************************************************************************/
void Cooling::StateStartup()
{
    if (ignition_ == IgnitionState::kOff || !TempSenseValid())
    {
        return;
    }

    if (ignition_ == IgnitionState::kOn)
    {
        pump_ = (level_status_ == 1) ? PumpCmd::kOn : PumpCmd::kOff;
        fan_ = FanCmd::kOff;
        target_fan_pwm_ = 0.0f;
        state_ = State::kRunning;
    }
}

/************************************************************************************
 * @brief running state, controls pump and  fan commands during normal operation
 * 
 ***********************************************************************************/
void Cooling::StateRunning()
{
    // Over temperature threshold or in fault condition
    if ((coolant_temp_deg_c_ >= kHighTempThreshold ) || !TempSenseValid()) 
    {
        state_ = State::kHighTemp;
        return;
    }

    // Ignition off, enter cooldown state
    if (ignition_ == IgnitionState::kOff)
    {
        state_ = State::kCooldown;
        return;
    }

    // Normal operation
    pump_ = (level_status_ == 1) ? PumpCmd::kOn : PumpCmd::kOff;

    // Fan state is driven by PID PWM demand, not by fixed temperature thresholds.
    fan_ = (target_fan_pwm_ > 0.0f) ? FanCmd::kOn : FanCmd::kOff;
}

/************************************************************************************
 * @brief cooldown state, undergoes system cooldown upon ignition turning off
 * 
 ***********************************************************************************/
void Cooling::StateCooldown()
{
    pump_ = (level_status_ == 1) ? PumpCmd::kOn : PumpCmd::kOff;
    fan_ = FanCmd::kOn;

    // System safe to turn off
    if (coolant_temp_deg_c_ <= kFanOffTemp)
    {
        state_ = State::kOff;
    }

    // Implementation for turning system off after a set period
    /*
    if (TimerIsExpired(timer_cooldown))
    {
        state_ = State::kOff;
    }
    */  
}

/************************************************************************************
 * @brief High Temperature, emergency cooldown to keep system operational
 * 
 ***********************************************************************************/
void Cooling::StateHighTemp()
{
    pump_ = (level_status_ == 1) ? PumpCmd::kOn : PumpCmd::kOff;
    fan_ = FanCmd::kOn;
    target_fan_pwm_ = 100.0f;
    
    // coolant temp falling below near maximum value
    if (coolant_temp_deg_c_ < kFanOnTemp)
    {
        // ignition still on, switch back to running state
        if (ignition_ == IgnitionState::kOn) 
        {
            state_ = State::kRunning;
        }
        // ignition off, switch to cooldown state
        else
        {
            state_ = State::kCooldown;
        }
    }
}

/************************************************************************************
 * @brief off state, handles commanding pump and fan to off 
 * 
 ***********************************************************************************/
void Cooling::StateOff()
{
    pump_ = PumpCmd::kOff;
    fan_ = FanCmd::kOff;
    target_fan_pwm_ = 0.0f;
}

/************************************************************************************
 * Private Methods -  other
 ***********************************************************************************/
bool Cooling::TempSenseValid()
{
    if (coolant_temp_deg_c_ <= kValidTempMax &&
        coolant_temp_deg_c_ >= kValidTempMin)
    {
        return true;
    }
    return false;
}

/**********************************************************************************
 * Private Methods - other
 **********************************************************************************/

void Cooling::SimulateReservoir()
{
    if (pump_ == PumpCmd::kOn) {
        reservoir_level_ -= 1.2f; // Simulate reservoir level change
    }
    else
    {
        reservoir_level_ += 1.2f; 
        if (reservoir_level_ > 100.0f)
        {
            reservoir_level_ = 100.0f; // Cap at 100%
        }
    }
}
