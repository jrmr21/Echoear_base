#ifndef TEST_DEVICES_LABELS_H
#define TEST_DEVICES_LABELS_H

#include <stdint.h>

#define TEST_DEVICES_LABEL_CAPACITY 16
#define TEST_DEVICES_NAME_SIZE 32

#define TEST_DEVICES_OK ((uint8_t)0)
#define TEST_DEVICES_INVALID_NAME ((uint8_t)1)
#define TEST_DEVICES_DUPLICATE_ID ((uint8_t)2)
#define TEST_DEVICES_FULL ((uint8_t)3)
#define TEST_DEVICES_NOT_FOUND ((uint8_t)4)
#define TEST_DEVICES_INVALID_INDEX ((uint8_t)5)

typedef struct
{
    uint8_t id;
    char name[TEST_DEVICES_NAME_SIZE];
} test_devices_label_t;

#ifdef __cplusplus
extern "C"
{
#endif

    uint8_t test_devices_add_label(uint8_t id, const char *name);
    uint8_t test_devices_remove_label(uint8_t id);
    void test_devices_clear_labels(void);
    uint8_t test_devices_label_count(void);
    uint8_t test_devices_get_label(uint8_t index, test_devices_label_t *label);

#ifdef __cplusplus
}
#endif

#endif
