#include "profile_menu.h"

Submenu* profile_menu_alloc(
    SubmenuItemCallback callback,
    void* context) {

    Submenu* menu = submenu_alloc();

    submenu_set_header(menu, "Saved Profiles");

    submenu_add_item(
        menu, "Save Profile",
        ProfileMenuSave, callback, context);

    submenu_add_item(
        menu, "Load Profile",
        ProfileMenuLoad, callback, context);

    submenu_add_item(
        menu, "Clear Current Profile",
        ProfileMenuClear, callback, context);

    submenu_add_item(
        menu, "Back",
        ProfileMenuBack, callback, context);

    return menu;
}
