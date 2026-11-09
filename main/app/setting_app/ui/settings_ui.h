#ifndef EEZ_LVGL_UI_GUI_H
#define EEZ_LVGL_UI_GUI_H

#include <lvgl.h>
#include "settings_screens.h"


#ifdef __cplusplus
namespace f_app_setting
{
    void settings_ui_init();
    void ui_tick();
    void loadScreen(enum ScreensEnum screenId);
}
#endif


#endif // EEZ_LVGL_UI_GUI_H