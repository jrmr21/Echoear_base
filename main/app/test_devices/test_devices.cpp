#include "test_devices.h"

void start_test_devices()
{
    f_app_test_devices::test_devices_ui_init();
}

namespace f_app_test_devices
{
    void get_app_declaration(app_description_t *app)
    {
        if (!app)
        {
            return;
        }

        app->name = "test_devices";
        app->function_start = &start_test_devices;
        app->function_return = nullptr;
    }
}
