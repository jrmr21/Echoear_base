#include "D_speaker.h"

static esp_codec_dev_handle_t speaker_handle;
//update_index_file("/sounds");

esp_err_t init_speaker()
{
    speaker_handle = bsp_audio_codec_speaker_init();
    esp_codec_dev_set_out_vol(speaker_handle, 40);

    create_task_speaker();

    return (ESP_OK);
}

esp_err_t init_micro()
{
    bsp_audio_codec_microphone_init();

    return (ESP_OK);
}

esp_codec_dev_handle_t* get_speaker_handle()
{
    return (&speaker_handle);
}

void    test_play_audio()
{
    const char *path = BSP_SD_MOUNT_POINT "/sounds/music.wav";
    FILE *file = fopen(path, "rb");
    if (file == NULL) {
        ESP_LOGE("test audio", "Impossible d'ouvrir %s", path);
        bsp_sdcard_unmount();
        return;
    }

    esp_codec_dev_sample_info_t format = {
        .sample_rate = 48000,
        .channel = 1,
        .bits_per_sample = 16,
    };

    int16_t samples[512];
    size_t count;


    int result = esp_codec_dev_open(speaker_handle, &format);
    if (result == ESP_CODEC_DEV_OK) 
    {

        printf("\nplay sound !!\n");

        int16_t samples[512];
        size_t count;

        while (result == ESP_CODEC_DEV_OK &&
               (count = fread(samples, sizeof(samples[0]), 512, file)) > 0) {
            result = esp_codec_dev_write(
                speaker_handle, samples, (int)(count * sizeof(samples[0])));
        }

        if (ferror(file)) {
            ESP_LOGE("test audio", "Erreur de lecture de %s", path);
        }

        esp_codec_dev_close(speaker_handle);
        fclose(file);
    }
}