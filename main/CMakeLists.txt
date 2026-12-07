file(GLOB_RECURSE SOURCES
    "*.c"
    "task/*.c"
    "ui_manager/*.c"
    "ui_manager/*.cpp"
    "app/*.c"
    "app/*.cpp"
    "drivers/*.cpp"
    "drivers/*.c"
)

idf_component_register(
    SRCS    ${SOURCES}
    INCLUDE_DIRS    "."
                    "./task"
                    "./ui_manager"
                    "./app"
                    "./drivers"
    PRIV_REQUIRES
        bt
        nimble_central_utils
        esp_wifi
        esp_netif
        esp_event
        nvs_flash
        esp_driver_gpio
        esp_driver_i2c
        esp_driver_i2s
        esp_driver_ledc
        esp_driver_spi
        esp_driver_touch_sens
        esp_lcd
        esp_psram
)
