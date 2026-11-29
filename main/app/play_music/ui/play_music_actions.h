#ifndef PLAY_MUSIC_ACTIONS_H
#define PLAY_MUSIC_ACTIONS_H
#include "lvgl.h"
#ifdef __cplusplus
extern "C"
{
#endif
    /* Fourni par le gestionnaire existant. */
    void action_return_call(lv_event_t *e);
    void action_play_music(lv_event_t *e);
#ifdef __cplusplus
}
#endif
#endif
