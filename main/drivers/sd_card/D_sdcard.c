#include "D_sdcard.h"
#include "memory_settings.h"
#include "sdmmc_cmd.h"
#include "esp_log.h"



extern memory_setting_t memory_setting;

static FILE             *fw         = NULL;
static sdmmc_card_t     *sdcard     = NULL;
static bsp_sdcard_cfg_t cfg         = {0};


esp_err_t init_sdcard()
{
    esp_err_t err;
    err = bsp_sdcard_sdmmc_mount(&cfg);

#ifdef DEBUG_DRIVERS
    if (err != ESP_OK) {
        ESP_LOGE(DSCARD_DRIVER_FLAG, "Failed to mount the SD card");
    }
    else
        ESP_LOGI(DSCARD_DRIVER_FLAG, "SUCCES to mount the SD card");
#endif

    if (err == ESP_OK)
    {
        sdcard = bsp_sdcard_get_handle();
        set_status_sdcard(true);

        sdmmc_card_print_info(stdout, sdcard);
        //ESP_LOGI(DSCARD_DRIVER_FLAG, "size ->%d", sdcard->is_mem );
        //  sdcard->cid.name
    }
    else
    {
        set_status_sdcard(false);
        sdcard = NULL;
    }

    return err;
}

esp_err_t deinit_sdcard()
{
    esp_err_t err;
    err = bsp_sdcard_unmount();

#ifdef DEBUG_DRIVERS
    if (err != ESP_OK) {
        ESP_LOGE(DSCARD_DRIVER_FLAG, "Failed to unmount the SD card");
    }
    else
        ESP_LOGI(DSCARD_DRIVER_FLAG, "SUCCES to unmount the SD card");
#endif

    if (err == ESP_OK)
    {
        set_status_sdcard(false);
        sdcard = NULL;
    }

    return err;
}

uint32_t get_size_file(char* path)
{
    struct stat fileStat;
    char local_path[MAX_CHAR_PATH] = BSP_SD_MOUNT_POINT;
    
    strcat(local_path, path);

    // Récupération des infos du fichier
    if (stat(local_path, &fileStat) < 0) {
        //perror("Erreur lors de l'appel stat");
        return 1;
    }

    //printf("Informations pour : %s\n", local_path);
    //printf("Taille du fichier : %ld octets\n", fileStat.st_size);

    return (fileStat.st_size);
}

void set_status_sdcard(bool in)
{
    memory_setting.sdcard_status = in;
}

bool get_status_sdcard(void)
{
    return (memory_setting.sdcard_status);   
}


esp_err_t write_sd_card(char* path, char *in)
{
    char local_path[MAX_CHAR_PATH] = BSP_SD_MOUNT_POINT;
    strcat(local_path, path);

    // Write SD card specific info to the test.txt file
    fw = fopen(local_path, "w");

    if (fw == NULL)
        return ESP_FAIL;

    fprintf(fw, "%s", in);
    
    if (fclose(fw) == EOF) 
        return ESP_FAIL;    
    
    fw = NULL;
    return (ESP_OK);    
}


esp_err_t read_sd_card(char* path, sdcard_buff_t *buff)
{
    char local_path[MAX_CHAR_PATH] =   BSP_SD_MOUNT_POINT;
    strcat(local_path, path);

    // Read SD card specific info from the test.txt file
    fw = fopen(local_path, "r");
    if (fw == NULL) 
        return (ESP_FAIL);


    fgets(buff->content, buff->lenght, fw);
    if (fclose(fw) == EOF) 
        return (ESP_FAIL);
    

    fw = NULL;
    return (ESP_OK);
}

esp_err_t read_cursor_sd_card(char* path, sdcard_buff_t *buff, uint32_t start_char)
{
    char local_path[MAX_CHAR_PATH] =   BSP_SD_MOUNT_POINT;
    strcat(local_path, path);

    // Read SD card specific info from the test.txt file
    fw = fopen(local_path, "r");
    if (fw == NULL) 
        return (ESP_FAIL);


    if (fseek(fw, start_char, SEEK_SET) == 0)
        fgets(buff->content, buff->lenght, fw);

    if (fclose(fw) == EOF) 
        return (ESP_FAIL);
    
    fw = NULL;
    return (ESP_OK);
}

