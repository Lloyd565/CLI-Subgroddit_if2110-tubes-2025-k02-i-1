/* === Definisi penggunaan header ADT === */

#include "ListPost.h"
#include <string.h>

/* === Implementasi fungsi ADT === */

// Konstruktor
void createListPost(ListPost *L) {
    L->nEff = 0;
}

// Predikat
boolean isListPostEmpty(ListPost *L) {
    return (L->nEff == 0);
}

boolean isListPostFull(ListPost *L) {
    return (L->nEff == MAX_POST);
}

// Inserter
void insertPost(ListPost *L, Post *p) {
    if (!isListPostFull(L)) {
        L->buffer[L->nEff] = p;
        L->nEff++;
    }
}

// Deleter
boolean deletePostByID(ListPost *L, char id[]) {
    for (int i = 0; i < L->nEff; i++) {
        if (strcmp(L->buffer[i]->id, id) == 0) {
            deletePost(L->buffer[i]);
            for (int j = i; j < L->nEff - 1; j++) {
                L->buffer[j] = L->buffer[j + 1];
            }
            L->nEff--;
            return true;
        }
    }
    return false;
}

// Mencari id dari post
Post *findPostByID(ListPost *L, char id[]) {
    for (int i = 0; i < L->nEff; i++) {
        if (strcmp(L->buffer[i]->id, id) == 0) {
            return L->buffer[i];
        }
    }
    return NULL;
}

// Sort berdasarkan hot
void sortListPostByHot(ListPost *L, boolean is_incr) {
    int n = L->nEff;

    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {

            Post *A = L->buffer[j];
            Post *B = L->buffer[j + 1];

            boolean cond = (is_incr && A->upVote > B->upVote) || (!is_incr && A->upVote < B->upVote);

            if (cond) {
                L->buffer[j] = B;
                L->buffer[j + 1] = A;
            }
        }
    }
}

// Sort berdasarkan new
void sortListPostByNew(ListPost *L, boolean is_incr) {
    int n = L->nEff;

    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {

            Post *A = L->buffer[j];
            Post *B = L->buffer[j + 1];

            int cmp = strcmp(A->id, B->id);

            boolean cond = (is_incr && cmp > 0) || (!is_incr && cmp < 0);

            if (cond) {
                L->buffer[j] = B;
                L->buffer[j + 1] = A;
            }
        }
    }
}