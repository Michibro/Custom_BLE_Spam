#ifndef STUDIO_MENU_H
#define STUDIO_MENU_H

#include <gui/modules/submenu.h>

typedef enum {
    StudioMenuMessage,
    StudioMenuDeviceName,
    StudioMenuProfiles,
    StudioMenuPreview,
    StudioMenuCompatibility,
    StudioMenuSettings,
    StudioMenuExit
} StudioMenuItem;

Submenu* studio_menu_alloc(
    SubmenuItemCallback callback,
    void* context);

#endif
