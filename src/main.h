#ifndef __MAIN_H__
#define __MAIN_H__
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "adt/boolean.h"
#include "adt/mesinkata.h"
#include "adt/mesinkarakter.h"
#include "adt/CommentTree.h"
#include "adt/ListPost.h"
#include "adt/ListSubGroddit.h"
#include "adt/VoteList.h"
#include "adt/post.h"
#include "adt/subgroddit.h"
#include "core/user.h"
#include "core/profile.h"
#include "core/comment.h"
#include "core/vote.h"
#include "core/save_load.h"
#include "core/social.h"
#include "utils/string.h"

extern ListSubGroddit *listSubGroddit;
extern int globalPostCounter;
extern int globalSubCounter;

void printWelcome();

void printPrompt();

void printHelp();

void wordToCString(Word w, char *str, int maxLen);

void updateCounters(ListSubGroddit *l);

void handleRegister();

void handleLogin();

void handleLogout();

void handlePost();

void handleViewPost(char *postId);

void handleDeletePost(char *postId);

void handleCreateSubgroddit(char *name);

void handleViewSubgroddit(char *name, char *mode, char *order);

void handleComment(char *postId, int commentId);

void handleDeleteComment(char *postId, int commentId);

void handleUpvotePost(char *postId);

void handleDownvotePost(char *postId);

void handleUndoVotePost(char *postId);



#endif
