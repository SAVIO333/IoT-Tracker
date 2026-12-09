
#include "header.h"
#include "driver/uart.h"

#define MODEM_UART UART_NUM_1
#define MODEM_TX GPIO_NUM_4
#define MODEM_RX GPIO_NUM_5

esp_err_t modem_init(void)
{
    uart_config_t config = {
        .baud_rate = 115200,
        .data_bits = UART_DATA_8_BITS,
        .parity = UART_PARITY_DISABLE,
        .stop_bits = UART_STOP_BITS_1,
        .flow_ctrl = UART_HW_FLOWCTRL_DISABLE,
        .source_clk = UART_SCLK_DEFAULT
    };

    ESP_ERROR_CHECK(uart_driver_install(MODEM_UART, 2048, 0, 0, NULL, 0));
    ESP_ERROR_CHECK(uart_param_config(MODEM_UART, &config));

    ESP_ERROR_CHECK(uart_set_pin(
        MODEM_UART, MODEM_TX, MODEM_RX,
        UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE
    ));

    printf("Cellular modem UART initialized\n");
    return ESP_OK;
}

esp_err_t modem_send_at(const char *command)
{
    if (command == NULL) {
        return ESP_ERR_INVALID_ARG;
    }

    uart_write_bytes(MODEM_UART, command, strlen(command));
    uart_write_bytes(MODEM_UART, "\r\n", 2);

    return ESP_OK;
}
