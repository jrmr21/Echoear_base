#ifndef EEZ_LVGL_UI_SCREENS_H
#define EEZ_LVGL_UI_SCREENS_H

#include "lvgl.h"
 

#ifdef __cplusplus
namespace f_app_setting
{

    enum ScreensEnum 
    {
        _SCREEN_ID_FIRST = 1,
        SCREEN_ID_MAIN = 1,
        _SCREEN_ID_LAST = 1
    };


// Screens
typedef struct _objects_t {
    lv_obj_t *main;
    lv_obj_t *btn_leave_app;
    lv_obj_t *label_leave_app;
    lv_obj_t *tab_network;
    lv_obj_t *label_hotspot;
    lv_obj_t *switch_wifi_hotspot;
    lv_obj_t *label_myip;
    lv_obj_t *label_var_ip;
    lv_obj_t *label_ble;
    lv_obj_t *switch_wifi_hotspot_1;
    lv_obj_t *tab_screen;
    lv_obj_t *slider_brightness;
    lv_obj_t *tab_sound;
    lv_obj_t *slider_sound;
    lv_obj_t *tab_info;
    lv_obj_t *label_version;
    lv_obj_t *label_version_var;
    lv_obj_t *label_sdcard_status;
    lv_obj_t *label_var_sdcard_status;
    lv_obj_t *bar_status_battery;
    lv_obj_t *label_battery_status;
} objects_t;

extern objects_t objects;

void create_screen_main();
void tick_screen_main();

void tick_screen(int screen_index);

void create_screens();
void tick_screen_by_id(enum ScreensEnum screenId);
}
#endif

#endif /*EEZ_LVGL_UI_SCREENS_H*/