#include "D_speaker.h"
#include "memory_settings.h"

static esp_codec_dev_handle_t speaker_handle;
static QueueHandle_t music_queue;

//update_index_file("/sounds");

esp_err_t init_speaker()
{
    speaker_handle = bsp_audio_codec_speaker_init();
    set_audio_level(memory_setting.volume);

    music_queue = xQueueCreate(1, sizeof(uint8_t));
    if (music_queue == NULL)
    {
#ifdef DEBUG_AUDIO_DRIVER
        ESP_LOGE(DRIVER_AUDIO_TAG, "Creation queue impossible");
#endif
    }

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

esp_err_t get_wave_header(const char* path, esp_codec_dev_sample_info_t *in)
{
    char            head_wav[57];   // header wav
    uint32_t        freq = 0;
    sdcard_buff_t   buff;

    buff.content    = head_wav;
    buff.lenght     = 56;
    
    read_sd_card(path, &buff);
    
        // get freq
    for (int i =0; i < 4; i++)
        freq |= buff.content[WAV_START_BIT_FREQ+i] << (8 * i);
    
    in->channel             = 1; // we just have one speaker
    in->sample_rate         = freq;
    in->bits_per_sample     = (buff.content[35] << 8) | buff.content[34];

#ifdef DEBUG_AUDIO_DRIVER
    ESP_LOGI(DRIVER_AUDIO_TAG," bit %d \n", in->bits_per_sample);
#endif
        
    if (in->bits_per_sample == 0) // value (possible 8, 12, 16)
        return (ESP_FAIL);

    return (ESP_OK);
}


esp_err_t   play_audio(const char* path)
{
    char new_path[MAX_CHAR_PATH] = BSP_SD_MOUNT_POINT;
    strcat(new_path, path);

    esp_codec_dev_sample_info_t format;
    int16_t                     samples[512];
    size_t                      count;

        // get wav header
    if (get_wave_header(path, &format) != ESP_OK)
        return (ESP_FAIL);    

    FILE *file = fopen(new_path, "rb");
    if (file == NULL) 
    {
#ifdef DEBUG_AUDIO_DRIVER
        ESP_LOGE(DRIVER_AUDIO_TAG, "Impossible d'ouvrir %s", new_path);
#endif
        return (ESP_FAIL);
    }

    int result = esp_codec_dev_open(speaker_handle, &format);
    if (result == ESP_CODEC_DEV_OK) 
    {
#ifdef DEBUG_AUDIO_DRIVER
        ESP_LOGI(DRIVER_AUDIO_TAG, "Lecture audio");
#endif

        int16_t samples[512];
        size_t count;

        while (result == ESP_CODEC_DEV_OK &&
               (count = fread(samples, sizeof(samples[0]), 512, file)) > 0) {
            result = esp_codec_dev_write(
                speaker_handle, samples, (int)(count * sizeof(samples[0])));
        }

        if (ferror(file))
        {
#ifdef DEBUG_AUDIO_DRIVER
            ESP_LOGE(DRIVER_AUDIO_TAG, "Erreur de lecture de %s", path);
#endif
        }

        esp_codec_dev_close(speaker_handle);
        
    }
    else
        return (ESP_FAIL);


    fclose(file);
    return (ESP_OK);
}

QueueHandle_t *get_music_queue()
{
    return (&music_queue);
}

esp_err_t set_audio_level(uint8_t in)
{
    esp_err_t ret = ESP_OK;

    memory_setting.volume = in;
    ret = esp_codec_dev_set_out_vol(speaker_handle, in);

    return (ret);
}