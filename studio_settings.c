#include "studio_settings.h"

void studio_settings_show(Widget* widget) {
    widget_reset(widget);

    widget_add_string_element(
        widget, 64, 8,
        AlignCenter, AlignCenter,
        FontPrimary, "Settings");

    widget_add_text_scroll_element(
        widget, 2, 15, 124, 49,

        "Beacon Studio Pro\n"
        "Version: 1.0\n"
        "Developer: Michibro\n\n"

        "Storage: SD Card\n"
        "Profile slots: 1\n"
        "Message limit: 128\n"
        "Device name limit: 32\n\n"

        "Mode: Local Editor\n"
        "Radio transmission: Off");
}
