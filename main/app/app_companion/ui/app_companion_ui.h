#ifndef APP_COMPANION_UI_H
#define APP_COMPANION_UI_H
#include "lvgl.h"

#ifdef __cplusplus
namespace f_app_companion
{
    enum Emotion { JOYEUX, AMOUREUX, TRISTE, ENDORMI, EMOTION_COUNT };
    void app_companion_ui_init();
    void set_emotion(Emotion emotion);
    Emotion get_emotion();
    void ui_tick(); // Le timer LVGL anime deja le compagnon.
}
#endif
#endif
