#ifndef PLAY_MUSIC_SCREENS_H
#define PLAY_MUSIC_SCREENS_H
#include "lvgl.h"
#ifdef __cplusplus
namespace f_app_play_music
{
    enum { MUSIC_BUTTON_COUNT = 32 };
    typedef struct
    {
        lv_obj_t *main;
        lv_obj_t *music_list;
        lv_obj_t *music_buttons[MUSIC_BUTTON_COUNT];
        lv_obj_t *return_button;
    } objects_t;
    extern objects_t objects;
    void create_screens();
}
#endif
#endif
