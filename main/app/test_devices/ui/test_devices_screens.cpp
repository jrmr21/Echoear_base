#include "test_devices_screens.h"
#include "test_devices_actions.h"
#include "test_devices_styles.h"
#include "test_devices_fonts.h"
#include "../src/test_devices_labels.h"
extern "C" void test_devices_refresh_labels(void);

namespace f_app_test_devices
{
    objects_t objects = {};
    ext_font_desc_t fonts[] = {{ "DEFAULT", LV_FONT_DEFAULT }};

    void create_screen_main()
    {
        if (objects.main)
        {
            return;
        }
        objects = {};
        objects.main = lv_obj_create(nullptr);
        lv_obj_null_on_delete(&objects.main);
        lv_obj_set_size(objects.main, 360, 360);
        lv_obj_add_flag(objects.main, LV_OBJ_FLAG_SCROLLABLE);
        lv_obj_set_scroll_dir(objects.main, LV_DIR_VER);
        lv_obj_set_style_bg_color(objects.main, lv_color_hex(0x101820), 0);
        lv_obj_set_style_text_color(objects.main, lv_color_hex(0xFFFFFF), 0);
        lv_obj_set_style_pad_all(objects.main, 0, 0);

        lv_obj_t *title = lv_label_create(objects.main);
        lv_label_set_text(title, "test_devices");
        lv_obj_align(title, LV_ALIGN_TOP_MID, 0, 42);

        objects.menu_panel = lv_obj_create(objects.main);
        lv_obj_set_size(objects.menu_panel, 216, 160);
        lv_obj_align(objects.menu_panel, LV_ALIGN_TOP_MID, 0, 136);
        lv_obj_set_style_pad_all(objects.menu_panel, 0, 0);
        lv_obj_set_style_border_width(objects.menu_panel, 0, 0);
        lv_obj_set_style_radius(objects.menu_panel, 16, 0);
        lv_obj_set_style_bg_color(objects.menu_panel, lv_color_hex(0x1C2938), 0);
        lv_obj_add_flag(objects.menu_panel, LV_OBJ_FLAG_SCROLLABLE);
        lv_obj_set_scroll_dir(objects.menu_panel, LV_DIR_VER);
        lv_obj_set_scrollbar_mode(objects.menu_panel, LV_SCROLLBAR_MODE_AUTO);
        lv_obj_set_style_pad_all(objects.menu_panel, 8, 0);
        lv_obj_set_style_pad_row(objects.menu_panel, 8, 0);
        lv_obj_set_flex_flow(objects.menu_panel, LV_FLEX_FLOW_COLUMN);
        lv_obj_null_on_delete(&objects.menu_panel);
        lv_obj_add_flag(objects.menu_panel, LV_OBJ_FLAG_HIDDEN);

        objects.menu_button = lv_button_create(objects.main);
        lv_obj_set_size(objects.menu_button, 216, 48);
        lv_obj_align(objects.menu_button, LV_ALIGN_TOP_MID, 0, 80);
        style_button(objects.menu_button);
        lv_obj_add_event_cb(objects.menu_button, action_test_devices_toggle_menu,
            LV_EVENT_CLICKED, objects.menu_panel);
        lv_obj_t *label = lv_label_create(objects.menu_button);
        lv_label_set_text(label, "Menu  " LV_SYMBOL_DOWN);
        lv_obj_center(label);
        // Same RETURN navigation and position as setting_app.
        objects.return_button = lv_button_create(objects.main);
        lv_obj_set_pos(objects.return_button, 0, 360);
        lv_obj_set_size(objects.return_button, 360, 47);
        lv_obj_set_style_bg_color(objects.return_button, lv_color_hex(0xD05C6D), 0);
        lv_obj_add_event_cb(objects.return_button, action_return_call,
            LV_EVENT_RELEASED, nullptr);
        lv_obj_t *return_label = lv_label_create(objects.return_button);
        lv_label_set_text(return_label, "RETURN");
        lv_obj_center(return_label);
        test_devices_refresh_labels();
    }
    void tick_screen_main()
    {
    }
    void tick_screen(int index)
    {
        if (index == 0)
        {
            tick_screen_main();
        }
    }
    void tick_screen_by_id(enum ScreensEnum id)
    {
        if (id == SCREEN_ID_MAIN)
        {
            tick_screen_main();
        }
    }
    void create_screens()
    {
        create_screen_main();
    }
}



extern "C" void test_devices_refresh_labels(void)
{
    using namespace f_app_test_devices;

    if (!objects.menu_panel)
    {
        return;
    }

    lv_obj_clean(objects.menu_panel);
    uint8_t count = test_devices_label_count();
    test_devices_label_t entry;

    if (count == 0)
    {
        lv_obj_t *label = lv_label_create(objects.menu_panel);
        lv_label_set_text(label, "Aucun appareil");
    }

    for (uint8_t index = 0; index < count; index++)
    {
        if (test_devices_get_label(index, &entry) != TEST_DEVICES_OK)
        {
            continue;
        }

        lv_obj_t *label = lv_label_create(objects.menu_panel);
        lv_obj_set_width(label, LV_PCT(100));
        lv_label_set_long_mode(label, LV_LABEL_LONG_WRAP);
        lv_label_set_text(label, entry.name);
    }

    lv_obj_scroll_to_y(objects.menu_panel, 0, LV_ANIM_OFF);
}
