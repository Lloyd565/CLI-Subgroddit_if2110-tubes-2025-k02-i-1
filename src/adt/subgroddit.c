/* === Definisi penggunaan header ADT === */
#include "subgroddit.h"
#include <string.h>

/* === Implementasi fungsi ADT === */

// Konstruktor
void createSubGroddit(SubGroddit *S, char id[], char *name) {
    strcpy(S->id, id);
    strcpy(S->name, name);
    createListPost(&S->posts);
}

// Getter
char *getSubGrodditID(SubGroddit *S) {
    return S->id;
}

char *getSubGrodditName(SubGroddit *S) {
    return S->name;
}

// Inserter
void addPostToSubGroddit(SubGroddit *S, Post *p) {
    insertPost(&S->posts, p);
}

// Sorting berdasarkan hot
void sortSubGrodditHot(SubGroddit *S, boolean is_incr) {
    sortListPostByHot(&S->posts, is_incr);
}

// Sorting berdasarkan new
void sortSubGrodditNew(SubGroddit *S, boolean is_incr) {
    sortListPostByNew(&S->posts, is_incr);
}

// Searching post
Post *findPostInSubGroddit(SubGroddit *S, char id[]) {
    return findPostByID(&S->posts, id);
}
