#ifndef CORE_SOCIAL_H
#define CORE_SOCIAL_H

#include "adt/social/socialGraph.h"
#include "core/user.h"

extern Graph socialGraph;

// Inisialisasi social graph dengan kapasitas maxUsers
void InitSocialGraph(int maxUsers);

// Mendapatkan index user dari userList berdasarkan username
static int getUserIndexByUsername(const char *username);

// Mendapatkan index user dari userList berdasarkan userId
static int getUserIndexById(const char *userId);

// Mendapatkan username berdasarkan index user dalam userList
static const char* getUsernameByIndex(int index);

#endif