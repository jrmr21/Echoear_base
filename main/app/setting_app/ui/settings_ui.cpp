#if defined(EEZ_FOR_LVGL)
#include <eez/core/vars.h>
#endif

#include "settings_ui.h"
#include "settings_screens.h"
#include "settings_actions.h"
#include "settings_vars.h"


#include <string.h>

namespace f_app_setting
{
    static int16_t currentScreen = -1;

    static lv_obj_t *getLvglObjectFromIndex(int32_t index) {
        if (index == -1) {
            return 0;
        }
        return ((lv_obj_t **)&objects)[index];
    }

    void loadScreen(enum ScreensEnum screenId) {
        currentScreen = screenId - 1;
        lv_obj_t *screen = getLvglObjectFromIndex(currentScreen);
        lv_scr_load_anim(screen, LV_SCR_LOAD_ANIM_FADE_IN, 200, 0, false);
    }

    void settings_ui_init() 
    {
        static bool initialized = false;

        if (!initialized) {
            create_screens();
            initialized = true;
        }
        
        loadScreen(SCREEN_ID_MAIN);
    }

    void ui_tick() {
        tick_screen(currentScreen);
    }
}
