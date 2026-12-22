#include "compatibility.h"

void compatibility_show(Widget* widget) {
    widget_reset(widget);

    widget_add_string_element(
        widget, 64, 8,
        AlignCenter, AlignCenter,
        FontPrimary, "Compatibility");

    widget_add_text_scroll_element(
        widget, 2, 15, 124, 49,

        "BLE PLATFORM OVERVIEW\n\n"

        "Windows\n"
        "Android\n"
        "Samsung One UI\n"
        "Xiaomi HyperOS\n"
        "iOS / iPadOS\n"
        "macOS\n"
        "ChromeOS\n"
        "HarmonyOS\n"
        "Linux\n"
        "Fire OS\n"
        "Wear OS\n"
        "watchOS\n"
        "tvOS\n"
        "visionOS\n\n"

        "BLE visibility depends on "
        "hardware, OS version and "
        "receiver settings.\n\n"

        "No universal notification "
        "support is guaranteed.\n\n"

        "Compatibility: Not tested.");
}
