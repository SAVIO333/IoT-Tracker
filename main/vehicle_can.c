
#include "header.h"
#include "driver/twai.h"

#define CAN_TX GPIO_NUM_6
#define CAN_RX GPIO_NUM_7

esp_err_t vehicle_can_init(void)
{
    twai_general_config_t general_config =
        TWAI_GENERAL_CONFIG_DEFAULT(CAN_TX, CAN_RX, TWAI_MODE_NORMAL);

    twai_timing_config_t timing_config =
        TWAI_TIMING_CONFIG_500KBITS();

    twai_filter_config_t filter_config =
        TWAI_FILTER_CONFIG_ACCEPT_ALL();

    ESP_ERROR_CHECK(twai_driver_install(
        &general_config, &timing_config, &filter_config
    ));

    ESP_ERROR_CHECK(twai_start());

    printf("CAN interface initialized\n");
    return ESP_OK;
}

void vehicle_can_task(void *arg)
{
    twai_message_t message;

    while (1) {
        if (twai_receive(&message, pdMS_TO_TICKS(1000)) == ESP_OK) {
            printf("[CAN] ID: 0x%lx DLC: %d Data:",
                   (unsigned long)message.identifier,
                   message.data_length_code);

            for (int i = 0; i < message.data_length_code; i++) {
                printf(" %02X", message.data[i]);
            }

            printf("\n");
        }
    }
}
