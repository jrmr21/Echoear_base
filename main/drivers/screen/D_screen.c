#include "D_screen.h"

extern memory_setting_t memory_setting;

esp_err_t init_screen_lvgl()
{
    esp_err_t ret = ESP_OK;

    ret = bsp_feature_enable(BSP_FEATURE_LCD, true);

    /* Le BSP initialise le LCD, le tactile et le port LVGL. */

    // lgvl config
    bsp_display_cfg_t cfg = {
        .lvgl_port_cfg = ESP_LVGL_PORT_INIT_CONFIG(),
        .buffer_size = BSP_LCD_H_RES * CONFIG_BSP_LCD_DRAW_BUF_HEIGHT,
#if CONFIG_BSP_LCD_DRAW_BUF_DOUBLE
        .double_buffer = 1,
#else
        .double_buffer = 0,
#endif
        .flags = {
            .buff_dma = true,
            .buff_spiram = false,
            .sw_rotate = false,
        }
    };
    cfg.lvgl_port_cfg.task_affinity = CORE0;
    lv_display_t *display = bsp_display_start_with_config(&cfg);
    
    
    if (display == NULL) {
        ESP_LOGE(SCREEN_DRIVER_FLAG, "Initialisation ecran/tactile/LVGL impossible");
        abort();
    }
    if (!bsp_display_lock(0)) {
        ESP_LOGE(SCREEN_DRIVER_FLAG, "Verrou LVGL indisponible");
        abort();
    }

        // set brightness
    ret = set_brightness_level(40);//bsp_display_brightness_set(get_brightness_level());

    return (ret);
}

uint8_t get_brightness_level()
{
    return (memory_setting.screen_brightness);
}

esp_err_t set_brightness_level(uint8_t in)
{
    esp_err_t ret = ESP_OK;

    memory_setting.screen_brightness = in;
    ret = bsp_display_brightness_set(in);

    return (ret);
}