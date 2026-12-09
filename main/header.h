
#ifndef HEADER_H
#define HEADER_H

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include "esp_err.h"
#include <string.h>
#include "driver/gpio.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

/* GPS Module */
esp_err_t gps_init(void);
void gps_task(void *arg);

/* 4G Modem */
esp_err_t modem_init(void);
esp_err_t modem_send_at(const char *command);

/* Vehicle CAN Communication */
esp_err_t vehicle_can_init(void);
void vehicle_can_task(void *arg);

/* MPU6050 Motion Sensor */
esp_err_t mpu6050_init(void);
esp_err_t mpu6050_read(uint8_t *data);

/* Vehicle Monitoring */
void check_vehicle_status(void);

#endif
