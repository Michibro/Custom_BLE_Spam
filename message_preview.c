#include "message_preview.h"

void message_preview_update(
    Widget* widget,
    const CustomMessage* data) {

    widget_reset(widget);

    widget_add_string_element(
        widget, 64, 10,
        AlignCenter, AlignCenter,
        FontPrimary, "Message Preview");

    widget_add_string_element(
        widget, 2, 23,
        AlignLeft, AlignCenter,
        FontSecondary, "Device Name:");

    widget_add_string_element(
        widget, 2, 34,
        AlignLeft, AlignCenter,
        FontSecondary,
        data->device_name[0] ?
        data->device_name : "(Not set)");

    widget_add_text_scroll_element(
        widget, 2, 39, 124, 25,
        data->message[0] ?
        data->message : "(No message)");
}
