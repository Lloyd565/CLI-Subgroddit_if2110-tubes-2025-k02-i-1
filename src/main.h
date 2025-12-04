#ifndef __MAIN_H__
#define __MAIN_H__

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "adt/boolean.h"
#include "adt/mesinkata.h"
#include "adt/ListSubGroddit.h"
#include "adt/VoteList.h"
#include "adt/CommentTree.h"
#include "core/user.h"
#include "core/profile.h"
#include "core/postController.h"
#include "core/subgrodditController.h"
#include "core/commentController.h"
#include "core/voteController.h"
#include "core/social.h"
#include "core/save_load.h"
#include "utils/string.h"

extern int PostBiggestID;
extern int SubGrodditBiggestID;
extern ListSubGroddit *subgroddits;
void showMainMenu();
void initializeSystem();

void parseCommandLine(char *input, char *command, char *args);
void readInputLine(char *buffer, int maxLen);
void showWelcomeMessage();

#endif
