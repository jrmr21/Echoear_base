#ifndef D_SD_CARD_H_
#define D_SD_CARD_H_

#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>

//#include "esp_spiffs.h"
#include "esp_vfs_fat.h"
#include "bsp/esp_vocat.h"

/*

    differents path -> /sounds, /img

*/

#define MAX_CHAR_PATH        64
#define DSCARD_DRIVER_FLAG   "SDCARD DRIVER"
//#define DEBUG_DRIVERS


#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    char*       content;
    uint32_t    lenght;

}sdcard_buff_t;


esp_err_t init_sdcard ();
esp_err_t deinit_sdcard ();

void set_status_sdcard(bool in);
bool get_status_sdcard(void);

uint32_t get_size_file(char* path);

esp_err_t write_sd_card(char* path, char *in);
esp_err_t read_sd_card(char* path, sdcard_buff_t *buff);
esp_err_t read_cursor_sd_card(char* path, sdcard_buff_t *buff, uint32_t start_char);

#ifdef __cplusplus
}
#endif

#endif