#ifndef BLE_DRIVER_H__
#define BLE_DRIVER_H__

#include "nvs_flash.h"


#include <string.h>
#include "esp_log.h"
#include "memory_settings.h"

#include "host/ble_hs.h"
#include "host/util/util.h"
#include "nimble/nimble_port.h"
#include "nimble/nimble_port_freertos.h"

#include "services/gap/ble_svc_gap.h"
#include "services/gatt/ble_svc_gatt.h"

#include "esp_central.h"

#include "../../define_header.h"


/*
//#include "ble_client.h"

    .u = { .type = BLE_UUID_TYPE_128 },
    .value = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, // id capteur
    0xb7, 0x29, 0x77, 0x5d, 0x88, 0x61, 0x44, 0xe1}, // mon ID

     [type component] [param]                   [               ID FOR ALL   (int64           ]
    {       0, 0,      0,       0, 0, 0, 0, 0,  0xb7, 0x29, 0x77, 0x5d, 0x88, 0x61, 0x44, 0xe1}
*/

#define TAG_BLE             "BLE_DRIVER "
#define BLE_HOME_FILTER     0xE14461885D7729B7 //16232206195261647287


// UUID affichés 01a229ae-dadd-763d-bfd3-05616b43eab5
// NimBLE attend les octets de l'UUID dans l'ordre inverse.
#define SENSOR_SERVICE_UUID_BYTES \
    0x00, 0xb5, 0xea, 0x6b, 0x61, 0x05, 0xd3, 0xbf, \
    0x3d, 0x76, 0xdd, 0xda, 0xae, 0x29, 0xa2, 0x01

#define SENSOR_CHAR_UUID_BYTES \
    0x01, 0xb5, 0xea, 0x6b, 0x61, 0x05, 0xd3, 0xbf, \
    0x3d, 0x76, 0xdd, 0xda, 0xae, 0x29, 0xa2, 0x01



#ifdef __cplusplus
extern "C" {
#endif


typedef struct
{
    /* data */
}ble_list_devices_t;



esp_err_t   init_driver_ble();                 // init ble
esp_err_t   turn_on_ble(bool status);

                    
void        ble_scan(uint8_t time);                 // wait time in second, (0 == BLE_HS_FOREVER)

uint8_t     ble_connect(ble_addr_t  peer_addr);
void        ble_scan_filter(uint8_t time, uint64_t *filter);

#ifdef __cplusplus
}
#endif


#endif