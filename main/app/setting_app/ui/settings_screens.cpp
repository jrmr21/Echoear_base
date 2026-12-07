#include <string.h>

#include "settings_screens.h"
#include "settings_fonts.h"
#include "settings_actions.h"
#include "settings_vars.h"
#include "settings_ui.h"

#include <iostream>

#include <string.h>


namespace f_app_setting
{

objects_t objects;

//
// Event handlers
//

lv_obj_t *tick_value_change_obj;

//
// Screens
//
void create_screen_main() {
    lv_obj_t *obj = lv_obj_create(0);
    objects.main = obj;
    lv_obj_set_pos(obj, 0, 0);
    lv_obj_set_size(obj, 360, 360);
    {
        lv_obj_t *parent_obj = obj;
        {
            lv_obj_t *obj = lv_label_create(parent_obj);
            lv_obj_set_pos(obj, 140, 44);
            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
            lv_label_set_text_static(obj, "SETTINGS");
        }
        {
            lv_obj_t *obj = lv_obj_create(parent_obj);
            lv_obj_set_pos(obj, 60, 309);
            lv_obj_set_size(obj, 246, 99);
            lv_obj_add_event_cb(obj, action_return_call, LV_EVENT_SCROLL_END, (void *)0);
            lv_obj_add_flag(obj, LV_OBJ_FLAG_HIDDEN);
            lv_obj_remove_flag(obj, LV_OBJ_FLAG_SCROLL_WITH_ARROW);
            lv_obj_set_scrollbar_mode(obj, LV_SCROLLBAR_MODE_OFF);
            lv_obj_set_scroll_dir(obj, LV_DIR_VER);
            lv_obj_set_scroll_snap_x(obj, LV_SCROLL_SNAP_CENTER);
            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
        }
        {
            // btn_leave_app
            lv_obj_t *obj = lv_button_create(parent_obj);
            objects.btn_leave_app = obj;
            lv_obj_set_pos(obj, 0, 360);
            lv_obj_set_size(obj, 360, 47);
            lv_obj_add_event_cb(obj, action_return_call, LV_EVENT_RELEASED, (void *)0);
            lv_obj_add_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
            lv_obj_remove_flag(obj, LV_OBJ_FLAG_SCROLL_ON_FOCUS);
            lv_obj_remove_flag(obj, LV_OBJ_FLAG_SCROLL_WITH_ARROW);
            lv_obj_set_style_bg_color(obj, lv_color_hex(0xd05c6d), LV_PART_MAIN | LV_STATE_DEFAULT);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // label_leave_app
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.label_leave_app = obj;
                    lv_obj_set_pos(obj, 0, 0);
                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                    lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                    lv_label_set_text_static(obj, "RETURN");
                }
            }
        }
        {
            lv_obj_t *obj = lv_tabview_create(parent_obj);
            lv_obj_set_pos(obj, 0, 76);
            lv_obj_set_size(obj, 321, 218);
            lv_tabview_set_tab_bar_position(obj, LV_DIR_LEFT);
            lv_tabview_set_tab_bar_size(obj, 100);
            lv_obj_remove_flag(obj, LV_OBJ_FLAG_SCROLL_WITH_ARROW);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // tab_network
                    lv_obj_t *obj = lv_tabview_add_tab(parent_obj, "Network");
                    objects.tab_network = obj;
                    lv_obj_remove_flag(obj, LV_OBJ_FLAG_SCROLL_WITH_ARROW);
                    {
                        lv_obj_t *parent_obj = obj;
                        {
                            // label_hotspot
                            lv_obj_t *obj = lv_label_create(parent_obj);
                            objects.label_hotspot = obj;
                            lv_obj_set_pos(obj, LV_PCT(0), LV_PCT(0));
                            lv_obj_set_size(obj, LV_PCT(120), LV_PCT(24));
                            lv_obj_set_style_align(obj, LV_ALIGN_TOP_LEFT, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_label_set_text_static(obj, "Enable Hotspot");
                            {
                                lv_obj_t *parent_obj = obj;
                                {
                                    // switch_wifi_hotspot
                                    lv_obj_t *obj = lv_switch_create(parent_obj);
                                    objects.switch_wifi_hotspot = obj;
                                    lv_obj_set_pos(obj, LV_PCT(8), LV_PCT(0));
                                    lv_obj_set_size(obj, 50, 25);
                                    lv_obj_add_event_cb(obj, action_set_status_wifi_hotspot, LV_EVENT_RELEASED, (void *)0);
                                    lv_obj_set_style_align(obj, LV_ALIGN_DEFAULT, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_translate_x(obj, 120, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_translate_y(obj, -1, LV_PART_MAIN | LV_STATE_DEFAULT);
                                }
                            }
                        }
                        {
                            // label_myip
                            lv_obj_t *obj = lv_label_create(parent_obj);
                            objects.label_myip = obj;
                            lv_obj_set_pos(obj, -4, 44);
                            lv_obj_set_size(obj, LV_PCT(130), LV_PCT(16));
                            lv_label_set_text_static(obj, "IP adress : ");
                            {
                                lv_obj_t *parent_obj = obj;
                                {
                                    // label_var_ip
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.label_var_ip = obj;
                                    lv_obj_set_pos(obj, 73, 0);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_label_set_text(obj, "");
                                }
                            }
                        }
                        {
                            // label_BLE
                            lv_obj_t *obj = lv_label_create(parent_obj);
                            objects.label_ble = obj;
                            lv_obj_set_pos(obj, LV_PCT(0), LV_PCT(50));
                            lv_obj_set_size(obj, LV_PCT(100), LV_PCT(24));
                            lv_obj_add_event_cb(obj, action_set_status_ble, LV_EVENT_RELEASED, (void *)0);
                            lv_obj_set_style_align(obj, LV_ALIGN_TOP_LEFT, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_label_set_text_static(obj, "Enable BlueTooth");
                            {
                                lv_obj_t *parent_obj = obj;
                                {
                                    // switch ble
                                    lv_obj_t *obj = lv_switch_create(parent_obj);
                                    objects.switch_wifi_hotspot_1 = obj;
                                    lv_obj_set_pos(obj, LV_PCT(10), LV_PCT(0));
                                    lv_obj_set_size(obj, 50, 25);
                                    lv_obj_add_event_cb(obj, action_set_status_ble, LV_EVENT_RELEASED, (void *)0);
                                    lv_obj_set_style_align(obj, LV_ALIGN_DEFAULT, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_translate_x(obj, 120, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_obj_set_style_translate_y(obj, -1, LV_PART_MAIN | LV_STATE_DEFAULT);
                                }
                            }
                        }
                    }
                }
                {
                    // tab_screen
                    lv_obj_t *obj = lv_tabview_add_tab(parent_obj, "screen");
                    objects.tab_screen = obj;
                    lv_obj_remove_flag(obj, LV_OBJ_FLAG_SCROLL_WITH_ARROW);
                    {
                        lv_obj_t *parent_obj = obj;
                        {
                            lv_obj_t *obj = lv_obj_create(parent_obj);
                            lv_obj_set_pos(obj, -16, 0);
                            lv_obj_set_size(obj, 206, 66);
                            lv_obj_remove_flag(obj, LV_OBJ_FLAG_SCROLL_WITH_ARROW);
                            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                            {
                                lv_obj_t *parent_obj = obj;
                                {
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    lv_obj_set_pos(obj, 12, 0);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_label_set_text_static(obj, "Brightness :");
                                }
                                {
                                    // slider_brightness
                                    lv_obj_t *obj = lv_slider_create(parent_obj);
                                    objects.slider_brightness = obj;

                                        // edit
                                    lv_obj_set_pos(obj, 25, 35);
                                    lv_obj_set_size(obj, 150, 12);
                                /*
                                        lv_obj_set_pos(obj, 12, 28);
                                        lv_obj_set_size(obj, 150, 10);
                                */
                                    
                                    lv_slider_set_range(obj, 15, 100);
                                    
                                        // custom code
                                    lv_slider_set_value(obj, get_var_var_screen_power(), LV_ANIM_OFF);
                                    lv_obj_add_event_cb(obj, action_set_screen_brightness, LV_EVENT_RELEASED, (void *)0);
                                    
                                    
                                    lv_obj_add_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
                                    lv_obj_add_flag(obj, LV_OBJ_FLAG_SCROLL_CHAIN_HOR);
                                    lv_obj_remove_flag(obj, LV_OBJ_FLAG_SCROLL_ON_FOCUS);
                                    lv_obj_remove_flag(obj, LV_OBJ_FLAG_SCROLL_WITH_ARROW);
                                }
                            }
                        }
                    }
                }
                {
                    // tab_sound
                    lv_obj_t *obj = lv_tabview_add_tab(parent_obj, "sound");
                    objects.tab_sound = obj;
                    lv_obj_remove_flag(obj, LV_OBJ_FLAG_SCROLL_WITH_ARROW);
                    {
                        lv_obj_t *parent_obj = obj;
                        {
                            lv_obj_t *obj = lv_obj_create(parent_obj);
                            lv_obj_set_pos(obj, -16, 0);
                            lv_obj_set_size(obj, 206, 66);
                            lv_obj_remove_flag(obj, LV_OBJ_FLAG_SCROLL_WITH_ARROW);
                            lv_obj_set_style_pad_left(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_pad_top(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_pad_right(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_pad_bottom(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_bg_opa(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_border_width(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_obj_set_style_radius(obj, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
                            {
                                lv_obj_t *parent_obj = obj;
                                {
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    lv_obj_set_pos(obj, 12, 0);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_label_set_text_static(obj, "Volume :");
                                }
                                {
                                    // slider_sound
                                    lv_obj_t *obj = lv_slider_create(parent_obj);
                                    objects.slider_sound = obj;
                                    
                                    //lv_obj_set_pos(obj, 12, 28);
                                    lv_obj_set_pos(obj, 25, 35);
                                    lv_obj_set_size(obj, 150, 12);  //h=10

                                        // custom code
                                        // fail here
                                    lv_slider_set_value(obj, get_var_var_volume(), LV_ANIM_OFF);
                                    
                                    lv_obj_add_event_cb(obj, action_set_sound_volume, LV_EVENT_RELEASED, (void *)0);
                                    
                                    lv_obj_add_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
                                    lv_obj_add_flag(obj, LV_OBJ_FLAG_SCROLL_CHAIN_HOR);
                                    lv_obj_remove_flag(obj, LV_OBJ_FLAG_SCROLL_ON_FOCUS);
                                    lv_obj_remove_flag(obj, LV_OBJ_FLAG_SCROLL_WITH_ARROW);
                                }
                            }
                        }
                    }
                }
                {
                    // tab_info
                    lv_obj_t *obj = lv_tabview_add_tab(parent_obj, "INFO");
                    objects.tab_info = obj;
                    lv_obj_remove_flag(obj, LV_OBJ_FLAG_SCROLL_WITH_ARROW);
                    {
                        lv_obj_t *parent_obj = obj;
                        {
                            // label_version
                            lv_obj_t *obj = lv_label_create(parent_obj);
                            objects.label_version = obj;
                            lv_obj_set_pos(obj, LV_PCT(0), LV_PCT(15));
                            lv_obj_set_size(obj, LV_PCT(50), LV_PCT(30));
                            lv_label_set_text(obj, "Version :");
                            {
                                lv_obj_t *parent_obj = obj;
                                {
                                    // label_version_var
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.label_version_var = obj;
                                    lv_obj_set_pos(obj, LV_PCT(73), LV_PCT(0));
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_obj_set_style_align(obj, LV_ALIGN_DEFAULT, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text(obj, "");
                                }
                            }
                        }
                        {
                            // label_sdcard_status
                            lv_obj_t *obj = lv_label_create(parent_obj);
                            objects.label_sdcard_status = obj;
                            lv_obj_set_pos(obj, LV_PCT(0), LV_PCT(0));
                            lv_obj_set_size(obj, LV_PCT(60), LV_PCT(35));
                            lv_obj_set_style_align(obj, LV_ALIGN_LEFT_MID, LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_label_set_text_static(obj, "SD card mount :");
                            {
                                lv_obj_t *parent_obj = obj;
                                {
                                    // label_var_sdcard_status
                                    lv_obj_t *obj = lv_label_create(parent_obj);
                                    objects.label_var_sdcard_status = obj;
                                    lv_obj_set_pos(obj, -13, 0);
                                    lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                                    lv_obj_set_style_align(obj, LV_ALIGN_TOP_RIGHT, LV_PART_MAIN | LV_STATE_DEFAULT);
                                    lv_label_set_text(obj, get_var_var_sdcard_status());
                                }
                            }
                        }
                        {
                            // bar_status_battery
                            lv_obj_t *obj = lv_bar_create(parent_obj);
                            objects.bar_status_battery = obj;
                            lv_obj_set_pos(obj, 0, 140);
                            lv_obj_set_size(obj, 150, 18);
                            lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE);
                            lv_obj_set_style_bg_color(obj, lv_color_hex(0x2b9325), LV_PART_INDICATOR | LV_STATE_DEFAULT);
                        }
                        {
                            // label_battery_status
                            lv_obj_t *obj = lv_label_create(parent_obj);
                            objects.label_battery_status = obj;
                            lv_obj_set_pos(obj, 60, 141);
                            lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                            lv_obj_set_style_text_color(obj, lv_color_hex(0xffffff), LV_PART_MAIN | LV_STATE_DEFAULT);
                            lv_label_set_text(obj, "");
                        }
                    }
                }
            }
        }
    }
    
    tick_screen_main();
}


void tick_screen_main() {
    {
        const char *new_val = get_var_var_local_ipadress();
        const char *cur_val = lv_label_get_text(objects.label_var_ip);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.label_var_ip;
            lv_label_set_text(objects.label_var_ip, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_var_version();
        const char *cur_val = lv_label_get_text(objects.label_version_var);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.label_version_var;
            lv_label_set_text(objects.label_version_var, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_var_sdcard_status();
        const char *cur_val = lv_label_get_text(objects.label_var_sdcard_status);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.label_var_sdcard_status;
            lv_label_set_text(objects.label_var_sdcard_status, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        int32_t new_val = get_var_var_status_battery();
        int32_t cur_val = lv_bar_get_value(objects.bar_status_battery);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.bar_status_battery;
            lv_bar_set_value(objects.bar_status_battery, new_val, LV_ANIM_OFF);
            tick_value_change_obj = NULL;
        }
    }
    {
        uint8_t new_val = get_var_var_status_battery();
        uint8_t cur_val = lv_bar_get_value(objects.bar_status_battery);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.bar_status_battery;
            lv_bar_set_value(objects.bar_status_battery, new_val, LV_ANIM_OFF);
            tick_value_change_obj = NULL;
        }
    }
}

typedef void (*tick_screen_func_t)();
tick_screen_func_t tick_screen_funcs[] = {
    tick_screen_main,
};
void tick_screen(int screen_index) {
    if (screen_index >= 0 && screen_index < 1) {
        tick_screen_funcs[screen_index]();
    }
}
void tick_screen_by_id(enum ScreensEnum screenId) {
    tick_screen(screenId - 1);
}

//
// Fonts
//

ext_font_desc_t fonts[] = {
#if LV_FONT_MONTSERRAT_8
    { "MONTSERRAT_8", &lv_font_montserrat_8 },
#endif
#if LV_FONT_MONTSERRAT_10
    { "MONTSERRAT_10", &lv_font_montserrat_10 },
#endif
#if LV_FONT_MONTSERRAT_12
    { "MONTSERRAT_12", &lv_font_montserrat_12 },
#endif
#if LV_FONT_MONTSERRAT_14
    { "MONTSERRAT_14", &lv_font_montserrat_14 },
#endif
#if LV_FONT_MONTSERRAT_16
    { "MONTSERRAT_16", &lv_font_montserrat_16 },
#endif
#if LV_FONT_MONTSERRAT_18
    { "MONTSERRAT_18", &lv_font_montserrat_18 },
#endif
#if LV_FONT_MONTSERRAT_20
    { "MONTSERRAT_20", &lv_font_montserrat_20 },
#endif
#if LV_FONT_MONTSERRAT_22
    { "MONTSERRAT_22", &lv_font_montserrat_22 },
#endif
#if LV_FONT_MONTSERRAT_24
    { "MONTSERRAT_24", &lv_font_montserrat_24 },
#endif
#if LV_FONT_MONTSERRAT_26
    { "MONTSERRAT_26", &lv_font_montserrat_26 },
#endif
#if LV_FONT_MONTSERRAT_28
    { "MONTSERRAT_28", &lv_font_montserrat_28 },
#endif
#if LV_FONT_MONTSERRAT_30
    { "MONTSERRAT_30", &lv_font_montserrat_30 },
#endif
#if LV_FONT_MONTSERRAT_32
    { "MONTSERRAT_32", &lv_font_montserrat_32 },
#endif
#if LV_FONT_MONTSERRAT_34
    { "MONTSERRAT_34", &lv_font_montserrat_34 },
#endif
#if LV_FONT_MONTSERRAT_36
    { "MONTSERRAT_36", &lv_font_montserrat_36 },
#endif
#if LV_FONT_MONTSERRAT_38
    { "MONTSERRAT_38", &lv_font_montserrat_38 },
#endif
#if LV_FONT_MONTSERRAT_40
    { "MONTSERRAT_40", &lv_font_montserrat_40 },
#endif
#if LV_FONT_MONTSERRAT_42
    { "MONTSERRAT_42", &lv_font_montserrat_42 },
#endif
#if LV_FONT_MONTSERRAT_44
    { "MONTSERRAT_44", &lv_font_montserrat_44 },
#endif
#if LV_FONT_MONTSERRAT_46
    { "MONTSERRAT_46", &lv_font_montserrat_46 },
#endif
#if LV_FONT_MONTSERRAT_48
    { "MONTSERRAT_48", &lv_font_montserrat_48 },
#endif
};

//
// Color themes
//

uint32_t active_theme_index = 0;

//
//
//

void create_screens() {

// Set default LVGL theme
    lv_display_t *dispp = lv_display_get_default();
    lv_theme_t *theme = lv_theme_default_init(dispp, lv_palette_main(LV_PALETTE_BLUE), lv_palette_main(LV_PALETTE_RED), true, LV_FONT_DEFAULT);
    lv_display_set_theme(dispp, theme);
    
    // Initialize screens
    // Create screens
    create_screen_main();
}

}