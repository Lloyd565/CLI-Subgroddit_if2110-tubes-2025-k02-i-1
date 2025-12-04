/* === Definisi penggunaan header ADT === */
#include "subgroddit.h"
#include "post.h"
#include <string.h>

/* === Implementasi fungsi ADT === */

// Konstruktor //
SubGroddit *createSubGroddit(char id[], char name[]) {
    SubGroddit *S = malloc(sizeof(SubGroddit));

    strcpy(S->id, id);
    strcpy(S->name, name);

    createListPost(&S->posts);

    return S;
}

// Getter //
char *getSubGrodditID(SubGroddit *S) {
    return S->id;
}

char *getSubGrodditName(SubGroddit *S) {
    return S->name;
}

// Inserter //
void addPostToSubGroddit(SubGroddit *S, Post *p) {
    p->subgroddit = S;
    insertPost(&S->posts, p);
}

// Sorting (hot) //
void sortSubGrodditHot(SubGroddit *S, boolean is_incr) {
    sortListPostByHot(&S->posts, is_incr);
}

// Sorting (new) //
void sortSubGrodditNew(SubGroddit *S, boolean is_incr) {
    sortListPostByNew(&S->posts, is_incr);
}

// Searching //
Post *findPostInSubGroddit(SubGroddit *S, char id[]) {
    return findPostByID(&S->posts, id);
}

// Delete //
void deleteSubGroddit(SubGroddit *S) {
    PostNode *curr = S->posts.head;
    PostNode *next;

    while (curr != NULL) {
        next = curr->next;
        deletePost(curr->post);
        free(curr);
        curr = next;
    }
    
    free(S);
}