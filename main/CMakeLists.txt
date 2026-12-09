
idf_component_register(
    SRCS
        "main.c"
        "gps.c"
        "modem.c"
        "vehicle_can.c"
        "mpu6050.c"
    INCLUDE_DIRS "."
    REQUIRES driver
)
