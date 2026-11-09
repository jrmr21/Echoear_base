#include "esp_log.h"

#include "setting_app.h"

#include "ui/settings_actions.h"
#include "ui_manager/ui_manager.h"

#include "drivers/screen/D_screen.h"

void action_event_temp(lv_event_t * e)
{
    lv_event_code_t event_code = lv_event_get_code(e);

    if(event_code == LV_EVENT_RELEASED) 
    {
        ESP_LOGI("setting APP", "UI btn release");
    }
}

void action_set_status_wifi_hotspot(lv_event_t * e)
{
    lv_event_code_t event_code = lv_event_get_code(e);

    lv_obj_t *checkbox = (lv_obj_t *)lv_event_get_target(e);
    bool cochee = lv_obj_has_state(checkbox, LV_STATE_CHECKED);

    if(event_code == LV_EVENT_RELEASED) 
    {
        // add set wifi and call activate
        ESP_LOGI("setting APP", "set_status_wifi_hotspot %d", cochee);
    }
}

void action_set_status_ble(lv_event_t * e)
{
    lv_event_code_t event_code = lv_event_get_code(e);

    lv_obj_t *checkbox = (lv_obj_t *)lv_event_get_target(e);
    bool cochee = lv_obj_has_state(checkbox, LV_STATE_CHECKED);

    if(event_code == LV_EVENT_RELEASED) 
    {
        // add set wifi and call activate
        ESP_LOGI("setting APP", "set_status_ble %d", cochee);
    }
}

void action_set_screen_brightness(lv_event_t * e)
{
    lv_event_code_t event_code = lv_event_get_code(e);

    if(event_code == LV_EVENT_RELEASED) 
    {
        lv_obj_t *slider = (lv_obj_t *)lv_event_get_target(e);
        uint8_t i = lv_slider_get_value(slider);

        set_var_var_screen_power(i);
        ESP_LOGI("setting APP", "set_screen_brightness %d", i);
    }
}

void action_set_sound_volume(lv_event_t * e)
{
    lv_event_code_t event_code = lv_event_get_code(e);

    if(event_code == LV_EVENT_RELEASED) 
    {
        lv_obj_t *slider = (lv_obj_t *)lv_event_get_target(e);
        uint8_t i = lv_slider_get_value(slider);

        set_var_var_volume(i);
        ESP_LOGI("setting APP", "set_sound_volume %d", i);
    }
}