#ifndef CUSTOM_MESSAGE_H
#define CUSTOM_MESSAGE_H

#include <stdbool.h>
#include <stddef.h>

#define CUSTOM_MESSAGE_MAX_LENGTH 128
#define CUSTOM_DEVICE_NAME_MAX_LENGTH 32

typedef struct {
    char message[CUSTOM_MESSAGE_MAX_LENGTH + 1];
    char device_name[CUSTOM_DEVICE_NAME_MAX_LENGTH + 1];
    bool saved;
} CustomMessage;

void custom_message_init(CustomMessage* data);

bool custom_message_set(
    CustomMessage* data,
    const char* text);

bool custom_device_name_set(
    CustomMessage* data,
    const char* name);

void custom_message_clear(CustomMessage* data);

#endif
