#ifndef TEST_DEVICES_SCREENS_H
#define TEST_DEVICES_SCREENS_H
#include "lvgl.h"
#ifdef __cplusplus
namespace f_app_test_devices
{
    enum ScreensEnum
    {
        _SCREEN_ID_FIRST = 1, SCREEN_ID_MAIN = 1, _SCREEN_ID_LAST = 1
    };
    typedef struct _objects_t
    {
        lv_obj_t *main;
        lv_obj_t *menu_button;
        lv_obj_t *menu_panel;
        lv_obj_t *return_button;
    } objects_t;
    extern objects_t objects;
    void create_screen_main();
    void tick_screen_main();
    void tick_screen_by_id(enum ScreensEnum screenId);
    void tick_screen(int screen_index);
    void create_screens();
}
#endif
#endif
