#include "device_name_editor.h"
#include <stdlib.h>
#include <string.h>

static void device_name_save(void* context) {
    DeviceNameEditor* editor = context;

    custom_device_name_set(
        editor->data,
        editor->buffer);
}

DeviceNameEditor* device_name_editor_alloc(
    CustomMessage* data) {

    DeviceNameEditor* editor =
        calloc(1, sizeof(DeviceNameEditor));

    if(!editor) return NULL;

    editor->data = data;
    editor->text_input = text_input_alloc();

    memcpy(
        editor->buffer,
        data->device_name,
        sizeof(editor->buffer));

    text_input_set_header_text(
        editor->text_input,
        "Custom Device Name");

    text_input_set_result_callback(
        editor->text_input,
        device_name_save,
        editor,
        editor->buffer,
        sizeof(editor->buffer),
        false);

    return editor;
}

View* device_name_editor_get_view(
    DeviceNameEditor* editor) {

    return text_input_get_view(
        editor->text_input);
}

void device_name_editor_free(
    DeviceNameEditor* editor) {

    if(!editor) return;

    text_input_free(editor->text_input);
    free(editor);
}
