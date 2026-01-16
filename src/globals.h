#ifndef GLOBALS_H
#define GLOBALS_H

#include "freertos/FreeRTOS.h"
#include "freertos/semphr.h"

extern float global_setpoint;
extern float current_position;
extern float current_velocity;

extern SemaphoreHandle_t m_setpoint;

#endif