#ifndef __SAVE_LOAD_H
#define __SAVE_LOAD_H

#include "adt/mesinkata.h"
#include "utils/string.h"
#include "core/user.h"

void SAVE(UserList *L, char *folder);

void LoadUser(UserList *L, char *folder);

void SaveUser(UserList L, char *folder);

// Helpers
int IsFolderNotExists(char *folder);

void DelayMs(int ms);

void PrintWithDots(const char *text, int dotDelayMs);
#endif
