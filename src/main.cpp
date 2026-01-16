#include <Arduino.h>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include "freertos/semphr.h"

#include "globals.h"
#include "pid.h"
#include "ultrasonic.h"
#include "motor.h"
#include "datalogger.h"
#include "time_estimator.h"
#include "wifi_ws.h"
#include "tft_display.h"

/* ---------- Variables globales ---------- */
float global_setpoint = 20.0f;
float current_position = 0.0f;
float current_velocity = 0.0f;

/* ---------- RTOS objects ---------- */
SemaphoreHandle_t m_setpoint;
QueueHandle_t q_position;
QueueHandle_t q_control;

/* ---------- Tarea Ultrasonido ---------- */
void task_ultrasonic(void *pv)
{
    float prev = 0.0f;

    while (1)
    {
        current_position = ultrasonic_read_cm();
        current_velocity = (current_position - prev) / 0.02f;
        prev = current_position;

        xQueueSend(q_position, &current_position, 0);
        vTaskDelay(pdMS_TO_TICKS(20));
    }
}

/* ---------- Tarea PID ---------- */
void task_pid(void *pv)
{
    PIDController pid;
    pid_init(&pid, 1.2f, 0.4f, 0.05f);

    float pos, ctrl, sp;

    while (1)
    {
        if (xQueueReceive(q_position, &pos, portMAX_DELAY))
        {
            xSemaphoreTake(m_setpoint, portMAX_DELAY);
            sp = global_setpoint;
            xSemaphoreGive(m_setpoint);

            ctrl = pid_compute(&pid, sp, pos, 0.02f);

            xQueueSend(q_control, &ctrl, 0);
            datalogger_push(pos, sp);
        }
    }
}

/* ---------- Tarea Motor ---------- */
void task_motor(void *pv)
{
    float u;
    while (1)
    {
        if (xQueueReceive(q_control, &u, portMAX_DELAY))
        {
            motor_set(u);
        }
    }
}

/* ---------- SETUP (Arduino) ---------- */
void setup()
{
    Serial.begin(115200);

    m_setpoint = xSemaphoreCreateMutex();
    q_position = xQueueCreate(5, sizeof(float));
    q_control  = xQueueCreate(5, sizeof(float));

    ultrasonic_init();
    motor_init();
    wifi_ap_init();   // ← ahora sí, en Arduino
    tft_init();
    datalogger_init();

    xTaskCreate(task_ultrasonic, "ultra", 4096, NULL, 5, NULL);
    xTaskCreate(task_pid,        "pid",   4096, NULL, 6, NULL);
    xTaskCreate(task_motor,      "motor", 2048, NULL, 5, NULL);
}

/* ---------- LOOP ---------- */
void loop()
{
    websocket_loop();   // importante para WebSocket
    vTaskDelay(pdMS_TO_TICKS(10));
}
