#ifndef TFT_DISPLAY_H
#define TFT_DISPLAY_H

#include <Arduino.h>

void tft_init();
void tft_update(float position, float setpoint, float time_est);

#endif