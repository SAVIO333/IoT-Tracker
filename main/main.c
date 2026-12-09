
#include "header.h"

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"

#define STATUS_LED GPIO_NUM_2

void app_main(void)
{
    printf("\n");
    printf("================================\n");
    printf(" SMART VEHICLE IOT TRACKER\n");
    printf(" ESP32 MAIN CONTROLLER\n");
    printf("================================\n");

    /* Initialize status LED */
    ESP_ERROR_CHECK(gpio_reset_pin(STATUS_LED));
    ESP_ERROR_CHECK(
        gpio_set_direction(STATUS_LED, GPIO_MODE_OUTPUT)
    );

    /* Initialize communication interfaces */
    ESP_ERROR_CHECK(gps_init());
    ESP_ERROR_CHECK(modem_init());
    ESP_ERROR_CHECK(vehicle_can_init());
    ESP_ERROR_CHECK(mpu6050_init());

    printf("All peripherals initialized.\n");

    /* Start GPS monitoring task */
    xTaskCreate(
        gps_task,
        "GPS_Task",
        4096,
        NULL,
        5,
        NULL
    );

    /* Start CAN monitoring task */
    xTaskCreate(
        vehicle_can_task,
        "CAN_Task",
        4096,
        NULL,
        5,
        NULL
    );

    /* Main controller loop */
    while (1)
    {
        gpio_set_level(STATUS_LED, 1);
        vTaskDelay(pdMS_TO_TICKS(500));

        gpio_set_level(STATUS_LED, 0);
        vTaskDelay(pdMS_TO_TICKS(500));

        check_vehicle_status();
    }
}

void check_vehicle_status(void)
{
    // Placeholder for vehicle monitoring and alert logic.
    // Motion and tamper detection will be implemented next.
}
