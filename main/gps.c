
#include "header.h"

#include "driver/uart.h"
#include "driver/gpio.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include <string.h>

#define GPS_UART       UART_NUM_2
#define GPS_TX_PIN     GPIO_NUM_17
#define GPS_RX_PIN     GPIO_NUM_16
#define GPS_BAUD_RATE  9600

#define GPS_BUFFER_SIZE 256

/* Initialize GPS UART communication */
esp_err_t gps_init(void)
{
    uart_config_t gps_config = {
        .baud_rate = GPS_BAUD_RATE,
        .data_bits = UART_DATA_8_BITS,
        .parity = UART_PARITY_DISABLE,
        .stop_bits = UART_STOP_BITS_1,
        .flow_ctrl = UART_HW_FLOWCTRL_DISABLE,
        .source_clk = UART_SCLK_DEFAULT
    };

    ESP_ERROR_CHECK(
        uart_driver_install(GPS_UART, 2048, 0, 0, NULL, 0)
    );

    ESP_ERROR_CHECK(
        uart_param_config(GPS_UART, &gps_config)
    );

    ESP_ERROR_CHECK(
        uart_set_pin(
            GPS_UART,
            GPS_TX_PIN,
            GPS_RX_PIN,
            UART_PIN_NO_CHANGE,
            UART_PIN_NO_CHANGE
        )
    );

    printf("[GPS] UART initialized successfully\n");

    return ESP_OK;
}

/* Continuously receive GPS data */
void gps_task(void *arg)
{
    uint8_t gps_data[GPS_BUFFER_SIZE];

    while (1)
    {
        int length = uart_read_bytes(
            GPS_UART,
            gps_data,
            GPS_BUFFER_SIZE - 1,
            pdMS_TO_TICKS(1000)
        );

        if (length > 0)
        {
            gps_data[length] = '\0';

            printf("[GPS DATA] %s\n", (char *)gps_data);
        }
    }
}
