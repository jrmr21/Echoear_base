#ifndef UI_MANAGER_H_
#define UI_MANAGER_H_

#include "app_declaration.h"
#include "app_type.h"
#include "ui/manager_screens.hpp"
#include "ui/manager_ui.hpp"
#include "ui/manager_actions.h"


#define NUMBER_OF_APP 3


// ---- set btn app ui position ----
#define POSITION_LEFT   10
#define POSITION_TOP    32

#define SIZE_WIDTH      30
#define SIZE_HEIGHT     30

#define POSITION_SPACE  48
// ---------------------------------


#ifdef __cplusplus
extern "C" {            //  extern function C to be call
#endif
    // code C here
    void start_ui_manager(void);
        // prepare all app register
    void init_local_manager();

    void action_return_call(lv_event_t * e);
#ifdef __cplusplus
}
#endif

#ifdef __cplusplus

#endif


void set_app_register(app_description_t my_app);

    // UI custom item
void create_start_btn_app(lv_obj_t *parent_obj);

    // event actions
void action_start_app(lv_event_t * e);
void run_app_start(uint8_t id);

#endif