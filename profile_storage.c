#include <furi.h>
#include <storage/storage.h>
#include "profile_storage.h"

#define PROFILE_DIR "/ext/apps_data/beacon_studio_pro"
#define PROFILE_PATH PROFILE_DIR "/profile.dat"

bool profile_save(CustomMessage* data) {
    if(!data) return false;

    Storage* storage = furi_record_open(RECORD_STORAGE);

    storage_simply_mkdir(storage, PROFILE_DIR);

    File* file = storage_file_alloc(storage);

    bool success = storage_file_open(
        file,
        PROFILE_PATH,
        FSAM_WRITE,
        FSOM_CREATE_ALWAYS);

    if(success) {
        success = storage_file_write(
            file,
            data,
            sizeof(CustomMessage)) == sizeof(CustomMessage);
    }

    storage_file_close(file);
    storage_file_free(file);
    furi_record_close(RECORD_STORAGE);

    data->saved = success;

    return success;
}

bool profile_load(CustomMessage* data) {
    if(!data) return false;

    Storage* storage = furi_record_open(RECORD_STORAGE);
    File* file = storage_file_alloc(storage);

    CustomMessage loaded = {0};

    bool success = storage_file_open(
        file,
        PROFILE_PATH,
        FSAM_READ,
        FSOM_OPEN_EXISTING);

    if(success) {
        success = storage_file_read(
            file,
            &loaded,
            sizeof(CustomMessage)) == sizeof(CustomMessage);
    }

    storage_file_close(file);
    storage_file_free(file);
    furi_record_close(RECORD_STORAGE);

    if(success) {
        loaded.message[CUSTOM_MESSAGE_MAX_LENGTH] = '\0';
        loaded.device_name[CUSTOM_DEVICE_NAME_MAX_LENGTH] = '\0';
        loaded.saved = true;
        *data = loaded;
    }

    return success;
}
