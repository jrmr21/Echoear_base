#include "header_all_task.h"

#include    "lvgl.h"
#include    "drivers/audio/D_speaker.h"

/* ----------       task demo      ----------*/
uint8_t create_task_speaker()
{
    int task_id = TASK_ID_SPEAKER;

    return (
        xTaskCreatePinnedToCore(task_speaker, "interface_task_speaker", 5012, (void*)task_id, TASK_PRIO_MEDIUM, NULL, CORE1)
    );
}

static void task_speaker(void *arg)
{
    // convert arg pointer from void type to int type then dereference it
    //uint8_t task_id = (int)arg;
    uint8_t play_id;
    QueueHandle_t *music_queue = get_music_queue();
    //esp_codec_dev_handle_t* local_handle;
    //local_handle = get_speaker_handle();


    while (1)
    {
#ifdef DEBUG_AUDIO_DRIVER
        ESP_LOGI(TASK_NAME_SPAKER, "task audio running ");
#endif

        if (xQueueReceive(*music_queue, &play_id, portMAX_DELAY) == pdTRUE)
        {
#ifdef DEBUG_AUDIO_DRIVER
            ESP_LOGI(DRIVER_AUDIO_TAG, "Piste recue : %d", play_id);
#endif
            char sound[128] = "/sounds/";
            get_name_index_file(play_id, &sound[8]);
            play_audio(sound);
        }
        vTaskDelay(pdMS_TO_TICKS(200));
    }

    vTaskDelete(NULL);
}
/* ------------------------------------------*/