#include <stdint.h>
#include <stdlib.h>


#include "freertos/FreeRTOS.h"
#include "esp_log.h"

#include "bsp/esp_vocat.h"
#include "esp_err.h"
#include "esp_log.h"
#include "lvgl.h"


#define CORE0       0
#define CORE1       1

#define TASK_PRIO_3         3
#define TASK_PRIO_2         2



#if LVGL_VERSION_MAJOR != 9 || LVGL_VERSION_MINOR != 4
#error "Cet exemple exige LVGL 9.4"
#endif

static bool coucou;

static void on_click(lv_event_t *event)
{
    lv_obj_t *message = lv_event_get_user_data(event);
    coucou = !coucou;
    lv_label_set_text(message, coucou ? "coucou" : "salut");
}

static void create_ui(lv_display_t *display)
{
    lv_obj_t *screen = lv_display_get_screen_active(display);
    lv_obj_set_style_bg_color(screen, lv_color_hex(0x172336), 0);
    lv_obj_set_style_text_color(screen, lv_color_white(), 0);
    lv_obj_remove_flag(screen, LV_OBJ_FLAG_SCROLLABLE);

    lv_obj_t *message = lv_label_create(screen);
    lv_label_set_text(message, "salut");
    lv_obj_align(message, LV_ALIGN_CENTER, 0, -45);

    lv_obj_t *button = lv_button_create(screen);
    lv_obj_set_size(button, 180, 64);
    lv_obj_align(button, LV_ALIGN_CENTER, 0, 40);
    lv_obj_add_event_cb(button, on_click, LV_EVENT_CLICKED, message);

    lv_obj_t *caption = lv_label_create(button);
    lv_label_set_text(caption, "Appuie ici");
    lv_obj_center(caption);
}


static void task_wifi(void *arg)
{
    // convert arg pointer from void type to int type then dereference it
    int task_id = (int)arg;
    ESP_LOGI("Task Wifi", "task %d create", task_id);
    
    
   
    while (1)
    {
        int core_id = esp_cpu_get_core_id();
        ESP_LOGI("Task Wifi", "task#%d is running on core#%d", task_id, core_id);

        vTaskDelay(pdMS_TO_TICKS(5000));
    }

    vTaskDelete(NULL);
}

void app_main(void)
{
    ESP_ERROR_CHECK(bsp_feature_enable(BSP_FEATURE_LCD, true));

    /* Le BSP initialise le LCD, le tactile et le port LVGL. */
    lv_display_t *display = bsp_display_start();
    if (display == NULL) {
        ESP_LOGE("EchoEarCompanion", "Initialisation ecran/tactile/LVGL impossible");
        abort();
    }
    if (!bsp_display_lock(0)) {
        ESP_LOGE("EchoEarCompanion", "Verrou LVGL indisponible");
        abort();
    }
    create_ui(display);
    bsp_display_unlock();
    ESP_ERROR_CHECK(bsp_display_brightness_set(75));


    // pin 2 tasks on same core and observe in-turn execution,
    // and pin another task on the other core to observe "simultaneous" execution
    int task_id2 = 2;
    xTaskCreatePinnedToCore(task_wifi, "interface_task_core1", 4096, (void*)task_id2, TASK_PRIO_3, NULL, CORE1);


    while (1)
    {
        ESP_LOGI("Task Main","running");
        vTaskDelay(pdMS_TO_TICKS(5000));    // delay to let tasks finish the last loop
    }
}
