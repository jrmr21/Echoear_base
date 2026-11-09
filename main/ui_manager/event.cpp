#include "ui_manager.h"
#include "esp_log.h"


void action_start_app(lv_event_t * e)
{
    lv_event_code_t event_code = lv_event_get_code(e);
    
    if(event_code == LV_EVENT_RELEASED) 
    {
        uint8_t i = (int) lv_event_get_user_data(e);

        ESP_LOGI("UI MANAGER", "Start APP from %d", i);
        run_app_start(i);
    }
}

void action_return_call(lv_event_t * e)
{
    lv_event_code_t event_code = lv_event_get_code(e);

    if(event_code == LV_EVENT_RELEASED) 
    {
        start_ui_manager();
        ESP_LOGI("App request", "Return to main");
    }   
}