#ifndef TEST_DEVICES_LVGL_UI_IMAGES_H
#define TEST_DEVICES_LVGL_UI_IMAGES_H

#include "lvgl.h"

namespace f_app_test_devices
{

#ifndef EXT_IMG_DESC_T
#define EXT_IMG_DESC_T
    typedef struct _ext_img_desc_t
    {
        const char *name;
        const lv_image_dsc_t *img_dsc;
    } ext_img_desc_t;
#endif

    extern const ext_img_desc_t images[1];

}

#endif /*EEZ_LVGL_UI_IMAGES_H*/
