
#include "header.h"
#include "driver/i2c.h"

#define I2C_PORT I2C_NUM_0
#define MPU6050_ADDR 0x68

esp_err_t mpu6050_init(void)
{
    i2c_config_t config = {
        .mode = I2C_MODE_MASTER,
       .sda_io_num = GPIO_NUM_21,
.scl_io_num = GPIO_NUM_8,
        .sda_pullup_en = GPIO_PULLUP_ENABLE,
        .scl_pullup_en = GPIO_PULLUP_ENABLE,
        .master.clk_speed = 100000
    };

    ESP_ERROR_CHECK(i2c_param_config(I2C_PORT, &config));
    ESP_ERROR_CHECK(i2c_driver_install(
        I2C_PORT, config.mode, 0, 0, 0
    ));

    printf("MPU6050 I2C initialized\n");
    return ESP_OK;
}

esp_err_t mpu6050_read(uint8_t *data)
{
    if (data == NULL) {
        return ESP_ERR_INVALID_ARG;
    }

    return i2c_master_read_from_device(
        I2C_PORT,
        MPU6050_ADDR,
        data,
        1,
        pdMS_TO_TICKS(100)
    );
}
