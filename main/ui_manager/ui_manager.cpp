#include "ui_manager.h"

static app_description_t list_app[NUMBER_OF_APP];

// LV_PCT(11) == 11% en dimension

void start_ui_manager(void)
{
    //local_manager_init();
    manager_ui::manager_ui_init();
}

    // prepare all app register
void init_local_manager()
{ 
    f_app_setting::get_app_declaration(&list_app[0]);
    f_app_test_devices::get_app_declaration(&list_app[1]);
    f_app_companion::get_app_declaration(&list_app[2]);
    f_app_play_music::get_app_declaration(&list_app[3]);
}

void create_start_btn_app(lv_obj_t *parent_obj )
{

    for (uint8_t i = 0; i < NUMBER_OF_APP; i++)
    {

        lv_obj_t *obj = lv_button_create(parent_obj);
        manager_ui::objects.template_btn = obj;
        lv_obj_set_pos(obj, LV_PCT(POSITION_LEFT + (i * POSITION_SPACE) ), LV_PCT(POSITION_TOP));
        lv_obj_set_size(obj, LV_PCT(SIZE_WIDTH), LV_PCT(SIZE_HEIGHT));
        lv_obj_add_event_cb(obj, action_start_app, LV_EVENT_RELEASED, (void *)i);
        {
            lv_obj_t *parent_obj = obj;
            {
                lv_obj_t *obj = lv_label_create(parent_obj);
                lv_obj_set_pos(obj, 0, 0);
                lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
                lv_obj_set_style_align(obj, LV_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
                lv_label_set_text(obj, list_app[i].name);
            }
        }
    }
}

void run_app_start(uint8_t id)
{
    if (id <= NUMBER_OF_APP)
        list_app[id].function_start();
    
    //return (0); // error
}