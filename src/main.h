#ifndef __MAIN_H__
#define __MAIN_H__
#include <stdio.h>
#include "core/save_load.h"
#include "core/user.h"
#include "ADT/ListSubGroddit.h"

void PrintListUsers(UserList L);
void PrintSubGroddits(ListSubGroddit *LSG);
void PrintPostsInSubGroddit(SubGroddit *sub);
void PrintComments(CommentTree root, char *indent);

#endif
