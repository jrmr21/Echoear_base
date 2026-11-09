#ifndef MEMORY_SETTING_H__
#define MEMORY_SETTING_H__

#include <stdint.h>

typedef struct 
{
    uint8_t     soft_version;
    bool        sdcard_status;
    uint8_t     screen_brightness;
    bool        hostspot_status;
    uint8_t     volume;
    uint8_t      battery_level;

} memory_setting_t;


static memory_setting_t memory_setting = {
    .soft_version       = 1,
    .sdcard_status      = false,
    .screen_brightness  = 35,
    .hostspot_status    = false,
    .volume             = 100,
    .battery_level      = 50,
};

#endif