
#include "custom_message.h"
#include <string.h>

void custom_message_init(CustomMessage* data) {
    if(!data) return;

    memset(data, 0, sizeof(CustomMessage));
}

bool custom_message_set(
    CustomMessage* data,
    const char* text) {

    if(!data || !text) return false;

    size_t length = strlen(text);

    if(length == 0 || length > CUSTOM_MESSAGE_MAX_LENGTH) {
        return false;
    }

    memcpy(data->message, text, length + 1);
    data->saved = false;

    return true;
}

bool custom_device_name_set(
    CustomMessage* data,
    const char* name) {

    if(!data || !name) return false;

    size_t length = strlen(name);

    if(length > CUSTOM_DEVICE_NAME_MAX_LENGTH) {
        return false;
    }

    memcpy(data->device_name, name, length + 1);
    data->saved = false;

    return true;
}

void custom_message_clear(CustomMessage* data) {
    custom_message_init(data);
}
