#include "message_editor.h"
#include <stdlib.h>
#include <string.h>

static void message_editor_save(void* context) {
    MessageEditor* editor = context;

    if(!editor || !editor->data) return;

    custom_message_set(
        editor->data,
        editor->buffer);
}

MessageEditor* message_editor_alloc(
    CustomMessage* data) {

    if(!data) return NULL;

    MessageEditor* editor =
        calloc(1, sizeof(MessageEditor));

    if(!editor) return NULL;

    editor->data = data;
    editor->text_input = text_input_alloc();

    memcpy(
        editor->buffer,
        data->message,
        sizeof(editor->buffer));

    text_input_set_header_text(
        editor->text_input,
        "Custom Message");

    text_input_set_result_callback(
        editor->text_input,
        message_editor_save,
        editor,
        editor->buffer,
        sizeof(editor->buffer),
        false);

    return editor;
}

View* message_editor_get_view(
    MessageEditor* editor) {

    return text_input_get_view(
        editor->text_input);
}

void message_editor_free(
    MessageEditor* editor) {

    if(!editor) return;

    text_input_free(editor->text_input);
    free(editor);
}
