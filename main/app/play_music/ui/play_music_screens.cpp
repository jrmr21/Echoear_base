#include "play_music_screens.h"
#include "play_music_actions.h"
#include <stdint.h>

#include "drivers/audio/D_speaker.h"
#include "drivers/sd_card/D_sdcard.h"

#define SCAN_PATH "/sounds"

#ifdef __cplusplus
namespace f_app_play_music
{
    objects_t objects = {};
    // Stockage permanent : les callbacks gardent des pointeurs vers ces ID.
    static uint8_t track_ids[MUSIC_BUTTON_COUNT];

    void create_screens()
    {
        if (objects.main)
        {
            return;
        }
        objects = {};
        objects.main = lv_obj_create(nullptr);
        lv_obj_null_on_delete(&objects.main);
        lv_obj_set_size(objects.main, 360, 360);
        lv_obj_set_style_pad_all(objects.main, 0, 0);
        lv_obj_set_style_bg_color(objects.main, lv_color_hex(0x101820), 0);
        lv_obj_set_style_text_color(objects.main, lv_color_hex(0xFFFFFF), 0);
        lv_obj_add_flag(objects.main, LV_OBJ_FLAG_SCROLLABLE);
        lv_obj_set_scroll_dir(objects.main, LV_DIR_VER);
        lv_obj_set_scrollbar_mode(objects.main, LV_SCROLLBAR_MODE_AUTO);

        lv_obj_t *title = lv_label_create(objects.main);
        lv_label_set_text(title, "play_music");
        lv_obj_align(title, LV_ALIGN_TOP_MID, 0, 30);

        // La liste seule defile : ses enfants ne peuvent pas couvrir RETURN.
        objects.music_list = lv_obj_create(objects.main);
        lv_obj_remove_style_all(objects.music_list);
        lv_obj_set_pos(objects.music_list, 56, 70);
        lv_obj_set_size(objects.music_list, 248, 270);
        lv_obj_set_style_pad_top(objects.music_list, 4, 0);
        lv_obj_set_style_pad_bottom(objects.music_list, 12, 0);
        lv_obj_set_style_pad_row(objects.music_list, 10, 0);
        lv_obj_set_flex_flow(objects.music_list, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_flex_align(objects.music_list, LV_FLEX_ALIGN_START,
                             LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
        lv_obj_add_flag(objects.music_list, LV_OBJ_FLAG_SCROLLABLE);
        lv_obj_remove_flag(objects.music_list, LV_OBJ_FLAG_SCROLL_CHAIN_VER);
        lv_obj_set_scroll_dir(objects.music_list, LV_DIR_VER);
        lv_obj_set_scrollbar_mode(objects.music_list, LV_SCROLLBAR_MODE_AUTO);


        // Cinq boutons : musci_1, musci_2, ... musci_5.
        update_index_file(SCAN_PATH);
        for (uint8_t i = 0; i < get_size_index_file(); i++)
        {
            char name[128];
            

            track_ids[i] = i + 1;
            lv_obj_t *button = lv_button_create(objects.music_list);
            objects.music_buttons[i] = button;
            lv_obj_set_size(button, 216, 42);
            lv_obj_set_style_radius(button, 12, 0);
            lv_obj_set_style_bg_color(button, lv_color_hex(0x276C98), 0);
            lv_obj_set_style_bg_color(button, lv_color_hex(0x174563), LV_STATE_PRESSED);
            lv_obj_set_style_text_color(button, lv_color_hex(0xFFFFFF), 0);
            lv_obj_add_event_cb(button, action_play_music, LV_EVENT_CLICKED, &track_ids[i]);


                // name btn
            lv_obj_t *label = lv_label_create(button);
            get_name_index_file(i, name);
            lv_label_set_text_fmt(label, "%s", name);
            lv_obj_center(label);
        }

        // Bouton identique au template test_devices : pleine largeur, y = 360.
        objects.return_button = lv_button_create(objects.main);
        lv_obj_set_pos(objects.return_button, 0, 360);
        lv_obj_set_size(objects.return_button, 360, 47);
        lv_obj_set_style_bg_color(objects.return_button, lv_color_hex(0xD05C6D), 0);
        lv_obj_add_event_cb(objects.return_button, action_return_call,
                            LV_EVENT_RELEASED, nullptr);
        lv_obj_t *label = lv_label_create(objects.return_button);
        lv_label_set_text(label, "RETURN");
        lv_obj_center(label);
    }
}
#endif
