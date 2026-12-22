#ifndef PROFILE_STORAGE_H
#define PROFILE_STORAGE_H

#include "custom_message.h"

bool profile_save(CustomMessage* data);
bool profile_load(CustomMessage* data);

#endif
