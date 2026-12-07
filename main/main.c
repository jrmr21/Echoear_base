#include "task/header_all_task.h"
#include "ui_manager/ui_manager.h"

#include "drivers/screen/D_screen.h"
#include "drivers/sd_card/D_sdcard.h"
#include "drivers/audio/D_speaker.h"
#include "drivers/ble/ble.h"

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

    nvs_flash_init();  // Si NVS n'est pas déjà initialisée.

    ret = init_driver_ble();
    if (ret != ESP_OK)
    {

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

    play_audio("/sounds/surprise.wav");

    uint64_t l_filter    = 112222;
    ble_scan_filter(15, &l_filter);

    while (1)
    {
        //ESP_LOGI("Task Origin","running");
        vTaskDelay(pdMS_TO_TICKS(1000));    // delay to let tasks finish the last loop
    }
}
