#include "ultrasonic.h"
#include "driver/gpio.h"
#include "esp_timer.h"
#include <algorithm>
#include <Arduino.h>

#define TRIG_PIN GPIO_NUM_27
#define ECHO_PIN GPIO_NUM_26

template <typename T>
T clamp(T val, T min_val, T max_val)
{
    if (val < min_val) return min_val;
    if (val > max_val) return max_val;
    return val;
}

void ultrasonic_init(void) {
    gpio_config_t io_conf = {};
    io_conf.mode = GPIO_MODE_OUTPUT;
    io_conf.pin_bit_mask = (1ULL << TRIG_PIN);
    gpio_config(&io_conf);

    io_conf.mode = GPIO_MODE_INPUT;
    io_conf.pin_bit_mask = (1ULL << ECHO_PIN);
    gpio_config(&io_conf);

    gpio_set_level(TRIG_PIN, 0);
}

float ultrasonic_read_cm(void) {
    gpio_set_level(TRIG_PIN, 1);
    delayMicroseconds(10);
    gpio_set_level(TRIG_PIN, 0);

    while (!gpio_get_level(ECHO_PIN));
    int64_t start = esp_timer_get_time();

    while (gpio_get_level(ECHO_PIN));
    int64_t end = esp_timer_get_time();

    float distance = (end - start) * 0.0343f / 2.0f;
    distance = clamp(distance, 0.0f, 40.0f);
    return distance;
}