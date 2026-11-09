#include "ui/test_devices_actions.h"
#include "esp_log.h"

void action_test_devices_toggle_menu(lv_event_t *e)
{
    if (lv_event_get_code(e) != LV_EVENT_CLICKED)
    {
        return;
    }
    lv_obj_t *panel = (lv_obj_t *)lv_event_get_user_data(e);
    lv_obj_t *button = (lv_obj_t *)lv_event_get_target(e);
    if (!panel || !button)
    {
        return;
    }
    const bool opening = lv_obj_has_flag(panel, LV_OBJ_FLAG_HIDDEN);
    if (opening)
    {
        lv_obj_remove_flag(panel, LV_OBJ_FLAG_HIDDEN);
    }
    else
    {
        lv_obj_add_flag(panel, LV_OBJ_FLAG_HIDDEN);
    }
    lv_obj_set_state(button, LV_STATE_CHECKED, opening);
    lv_label_set_text(lv_obj_get_child(button, 0),
        opening ? "Menu  " LV_SYMBOL_UP : "Menu  " LV_SYMBOL_DOWN);
}
