#include "motor.h"
#include "driver/gpio.h"
#include "driver/ledc.h"
#include <cmath>

#define IN1 GPIO_NUM_32
#define IN2 GPIO_NUM_33
#define ENA GPIO_NUM_25

void motor_init(void) {
    gpio_set_direction(IN1, GPIO_MODE_OUTPUT);
    gpio_set_direction(IN2, GPIO_MODE_OUTPUT);

    ledc_timer_config_t timer = {};
    timer.speed_mode = LEDC_HIGH_SPEED_MODE;
    timer.timer_num = LEDC_TIMER_0;
    timer.duty_resolution = LEDC_TIMER_10_BIT;
    timer.freq_hz = 1000;
    ledc_timer_config(&timer);

    ledc_channel_config_t channel = {};
    channel.channel = LEDC_CHANNEL_0;
    channel.duty = 0;
    channel.gpio_num = ENA;
    channel.speed_mode = LEDC_HIGH_SPEED_MODE;
    channel.timer_sel = LEDC_TIMER_0;
    ledc_channel_config(&channel);
}

void motor_set(float u) {
    if (u > 1.0f) u = 1.0f;
    if (u < -1.0f) u = -1.0f;

    gpio_set_level(IN1, u > 0);
    gpio_set_level(IN2, u < 0);

    uint32_t duty = static_cast<uint32_t>(fabs(u) * 1023);
    ledc_set_duty(LEDC_HIGH_SPEED_MODE, LEDC_CHANNEL_0, duty);
    ledc_update_duty(LEDC_HIGH_SPEED_MODE, LEDC_CHANNEL_0);
}