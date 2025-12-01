#ifndef POST_H
#define POST_H
#include "../utils/string.h"
#include <stdlib.h>
#include <stdio.h>
#include "CommentTree.h"
#include "subgroddit.h"
#include "boolean.h"
#include "../core/user.h"

typedef struct subgroddit SubGroddit;

typedef struct post
{
    char *content;
    char *title;
    char author_id[9];
    char created_at[22];
    CommentTree root;
    SubGroddit *subgroddit;
    int upVote;
    int downVote;
    char id[5];
} Post;

Post *createPost(char Postcontent[],char id[],char title[], char author[]);
void deletePost(Post *target);
void editPost(char newContent[],Post *post);
void displayPost(Post post);
void upVotePost(Post *post);
void downVotePost(Post *post);
#endif