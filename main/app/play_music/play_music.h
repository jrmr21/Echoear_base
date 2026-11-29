#ifndef PLAY_MUSIC_H_
#define PLAY_MUSIC_H_
    #include "ui_manager/app_type.h"
    #include "ui/play_music_ui.h"
#ifdef __cplusplus

void start_play_music();

namespace f_app_play_music
{
    void get_app_declaration(app_description_t *app);
}

#endif
#endif
