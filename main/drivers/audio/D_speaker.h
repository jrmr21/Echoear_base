#ifndef D_SPEAKER_H_
#define D_SPEAKER_H_

#include "esp_err.h"
#include "esp_check.h"
#include "esp_codec_dev_defaults.h"
#include "bsp/esp_vocat.h"
#include "header_all_task.h"

#ifdef __cplusplus
extern "C" {
#endif

esp_err_t   init_speaker();      // init speaker
esp_err_t   init_micro();       // init micro

esp_codec_dev_handle_t* get_speaker_handle();

void    test_play_audio();

#ifdef __cplusplus
}
#endif

#endif