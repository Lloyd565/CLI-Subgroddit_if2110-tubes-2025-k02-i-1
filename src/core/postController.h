#ifndef POST_CONTROLLER_H
#define POST_CONTROLLER_H

#include "../adt/post.h"
#include "../adt/subgroddit.h"
#include "../adt/ListPost.h"
#include "subgrodditController.h"

extern int PostBiggestID;

//sesuai nama fitur di spek
void POST();
void VIEW_POST(char postID[]);
void DELETE_POST(char postID[]);

//helper
Post *findPostByIdGlobal(char postID[]);
int CountUserPost(char userId[]);
ListPost findPostsByIdUserId(char UserID[]);
#endif