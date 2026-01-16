#ifndef ULTRASONIC_H
#define ULTRASONIC_H

#include <Arduino.h>

void ultrasonic_init(void);
float ultrasonic_read_cm(void);

#endif