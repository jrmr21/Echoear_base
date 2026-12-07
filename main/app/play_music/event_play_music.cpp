#include "ui/play_music_actions.h"
#include "esp_log.h"
#include <stdint.h>
#include "drivers/audio/D_speaker.h"

extern "C" void action_play_music(lv_event_t *e)
{
    if (lv_event_get_code(e) != LV_EVENT_CLICKED)
    {
        return;
    }

    QueueHandle_t *music_queue = get_music_queue();
    const uint8_t *track = static_cast<const uint8_t *>(lv_event_get_user_data(e));
    
    if (music_queue != NULL)
    {
        if (xQueueSend(*music_queue, track, 0) != pdTRUE)
        {
            ESP_LOGW("APP MUSIC", "Queue pleine");
        }
    }
}
