#ifndef MANAGER_LVGL_UI_IMAGES_H
#define MANAGER_LVGL_UI_IMAGES_H

#include "lvgl.h"

namespace manager_ui{

#ifndef EXT_IMG_DESC_T
#define EXT_IMG_DESC_T

typedef struct _ext_img_desc_t {
    const char *name;
    const lv_img_dsc_t *img_dsc;
} ext_img_desc_t;
#endif

extern const ext_img_desc_t images[1];

}

#endif /*EEZ_LVGL_UI_IMAGES_H*/