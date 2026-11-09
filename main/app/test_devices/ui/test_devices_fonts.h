#ifndef TEST_DEVICES_LVGL_UI_FONTS_H
#define TEST_DEVICES_LVGL_UI_FONTS_H

#include "lvgl.h"

namespace f_app_test_devices
{

#ifndef EXT_FONT_DESC_T
#define EXT_FONT_DESC_T
    typedef struct _ext_font_desc_t
    {
        const char *name;
        const void *font_ptr;
    } ext_font_desc_t;
#endif

    extern ext_font_desc_t fonts[];

}

#endif /*EEZ_LVGL_UI_FONTS_H*/
