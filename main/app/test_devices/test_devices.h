#ifndef TEST_DEVICES_H_
#define TEST_DEVICES_H_
#include "src/test_devices_labels.h"
#include "ui_manager/app_type.h"
#include "ui/test_devices_ui.h"
#include "ui/test_devices_actions.h"
#ifdef __cplusplus
void start_test_devices();
namespace f_app_test_devices
{
    void get_app_declaration(app_description_t *app);
}
#endif
#endif
