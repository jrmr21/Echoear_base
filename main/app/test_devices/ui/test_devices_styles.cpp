#include "test_devices_styles.h"
namespace f_app_test_devices
{
    void style_button(lv_obj_t *button)
    {
        lv_obj_set_style_radius(button, 12, 0);
        lv_obj_set_style_border_width(button, 0, 0);
        lv_obj_set_style_shadow_width(button, 0, 0);
        lv_obj_set_style_bg_color(button, lv_color_hex(0x276C98), 0);
        lv_obj_set_style_bg_color(button, lv_color_hex(0x174563), LV_STATE_PRESSED);
        lv_obj_set_style_text_color(button, lv_color_hex(0xFFFFFF), 0);
    }
}
