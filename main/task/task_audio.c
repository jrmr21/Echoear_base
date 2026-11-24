#include "header_all_task.h"

#include    "lvgl.h"
#include    "drivers/audio/D_speaker.h"


/* ----------       task demo      ----------*/
uint8_t create_task_speaker()
{
    int task_id = TASK_ID_SPEAKER;

    return (
        xTaskCreatePinnedToCore(task_speaker, "interface_task_speaker", 2048, (void*)task_id, TASK_PRIO_MEDIUM, NULL, CORE1)
    );
}

static void task_speaker(void *arg)
{
    // convert arg pointer from void type to int type then dereference it
    uint8_t task_id = (int)arg;

    //esp_codec_dev_handle_t* local_handle;
    //local_handle = get_speaker_handle();


    while (1)
    {
        
        ESP_LOGI(TASK_NAME_SPAKER, "task audio running ");


        vTaskDelay(pdMS_TO_TICKS(5000));
    }

    vTaskDelete(NULL);
}
/* ------------------------------------------*/