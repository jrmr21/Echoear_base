#include "task/header_all_task.h"
#include "ui_manager/ui_manager.h"

#include "drivers/screen/D_screen.h"
#include "drivers/sd_card/D_sdcard.h"
#include "drivers/audio/D_speaker.h"


void app_main(void)
{
    esp_err_t ret = ESP_OK;

        /* ------ Drivers test Here (go to create error app) -------- */
    ret = init_sdcard();
    if (ret != ESP_OK)
    {
        // error sdcard
    }
    
    ret = init_screen_lvgl();
    if (ret != ESP_OK)
    {
        // error screen
    }

    ret = init_speaker();
    if (ret != ESP_OK)
    {
        // error audio
    }


    if (ret ==ESP_OK)
    {
        /*      run task here   */
        create_task_demo();
        /* ------------------- */

            // run ui manager OS
        init_local_manager();   // load application in manager
        start_ui_manager();
        bsp_display_unlock();
    }

/*
    const uint32_t interne = MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT;
    const uint32_t psram = MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT;

    printf("RAM interne : %zu octets libres, plus gros bloc %zu\n",
       heap_caps_get_free_size(interne),
       heap_caps_get_largest_free_block(interne));
    printf("PSRAM : %zu octets libres\n", heap_caps_get_free_size(psram));
*/

    play_audio("/sounds/surprise.wav");

    while (1)
    {
        //ESP_LOGI("Task Origin","running");
        vTaskDelay(pdMS_TO_TICKS(1000));    // delay to let tasks finish the last loop
    }
}
