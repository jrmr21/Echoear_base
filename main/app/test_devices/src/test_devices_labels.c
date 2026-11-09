#include "test_devices_labels.h"

/* Implemented in ui/test_devices_screens.cpp; safe before UI creation. */
void test_devices_refresh_labels(void);

_Static_assert(sizeof(test_devices_label_t) == 33, "Unexpected label size");

static test_devices_label_t labels[TEST_DEVICES_LABEL_CAPACITY];
static uint8_t label_count;

uint8_t test_devices_add_label(uint8_t id, const char *name)
{
    uint8_t length = 0;
    uint8_t index;

    if (!name)
    {
        return TEST_DEVICES_INVALID_NAME;
    }

    while (length < TEST_DEVICES_NAME_SIZE && name[length] != '\0')
    {
        length++;
    }

    if (length == 0 || length == TEST_DEVICES_NAME_SIZE)
    {
        return TEST_DEVICES_INVALID_NAME;
    }

    for (index = 0; index < label_count; index++)
    {
        if (labels[index].id == id)
        {
            return TEST_DEVICES_DUPLICATE_ID;
        }
    }

    if (label_count == TEST_DEVICES_LABEL_CAPACITY)
    {
        return TEST_DEVICES_FULL;
    }

    labels[label_count].id = id;

    for (index = 0; index <= length; index++)
    {
        labels[label_count].name[index] = name[index];
    }

    label_count++;
    test_devices_refresh_labels();
    return TEST_DEVICES_OK;
}

uint8_t test_devices_remove_label(uint8_t id)
{
    uint8_t index;
    uint8_t next;

    for (index = 0; index < label_count; index++)
    {
        if (labels[index].id == id)
        {
            for (next = index; next + 1 < label_count; next++)
            {
                labels[next] = labels[next + 1];
            }

            label_count--;
            labels[label_count] = (test_devices_label_t){0};
            test_devices_refresh_labels();
            return TEST_DEVICES_OK;
        }
    }

    return TEST_DEVICES_NOT_FOUND;
}

void test_devices_clear_labels(void)
{
    uint8_t index;

    for (index = 0; index < label_count; index++)
    {
        labels[index] = (test_devices_label_t){0};
    }

    label_count = 0;
    test_devices_refresh_labels();
}

uint8_t test_devices_label_count(void)
{
    return label_count;
}

uint8_t test_devices_get_label(uint8_t index, test_devices_label_t *label)
{
    if (!label || index >= label_count)
    {
        return TEST_DEVICES_INVALID_INDEX;
    }

    *label = labels[index];
    return TEST_DEVICES_OK;
}
