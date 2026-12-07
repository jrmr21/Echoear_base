#include "ble.h"


extern struct ble_hs_cfg ble_hs_cfg;

static SemaphoreHandle_t mutex_ble_devices_list;

static const ble_uuid128_t service_uuid =
    BLE_UUID128_INIT(SENSOR_SERVICE_UUID_BYTES);

static const ble_uuid128_t char_uuid =
    BLE_UUID128_INIT(SENSOR_CHAR_UUID_BYTES);



static int subscribe_callback(uint16_t conn_handle,
                         const struct ble_gatt_error *error,
                         struct ble_gatt_attr *attr, void *arg)
{
    if (error->status == 0) 
        ESP_LOGI(TAG_BLE, "Notifications activées, connexion=%u", (unsigned)conn_handle);
    else 
        ESP_LOGE(TAG_BLE, "Abonnement refusé : %d", error->status);

    return 0;
}

    // scan all services and char in ble device, and activate notify and connect with callback func
static void on_gatt_discovered(const struct peer *peer, int status, void *arg)
{
    if (status != 0 || peer == NULL) 
    {
        ESP_LOGE(TAG_BLE, "Découverte GATT échouée : %d", status);
        return;
    }

        // scan service et char define in ble.h
    const struct peer_chr *chr = peer_chr_find_uuid(peer, &service_uuid.u, &char_uuid.u);

    if (chr == NULL) 
    {
        ESP_LOGW(TAG_BLE, "Caractéristique introuvable");
        return;
    }
        
    //ESP_LOGI(TAG_BLE, "Handle de la valeur : 0x%04X",     // read ? optionnal
    //         (unsigned)chr->chr.val_handle);

    // Cherche le CCCD et active les notifications ici.
    static const ble_uuid16_t cccd_uuid = BLE_UUID16_INIT(0x2902);
    const struct peer_dsc *cccd = peer_dsc_find_uuid(peer, &service_uuid.u, &char_uuid.u, &cccd_uuid.u);

    if (cccd == NULL) 
    {
        ESP_LOGW(TAG_BLE, "CCCD introuvable");
        return;
    }

    const uint8_t enable_notify[] = {0x01, 0x00};
    ble_gattc_write_flat(peer->conn_handle, cccd->dsc.handle,
                                enable_notify, sizeof(enable_notify),
                                subscribe_callback, NULL);

}


static int ble_gap_event_handler(struct ble_gap_event *event, void *arg)
{
    int rc          = 0;
    uint64_t filter = *(uint64_t *)arg;
    struct ble_hs_adv_fields fields;

    switch (event->type) 
    {
        case BLE_GAP_EVENT_DISC:
        {
            struct ble_hs_adv_fields fields = {};
            rc                      = ble_hs_adv_parse_fields(&fields, event->disc.data, event->disc.length_data);
            uint64_t    ble_id_device  = 0;    // id of all my component
            uint64_t    ble_id         = 0;    // id (type, action ..)
            char        uuid[BLE_UUID_STR_LEN];
            const uint8_t *addr = event->disc.addr.val;

            if (rc != 0) 
            {
#ifdef DEBUG_BLE_DRIVER
                ESP_LOGW(TAG_BLE, "Annonce illisible (rc=%d)", rc);
#endif
                return (0);
            }
                // no uuid in advertise, get out, it's not my device
            if (fields.num_uuids128 == 0) return (0);

            for (uint8_t i = 0; i < fields.num_uuids128; ++i) 
            {
                for (uint8_t j=0; j < 8; j++)
                {
                    ble_id_device |= ((uint64_t)fields.uuids128[i].value[8+j] << (j*8));
                    ble_id        |= ((uint64_t)fields.uuids128[i].value[8-j] << (j*8));
                }

                if (ble_id_device == BLE_HOME_FILTER)    // test if it's my device
                {
                    i = 0;    // i break the for(fields.num_uuids128)
                }
                else
                    return (0); // not my device
            }

#ifdef DEBUG_BLE_DRIVER
                ESP_LOGI(TAG_BLE, "It's my device !! ");
                uint8_t    adress[6];

                memcpy(adress, addr, sizeof(uint8_t) * 6);
            
                ESP_LOGI(TAG_BLE, "Adresse : %02X:%02X:%02X:%02X:%02X:%02X",
                        (unsigned)adress[5], (unsigned)adress[4], (unsigned)adress[3],
                            (unsigned)adress[2], (unsigned)adress[1], (unsigned)adress[0]);
            
                ESP_LOGI(TAG_BLE, "UUID: 0x%016" PRIX64 " ", ble_id_device);
                ESP_LOGI(TAG_BLE, "UUID char: 0x%016" PRIX64 " ", ble_id);
                //ESP_LOGI(TAG_BLE, "adress 0x%016" PRIX64 " ", adress);
#endif
            ble_connect(event->disc.addr);
        }
        break;

        case BLE_GAP_EVENT_CONNECT:
            if (event->connect.status == 0) 
            {
                uint16_t conn_handle = event->connect.conn_handle;

#ifdef DEBUG_BLE_DRIVER
                ESP_LOGI(TAG_BLE, "Capteur connecté, handle=%u",
                        (unsigned)event->connect.conn_handle);
#endif    
                rc = peer_add(conn_handle);     // add device to peer library tool
                if (rc != 0) 
                {
                    ESP_LOGW(TAG_BLE, "fAIL peer_add : %d", rc);
                    return (rc);
                }

                rc = peer_disc_all(conn_handle, on_gatt_discovered, NULL); // run scanning services
                if (rc != 0) 
                {
                    ESP_LOGW(TAG_BLE, "FAILpeer_disc_all : %d", rc);
                }
            } 
            else 
            {
                ESP_LOGW(TAG_BLE, "Connexion échouée : %d", event->connect.status);
            }
            break;

        case BLE_GAP_EVENT_NOTIFY_RX: 
        {   
            uint8_t data[10];
            // Copier les données du mbuf
            os_mbuf_copydata(event->notify_rx.om, 0, 2, data);
            
            uint16_t j = 0;
            //j = (uint16_t)(data[1] << 8 | data[0]);
            //const struct os_mbuf *om = event->notify_rx.om;

            ESP_LOGI(TAG_BLE, "Connexion=%u, attribut=0x%04X, données=%u",
                        (unsigned)event->notify_rx.conn_handle,
                        (unsigned)event->notify_rx.attr_handle,
                        (uint16_t)(data[1] << 8 | data[0]));
        }
        break;

        case BLE_GAP_EVENT_DISC_COMPLETE:
#ifdef DEBUG_BLE_DRIVER
            ESP_LOGI(TAG_BLE, "Scan terminé");
#endif
            break;
    }

    return 0;
}

uint8_t ble_connect(ble_addr_t  peer_addr)
{
    uint8_t     own_addr_type;
    int         rc  = 0; 

    rc = ble_hs_id_infer_auto(0, &own_addr_type);
    if (rc == 0) 
    {
            // stop scanning
        rc = ble_gap_disc_cancel();

        rc = ble_gap_connect(own_addr_type, &peer_addr, 10000,
                                NULL, ble_gap_event_handler, NULL);
    }

    if (rc != 0)
    {
        ESP_LOGE(TAG_BLE, "Impossible de lancer la connexion : %d", rc);
        return (rc);
    }

    return 0;
}

void ble_scan_filter(uint8_t time, uint64_t *filter)
{
    uint8_t own_addr_type;
    int32_t wait_scan = 0;

    if (time == 0)
        wait_scan = BLE_HS_FOREVER;
    else
        wait_scan = time * 1000;

    int rc = ble_hs_id_infer_auto(0, &own_addr_type);
    if (rc != 0)
    {
#ifdef DEBUG_BLE_DRIVER
        ESP_LOGE(TAG_BLE, "Adresse BLE locale : %d", rc);
#endif
        return;
    }

    const struct ble_gap_disc_params params = {
        .passive = 1,
        .filter_duplicates = 1,
    };

        // afer scan_event, send param with void*
    rc = ble_gap_disc(own_addr_type, wait_scan, &params, ble_gap_event_handler, filter);
    if (rc != 0) 
    {
#ifdef DEBUG_BLE_DRIVER
        ESP_LOGE(TAG_BLE, "Démarrage du scan : %d", rc);
#endif
    }
}


void ble_scan(uint8_t time)
{
    uint8_t own_addr_type;
    int32_t wait_scan = 0;

    if (time == 0)
        wait_scan = BLE_HS_FOREVER;
    else
        wait_scan = time * 1000;

    int rc = ble_hs_id_infer_auto(0, &own_addr_type);
    if (rc != 0)
    {
#ifdef DEBUG_BLE_DRIVER
        ESP_LOGE(TAG_BLE, "Adresse BLE locale : %d", rc);
#endif
        return;
    }

    const struct ble_gap_disc_params params = {
        .passive = 1,
        .filter_duplicates = 1,
    };

    rc = ble_gap_disc(own_addr_type, wait_scan, &params, ble_gap_event_handler, NULL);
    if (rc != 0) 
    {
#ifdef DEBUG_BLE_DRIVER
        ESP_LOGE(TAG_BLE, "Démarrage du scan : %d", rc);
#endif
    }
}



static void ble_on_sync(void)
{
    if (ble_hs_util_ensure_addr(0) != 0) 
    {
#ifdef DEBUG_BLE_DRIVER
        ESP_LOGE(TAG_BLE, "FAIL Initialisation de l'adresse BLE");
#endif
        return;
    }
#ifdef DEBUG_BLE_DRIVER
        ESP_LOGI(TAG_BLE, "SUCCES Initialisation de l'adresse BLE");
#endif

    //ble_scan(15);
}

static void ble_host_task(void *arg)
{
    (void)arg;
    nimble_port_run();
    nimble_port_freertos_deinit();
}


esp_err_t   init_driver_ble()      // init ble
{
    //ESP_ERROR_CHECK(nimble_port_init());
    nimble_port_init();
    ble_hs_cfg.sync_cb = ble_on_sync;

    peer_init(MYNEWT_VAL(BLE_MAX_CONNECTIONS), 64, 64, 64);

    nimble_port_freertos_init(ble_host_task);
    return (ESP_OK);
}


esp_err_t turn_on_ble(bool status)
{
    if (status) 
    {
        esp_err_t err = nimble_port_init();
        if (err != ESP_OK) 
        {
            return err;
        }

        ble_hs_cfg.sync_cb = ble_on_sync;
        nimble_port_freertos_init(ble_host_task);
        
        memory_setting.ble_status = status;
        return ESP_OK;
    }
 
    if (nimble_port_stop() != 0) 
    {
#ifdef DEBUG_BLE_DRIVER
        ESP_LOGE(TAG_BLE, "Arrêt NimBLE échoué");
#endif
        return ESP_FAIL;
    }

    memory_setting.ble_status = status;
    return (nimble_port_deinit());
}
