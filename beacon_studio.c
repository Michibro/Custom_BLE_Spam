#include <furi.h>
#include <stdlib.h>
#include <string.h>
#include <gui/gui.h>
#include <gui/view_dispatcher.h>

#include "custom_message.h"
#include "message_editor.h"
#include "device_name_editor.h"
#include "studio_menu.h"
#include "message_preview.h"
#include "profile_storage.h"
#include "profile_menu.h"
#include "compatibility.h"
#include "studio_settings.h"

enum {
    StudioViewMenu,
    StudioViewEditor,
    StudioViewDeviceName,
    StudioViewPreview,
    StudioViewProfiles,
    StudioViewCount
};

typedef struct {
    ViewDispatcher* dispatcher;
    Submenu* menu;
    Submenu* profiles;
    MessageEditor* editor;
    DeviceNameEditor* name_editor;
    CustomMessage message;
    Widget* preview;
} BeaconStudio;

static uint32_t studio_back(void* context) {
    UNUSED(context);
    return StudioViewMenu;
}

static uint32_t studio_exit(void* context) {
    UNUSED(context);
    return VIEW_NONE;
}

static void studio_sync_editors(BeaconStudio* app) {
    memcpy(
        app->editor->buffer,
        app->message.message,
        sizeof(app->editor->buffer));

    memcpy(
        app->name_editor->buffer,
        app->message.device_name,
        sizeof(app->name_editor->buffer));
}

static void studio_show_status(
    BeaconStudio* app,
    const char* status) {

    widget_reset(app->preview);

    widget_add_string_element(
        app->preview, 64, 32,
        AlignCenter, AlignCenter,
        FontPrimary, status);

    view_dispatcher_switch_to_view(
        app->dispatcher, StudioViewPreview);
}

static void profile_callback(
    void* context,
    uint32_t index) {

    BeaconStudio* app = context;

    switch(index) {
        case ProfileMenuSave:
            studio_show_status(
                app,
                profile_save(&app->message) ?
                "Profile saved" : "Save failed");
            break;

        case ProfileMenuLoad:
            if(profile_load(&app->message)) {
                studio_sync_editors(app);
                studio_show_status(app, "Profile loaded");
            } else {
                studio_show_status(app, "Load failed");
            }
            break;

        case ProfileMenuClear:
            custom_message_clear(&app->message);
            studio_sync_editors(app);
            studio_show_status(app, "Profile cleared");
            break;

        case ProfileMenuBack:
            view_dispatcher_switch_to_view(
                app->dispatcher, StudioViewMenu);
            break;
    }
}

static void studio_menu_callback(
    void* context,
    uint32_t index) {

    BeaconStudio* app = context;

    switch(index) {
        case StudioMenuMessage:
            studio_sync_editors(app);
            view_dispatcher_switch_to_view(
                app->dispatcher, StudioViewEditor);
            break;

        case StudioMenuDeviceName:
            studio_sync_editors(app);
            view_dispatcher_switch_to_view(
                app->dispatcher, StudioViewDeviceName);
            break;

        case StudioMenuProfiles:
            view_dispatcher_switch_to_view(
                app->dispatcher, StudioViewProfiles);
            break;

        case StudioMenuPreview:
            message_preview_update(
                app->preview, &app->message);

            view_dispatcher_switch_to_view(
                app->dispatcher, StudioViewPreview);
            break;

        case StudioMenuCompatibility:
            compatibility_show(app->preview);

            view_dispatcher_switch_to_view(
                app->dispatcher, StudioViewPreview);
            break;

        case StudioMenuSettings:
            studio_settings_show(app->preview);

            view_dispatcher_switch_to_view(
                app->dispatcher, StudioViewPreview);
            break;

        case StudioMenuExit:
            view_dispatcher_stop(app->dispatcher);
            break;

        default:
            break;
    }
}

int32_t beacon_studio(void* context) {
    UNUSED(context);

    BeaconStudio* app =
        calloc(1, sizeof(BeaconStudio));

    if(!app) return -1;

    custom_message_init(&app->message);
    profile_load(&app->message);

    app->dispatcher = view_dispatcher_alloc();

    app->menu = studio_menu_alloc(
        studio_menu_callback, app);

    app->profiles = profile_menu_alloc(
        profile_callback, app);

    app->editor = message_editor_alloc(
        &app->message);

    app->name_editor = device_name_editor_alloc(
        &app->message);

    app->preview = widget_alloc();

    View* views[StudioViewCount] = {
        submenu_get_view(app->menu),
        message_editor_get_view(app->editor),
        device_name_editor_get_view(app->name_editor),
        widget_get_view(app->preview),
        submenu_get_view(app->profiles)
    };

    for(uint32_t i = 0; i < StudioViewCount; i++) {
        view_set_previous_callback(
            views[i],
            i == StudioViewMenu ?
            studio_exit : studio_back);

        view_dispatcher_add_view(
            app->dispatcher, i, views[i]);
    }

    Gui* gui = furi_record_open(RECORD_GUI);

    view_dispatcher_attach_to_gui(
        app->dispatcher,
        gui,
        ViewDispatcherTypeFullscreen);

    view_dispatcher_switch_to_view(
        app->dispatcher, StudioViewMenu);

    view_dispatcher_run(app->dispatcher);

    for(uint32_t i = 0; i < StudioViewCount; i++) {
        view_dispatcher_remove_view(
            app->dispatcher, i);
    }

    widget_free(app->preview);
    device_name_editor_free(app->name_editor);
    message_editor_free(app->editor);
    submenu_free(app->profiles);
    submenu_free(app->menu);
    view_dispatcher_free(app->dispatcher);

    furi_record_close(RECORD_GUI);

    free(app);

    return 0;
}
