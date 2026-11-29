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
    
    while (1)
    {
        
        //ESP_LOGI(TASK_NAME_DEMO, "task#%d is running on core#%d", task_id, core_id);

    
        lv_mem_monitor_t mem;

        /*
        if (bsp_display_lock(100)) 
        {
            lv_mem_monitor(&mem);
            bsp_display_unlock();

            ESP_LOGI("LVGL_MEM",
                     "Total=%u | Libre=%u | Plus grand bloc=%u",
                     (unsigned)mem.total_size,
                     (unsigned)mem.free_size,
                     (unsigned)mem.free_biggest_size);
        }*/

        vTaskDelay(pdMS_TO_TICKS(1000));
    }

    vTaskDelete(NULL);
}
/* ------------------------------------------*/