#include "header_all_task.h"

#include "lvgl.h"
#include "bsp/esp_vocat.h"


/* ----------       task demo      ----------*/
uint8_t create_task_demo()
{
    int task_id = TASK_ID_DEMO;

    return (
        xTaskCreatePinnedToCore(task_demo, "interface_task_demo", 2048, (void*)task_id, TASK_PRIO_MEDIUM, NULL, CORE1)
    );
}

static void task_demo(void *arg)
{
    // convert arg pointer from void type to int type then dereference it
    uint8_t task_id = (int)arg;
    uint8_t core_id = esp_cpu_get_core_id();

    ESP_LOGI(TASK_NAME_DEMO, "task %d create", task_id);
    
#ifdef DEBUG_SHOW_RAM
    uint32_t interne, psram;
#endif

    while (1)
    {

#ifdef DEBUG_SHOW_RAM_LVG
        lv_mem_monitor_t mem;

        if (bsp_display_lock(100)) 
        {
            lv_mem_monitor(&mem);
            bsp_display_unlock();

            ESP_LOGI("LVGL_MEM", "- -");
            ESP_LOGI("LVGL_MEM",
                     "          Total=%u | Libre=%u | Plus grand bloc=%u",
                     (unsigned)mem.total_size,
                     (unsigned)mem.free_size,
                     (unsigned)mem.free_biggest_size);
            ESP_LOGI("LVGL_MEM", "- -");
        }

        ESP_LOGI(TASK_NAME_DEMO, "task#%d is running on core#%d", task_id, core_id);
#endif

#ifdef DEBUG_SHOW_RAM
        interne = MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT;
        psram = MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT;

        ESP_LOGI("ESP_MEM", "- -");
        ESP_LOGI("ESP_MEM",
                     "          RAM free=%zu | PSRAM free=%zu | Plus grand bloc=%zu",
                     heap_caps_get_free_size(interne),
                     heap_caps_get_free_size(psram),
                     heap_caps_get_largest_free_block(interne));
        ESP_LOGI("ESP_MEM", "- -");


#endif
        vTaskDelay(pdMS_TO_TICKS(2500));
    }

    vTaskDelete(NULL);
}
/* ------------------------------------------*/