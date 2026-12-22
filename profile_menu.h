#ifndef PROFILE_MENU_H
#define PROFILE_MENU_H

#include <gui/modules/submenu.h>

typedef enum {
    ProfileMenuSave,
    ProfileMenuLoad,
    ProfileMenuClear,
    ProfileMenuBack
} ProfileMenuItem;

Submenu* profile_menu_alloc(
    SubmenuItemCallback callback,
    void* context);

#endif
