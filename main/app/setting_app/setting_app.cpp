#include "setting_app.h"


#include "drivers/memory_settings.h"
#include "drivers/screen/D_screen.h"
#include "drivers/sd_card/D_sdcard.h"
#include "drivers/audio/D_speaker.h"


void start_setting_app()
{
    f_app_setting::settings_ui_init();
}

namespace f_app_setting
{
    void get_app_declaration(app_description_t* MyApp)
    {

        MyApp->name             = (char*)"Settings";
        MyApp->function_start   = &start_setting_app;
        MyApp->function_return    = nullptr;
    }
}

char* get_var_var_version()
{
    static char version[4] = "   ";

    if (memory_setting.soft_version < 100)
        snprintf(version, sizeof(version), "%d", memory_setting.soft_version);
    else
        memcpy(version, "ERR", 4); // copie aussi le '\0'
    return (version);
}

void set_var_var_version(uint8_t value)
{

}

uint8_t get_var_var_screen_power()
{
    return (get_brightness_level());
}

void set_var_var_screen_power(uint8_t value)
{
    set_brightness_level(value);
}

char* get_var_var_sdcard_status()
{
    if (get_status_sdcard())
        return ("True\0");
    else
        return ("False\0");
}

char* get_var_var_hotspot_status()
{
    if (memory_setting.hostspot_status)
        return ("True");
    else
        return ("False");
}

char* get_var_var_local_ipadress()
{
    return ("null");
}

void set_var_var_hotspot_status(bool value)
{

}

uint8_t get_var_var_volume()
{
    return (memory_setting.volume);
}

void set_var_var_volume(uint8_t value)
{
    memory_setting.volume = value;
    set_audio_level(value);
}

uint8_t get_var_var_status_battery()
{
    return (memory_setting.battery_level);
}

char* get_var_txt_status_battery()
{
    static char status_battery[4] = "   ";

        // copy int to char
    snprintf(status_battery, sizeof(status_battery), "%d", memory_setting.battery_level);

    return (status_battery);
}

void set_var_var_status_battery(uint8_t value)
{

}