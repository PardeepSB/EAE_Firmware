/**********************************************************************************
 * Includes
 *********************************************************************************/
#include "pid.hpp"
#include "utils.hpp"

/**********************************************************************************
 * @brief Initialize PID controller
 * 
 *********************************************************************************/
void PID::Init()
{
    error = 0.0f;
    integrator = 0.0f;
    prev_measured = 0.0f;
    measured_delta = 0.0f;

    if (ki != 0.0f)
    {
        integrator_max = kOutputMax / ki;
        integrator_min = kOutputMin / ki;
    }
    else
    {
        integrator_max = 0.0f;
        integrator_min = 0.0f;
    }   
}

/**********************************************************************************
 * @brief Compute PID output based on setpoint and measured value
 * 
 *********************************************************************************/
float PID::Process(float setpoint, float measured)
{
    float pid_output;
    float proportional;
    float integral;
    float derivative;

    // Proportional
    // Controller drives cooling power, PWM should increase when measured > setpoint.
    error = measured - setpoint;
    proportional = kp * error;
    
    // Integral, simple anti-windup
    integrator += error;
    integrator = utils::CapMinMax(integrator, integrator_min, integrator_max);
    integral = ki * integrator;

    // derivative
    measured_delta = measured - prev_measured;
    derivative = -kd * measured_delta;
    prev_measured = measured;

    // calculate and limit output
    pid_output = proportional + integral + derivative;
    pid_output = utils::CapMinMax(pid_output, kOutputMin, kOutputMax);

    return pid_output;
}