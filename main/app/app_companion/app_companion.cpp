#include "app_companion.h"
void start_app_companion()
{
    f_app_companion::app_companion_ui_init();
}

#ifdef __cplusplus
namespace f_app_companion
{
    void get_app_declaration(app_description_t *app)
    {
        static char name[] = "app_companion";
        if (!app) return;
        app->name = name;
        app->function_start = start_app_companion;
        app->function_return = nullptr;
    }
}

#endif
