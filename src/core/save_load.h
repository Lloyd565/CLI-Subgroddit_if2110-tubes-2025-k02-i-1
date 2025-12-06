#ifndef __SAVE_LOAD_H
#define __SAVE_LOAD_H

#include "../adt/mesinkata.h"
#include "../adt/post.h"
#include "../adt/ListPost.h"
#include "../adt/ListSubGroddit.h"
#include "../utils/string.h"
#include "user.h"
#include "commentController.h"
#include "security.h"

#define CLOCKS_PER_SEC 1000

void SAVE(UserList *L, ListSubGroddit *LSG, User *currentUser, char *folderName);

void LOAD (UserList *L, ListSubGroddit *LSG, User *currentUser);

void LoadUser(UserList *L, char *folder);

void LoadSubgroddit(ListSubGroddit *LSG, char *folder);

void LoadPost(ListSubGroddit *LSG, char *folder);

void LoadComment(ListSubGroddit *LSG, char *folder);

void LoadSocial(char *folder);

void LoadVoting(char *folder);

void SaveUser(UserList L, char *folder);

void SaveSubgroddit (ListSubGroddit *LSG, char *folder);

void SavePost(ListSubGroddit *LSG, char *folder);

void SaveComment(ListSubGroddit *LSG, char *folder);

void SaveSocial(char *folder);

void SaveVoting(char *folder);

// Helpers
int FolderExists(const char *folder);
int CreateFolder(char *folder);

void DelayMs(int ms);

void PrintWithDots(const char *text, int dotDelayMs);

void SaveCommentRecursive(FILE *f, CommentTree node, char *post_id, int parent_id, int *count);

/* Security configuration save/load */
void SaveSecurityConfig(char *folder);
void LoadSecurityConfig(char *folder);

#endif
