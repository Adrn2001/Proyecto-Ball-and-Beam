#ifndef PID_H
#define PID_H

struct PIDController
{
    float kp;
    float ki;
    float kd;

    float prev_error;
    float integral;
    float output;
};

void pid_init(PIDController *pid, float kp, float ki, float kd);
float pid_compute(PIDController *pid, float setpoint, float measurement, float dt);

#endif
