#include "studio_menu.h"
#include <gui/modules/submenu.h>

Submenu* studio_menu_alloc(
    SubmenuItemCallback callback,
    void* context) {

    Submenu* menu = submenu_alloc();

    submenu_set_header(menu, "Beacon Studio Pro");

    submenu_add_item(menu, "Custom Message",
        StudioMenuMessage, callback, context);

    submenu_add_item(menu, "Custom Device Name",
        StudioMenuDeviceName, callback, context);

    submenu_add_item(menu, "Saved Profiles",
        StudioMenuProfiles, callback, context);

    submenu_add_item(menu, "Preview",
        StudioMenuPreview, callback, context);

    submenu_add_item(menu, "Compatibility",
        StudioMenuCompatibility, callback, context);

    submenu_add_item(menu, "Settings",
        StudioMenuSettings, callback, context);

    submenu_add_item(menu, "Exit",
        StudioMenuExit, callback, context);

    return menu;
}
