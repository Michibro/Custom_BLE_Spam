#ifndef MESSAGE_EDITOR_H
#define MESSAGE_EDITOR_H

#include <gui/modules/text_input.h>
#include "custom_message.h"

typedef struct {
    TextInput* text_input;
    CustomMessage* data;
    char buffer[CUSTOM_MESSAGE_MAX_LENGTH + 1];
} MessageEditor;

MessageEditor* message_editor_alloc(
    CustomMessage* data);

void message_editor_free(
    MessageEditor* editor);

View* message_editor_get_view(
    MessageEditor* editor);

#endif
