#ifndef SETTING_APP_H_
#define SETTING_APP_H_

#include <stdio.h>
#include <string.h>

#include "ui_manager/app_type.h"
#include "ui/settings_ui.h"


void start_setting_app();

#ifdef __cplusplus
extern "C" {
#endif

    // c code here
    void action_event_temp(lv_event_t * e);

    char* get_var_var_version();
    uint8_t get_var_var_screen_power();
    uint8_t get_var_var_volume();
    uint8_t get_var_var_status_battery();

    char* get_var_txt_status_battery();
    char* get_var_var_sdcard_status();
    char* get_var_var_hotspot_status();
    char* get_var_var_local_ipadress();

    void set_var_var_version(uint8_t value);
    void set_var_var_screen_power(uint8_t value);
    void set_var_var_sdcard_status(bool value);
    void set_var_var_hotspot_status(bool value);
    void set_var_var_volume(uint8_t value);
    void set_var_var_status_battery(uint8_t value);

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
    // c++ code here
    namespace f_app_setting 
    {
        void get_app_declaration(app_description_t* MyApp);
    }
#endif


#endif