#include "play_music_ui.h"
#include "play_music_screens.h"
#ifdef __cplusplus
namespace f_app_play_music
{
    void play_music_ui_init()
    {
        create_screens();
        lv_obj_scroll_to_y(objects.main, 0, LV_ANIM_OFF);
        lv_screen_load(objects.main);
    }
    void ui_tick()
    {
    }
}
#endif
