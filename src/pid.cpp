#include "pid.h"

void pid_init(PIDController *pid, float kp, float ki, float kd)
{
    pid->kp = kp;
    pid->ki = ki;
    pid->kd = kd;
    pid->prev_error = 0.0f;
    pid->integral = 0.0f;
    pid->output = 0.0f;
}

float pid_compute(PIDController *pid, float setpoint, float measurement, float dt)
{
    float error = setpoint - measurement;

    pid->integral += error * dt;
    float derivative = (error - pid->prev_error) / dt;

    pid->output =
        pid->kp * error +
        pid->ki * pid->integral +
        pid->kd * derivative;

    pid->prev_error = error;
    return pid->output;
}
