#ifndef HEADER_ALL_TASK_H_
#define HEADER_ALL_TASK_H_

/* ---------- default includes here ----------*/
#include <stdint.h>
#include <stdlib.h>

#include "freertos/FreeRTOS.h"

#include "esp_err.h"    // debug
#include "esp_log.h"
#include "../define_header.h"
/* ------------------------------------------*/


/* ----------  add your includes   ----------*/
    // here
/* ------------------------------------------*/


/* ----------   default define    ----------*/
#define CORE0       0   // interface, app, LVGL
#define CORE1       1   // sensor, actuator

#define TASK_PRIO_LOW       2
#define TASK_PRIO_MEDIUM    6
#define TASK_PRIO_FAST      11
/* ------------------------------------------*/


/* ----------       task demo      ----------*/
#define TASK_ID_DEMO        1
#define TASK_ID_SPEAKER     2

#define TASK_NAME_DEMO      "TASK DEMO "
#define TASK_NAME_SPAKER    "TASK SPEAKER "

uint8_t         create_task_demo();
uint8_t         create_task_speaker();

static void     task_demo(void *arg);
static void     task_speaker(void *arg);
/* ------------------------------------------*/


#endif