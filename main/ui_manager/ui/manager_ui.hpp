#ifndef MANAGER_LVGL_UI_GUI_H
#define MANAGER_LVGL_UI_GUI_H

#include "lvgl.h"

#include "manager_screens.hpp"
#include "../ui_manager.h"

#ifdef __cplusplus

namespace manager_ui{

void manager_ui_init();
void ui_tick();

void loadScreen(enum ScreensEnum screenId);

}
#endif

#endif // EEZ_LVGL_UI_GUI_H