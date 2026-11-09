#ifndef EEZ_LVGL_UI_VARS_H
#define EEZ_LVGL_UI_VARS_H

#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

// Flow global variables

enum FlowGlobalVariables {
    FLOW_GLOBAL_VARIABLE_VAR_VERSION = 0,
    FLOW_GLOBAL_VARIABLE_VAR_SCREEN_POWER = 1,
    FLOW_GLOBAL_VARIABLE_VAR_SDCARD_STATUS = 2,
    FLOW_GLOBAL_VARIABLE_VAR_HOTSPOT_STATUS = 3,
    FLOW_GLOBAL_VARIABLE_VAR_VOLUME = 4,
    FLOW_GLOBAL_VARIABLE_VAR_STATUS_BATTERY = 5,
    FLOW_GLOBAL_VARIABLE_VAR_LOCAL_IPADRESS = 6
};

// Native global variables

extern char* get_var_var_version();
extern void set_var_var_version(uint8_t value);
extern uint8_t get_var_var_screen_power();
extern void set_var_var_screen_power(uint8_t value);
extern char* get_var_var_sdcard_status();
extern void set_var_var_sdcard_status(bool value);
extern char* get_var_var_hotspot_status();
extern void set_var_var_hotspot_status(bool value);
extern uint8_t get_var_var_volume();
extern void set_var_var_volume(uint8_t value);
extern uint8_t get_var_var_status_battery();
extern void set_var_var_status_battery(uint8_t value);
extern const char *get_var_var_local_ipadress();
extern void set_var_var_local_ipadress(const char *value);

#ifdef __cplusplus
}
#endif

#endif /*EEZ_LVGL_UI_VARS_H*/