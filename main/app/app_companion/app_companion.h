#ifndef APP_COMPANION_H
#define APP_COMPANION_H
#include "ui_manager/app_type.h"
#include "ui/app_companion_ui.h"

#ifdef __cplusplus
namespace f_app_companion
{
    void get_app_declaration(app_description_t *app);
}
#endif

#ifdef __cplusplus
void start_app_companion();
#endif
#endif
