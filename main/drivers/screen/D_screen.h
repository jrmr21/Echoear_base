#ifndef D_SCREEN_H__
#define D_SCREEN_H__

#include "drivers/memory_settings.h"
#include "bsp/esp_vocat.h"

#define CORE0                0   // interface, app, LVGL
#define SCREEN_DRIVER_FLAG   "SCREEN DRIVER"

#ifdef __cplusplus
extern "C" {
#endif

esp_err_t   init_screen_lvgl();                     // init screen, touch and lvgl
uint8_t     get_brightness_level();                 // get brightness level
esp_err_t   set_brightness_level(uint8_t in);       // set brightness level

#ifdef __cplusplus
}
#endif

#endif