#ifndef MEMORY_SETTING_H__
#define MEMORY_SETTING_H__

#include <stdint.h>

typedef struct 
{
    uint8_t     soft_version;
    uint8_t     screen_brightness;
    bool        sdcard_status;
    bool        hostspot_status;
    bool        ble_status;
    uint8_t     volume;
    uint8_t     battery_level;

} memory_setting_t;


static memory_setting_t memory_setting = {
    .soft_version       = 1,
    .screen_brightness  = 0,
    .sdcard_status      = false,
    .hostspot_status    = false,
    .ble_status         = false,
    .volume             = 0,
    .battery_level      = 50,
};

#endif