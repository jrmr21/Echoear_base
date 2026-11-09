#include "test_devices_ui.h"
#include "test_devices_screens.h"

namespace f_app_test_devices
{
    static int16_t currentScreen = -1;
    void loadScreen(enum ScreensEnum id)
    {
        if (id != SCREEN_ID_MAIN || !objects.main)
        {
            return;
        }
        currentScreen = 0;
        lv_screen_load(objects.main);
    }
    void test_devices_ui_init()
    {
        static bool initialized = false;

        if (!initialized) {
            create_screens();
            initialized = true;
        
        lv_obj_add_flag(objects.menu_panel, LV_OBJ_FLAG_HIDDEN);
        lv_obj_remove_state(objects.menu_button, LV_STATE_CHECKED);
        lv_label_set_text(lv_obj_get_child(objects.menu_button, 0), "Menu  " LV_SYMBOL_DOWN);
        lv_obj_scroll_to_y(objects.main, 0, LV_ANIM_OFF);

        }
        loadScreen(SCREEN_ID_MAIN);
    }
    void ui_tick()
    {
        if (objects.main && currentScreen >= 0)
        {
            tick_screen(currentScreen);
        }
    }
}
