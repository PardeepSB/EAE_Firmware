#ifndef COOLING_HPP_
#define COOLING_HPP_

#include <cstdint>
#include "utils.hpp"

#define DIM(x) (sizeof(x) / sizeof((x)[0]))

// Cooling controller class.
class Cooling {
  public:
    enum class State : uint8_t {
      kStartup = 0,
      kRunning,
      kCooldown,
      kHighTemp,
      kOff,
      kCount
    };

    Cooling(void) {};
    
    void Init();
    void Process();

    // Getters & Setters
    void SetIgnition(bool ignition_status);
    void SetCoolantTemp(float coolant_temp_deg_c);
    void SetLevelStatus(uint8_t level_status);
    void SetTargetPWM(float pwm);
    float GetTargetPWM()     { return utils::CapMinMax(target_fan_pwm_, kOutputPwmMin, kOutputPwmMax); }
    float GetReservoirLevel(){ return reservoir_level_; }
    uint8_t GetPumpState()   { return static_cast<uint8_t>(pump_); }
    State GetCoolingState()  { return state_; }

  private:
    enum class PumpCmd : uint8_t {
      kOff = 0,         // Pump off
      kOn,              // Pump on
      kUndefined = 0xF  // N/A
    };

    enum class FanCmd : uint8_t {
      kOff = 0,         // Fan off
      kOn,              // Fan on
      kUndefined = 0xF  // N/A
    };

    enum class IgnitionState : uint8_t {
      kOff = 0,         // Ignition off
      kOn,              // Ignition on
      kUndefined = 0xF  // N/A
    };

    // State handlers.
    void StateStartup();
    void StateRunning();
    void StateCooldown();
    void StateHighTemp();
    void StateOff();

    // table of pointers to state functions.     
    static constexpr void (Cooling::*const kStateTable[])() = {
        &Cooling::StateStartup,
        &Cooling::StateRunning,
        &Cooling::StateCooldown,
        &Cooling::StateHighTemp,
        &Cooling::StateOff,
    };
    static_assert(DIM(kStateTable) == static_cast<uint8_t>(State::kCount));

    // State machine tick 
    void TickStateMachine() {
      (this->*kStateTable[static_cast<uint8_t>(state_)])();
    }

    void SimulateReservoir();
    bool TempSenseValid();
    
    // temperature imits
    static constexpr float kValidTempMax = 95.0f;
    static constexpr float kValidTempMin = -40.0f; 
    static constexpr float kHighTempThreshold = 90.0f; 
    static constexpr float kFanOffTemp = 40.0f;
    static constexpr float kFanOnTemp = 45.0f;
    static constexpr float kSubmergedLevelThreshold = 30.0f;
    static constexpr float kOutputPwmMin = 0.0f;
    static constexpr float kOutputPwmMax = 100.0f;

    // members
    State state_;
    PumpCmd pump_;
    FanCmd fan_;
    IgnitionState ignition_;
    float coolant_temp_deg_c_;
    float target_fan_pwm_;
    uint8_t level_status_;
    float reservoir_level_;

};

#endif  // COOLING_HPP_
