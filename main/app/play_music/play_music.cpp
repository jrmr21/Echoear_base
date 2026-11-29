#include "play_music.h"
#ifdef __cplusplus

void start_play_music()
{
    f_app_play_music::play_music_ui_init();
}
namespace f_app_play_music
{
    void get_app_declaration(app_description_t *app)
    {
        static char name[] = "play_music";
        if (!app)
        {
            return;
        }
        app->name = name;
        app->function_start = start_play_music;
        app->function_return = nullptr;
    }
}
#endif
