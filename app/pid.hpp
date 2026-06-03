#ifndef PID_HPP_
#define PID_HPP_

#include <cstdint>

class PID
{
  public:

    PID(float p_gain, float i_gain, float d_gain) 
    {
        kp = p_gain;
        ki = i_gain;
        kd = d_gain;
    };

    void Init();
    float Process(float setpoint, float measured);

  private:
    
    // output limits
    constexpr static float kOutputMin = 0.0f;
    constexpr static float kOutputMax = 100.0f;

    // gains
    float kp;
    float ki;
    float kd;

    // integrator limits
    float integrator_min;
    float integrator_max;
    
    //internal states
    float error;
    float prev_measured;
    float integrator;
    float measured_delta;

};

#endif  // PID_HPP_
