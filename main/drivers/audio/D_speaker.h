#ifndef D_SPEAKER_H_
#define D_SPEAKER_H_

#include "esp_err.h"
#include "esp_check.h"
#include "esp_codec_dev_defaults.h"
#include "bsp/esp_vocat.h"

#include "header_all_task.h"
#include "drivers/sd_card/D_sdcard.h"
#include "../../define_header.h"


#define WAV_START_BIT_FREQ  24 // size 4 bytes
#define DRIVER_AUDIO_TAG    "AUDIO DRIVER"


#ifdef __cplusplus
extern "C" {
#endif

esp_err_t   init_speaker();      // init speaker
esp_err_t   init_micro();       // init micro
esp_err_t   get_wave_header(const char* path, esp_codec_dev_sample_info_t *in);

esp_codec_dev_handle_t* get_speaker_handle();

esp_err_t       play_audio(const char* path);
QueueHandle_t   *get_music_queue();
esp_err_t       set_audio_level(uint8_t in);

#ifdef __cplusplus
}
#endif

#endif