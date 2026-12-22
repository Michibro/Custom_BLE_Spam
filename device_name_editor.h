#ifndef DEVICE_NAME_EDITOR_H
#define DEVICE_NAME_EDITOR_H

#include <gui/modules/text_input.h>
#include "custom_message.h"

typedef struct {
    TextInput* text_input;
    CustomMessage* data;
    char buffer[CUSTOM_DEVICE_NAME_MAX_LENGTH + 1];
} DeviceNameEditor;

DeviceNameEditor* device_name_editor_alloc(
    CustomMessage* data);

View* device_name_editor_get_view(
    DeviceNameEditor* editor);

void device_name_editor_free(
    DeviceNameEditor* editor);

#endif
