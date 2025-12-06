/* === Definisi penggunaan header ADT === */
#include "ListSubGroddit.h"
#include <stdlib.h>
#include <stddef.h>
#include "../utils/string.h"
/* === Implementasi fungsi ADT === */

// Konstruktor //
ListSubGroddit *createListSubGroddit() {
    ListSubGroddit *L = malloc(sizeof(ListSubGroddit));
    L->head = NULL;
    return L;
}

boolean isListSubGrodditEmpty(ListSubGroddit *L) {
    return L->head == NULL;
}

// Setter //
void insertSubGroddit(ListSubGroddit *L, SubGroddit *S) {
    SubGrodditNode *node = malloc(sizeof(SubGrodditNode));
    node->sub = S;
    node->next = NULL;

    if (L->head == NULL) {
        L->head = node;
        return;
    }

    SubGrodditNode *curr = L->head;
    while (curr->next != NULL) curr = curr->next;
    curr->next = node;
    return;
}

// Getter (by Name) //
SubGroddit *findSubGrodditByName(ListSubGroddit *L, char name[]) {
    SubGrodditNode *curr = L->head;

    while (curr != NULL) {
        if (str_equal(curr->sub->name, name)) return curr->sub;
        curr = curr->next;
    }
    return NULL;
}

// Getter (by ID) //
SubGroddit *findSubGrodditByID(ListSubGroddit *L, char id[]) {
    SubGrodditNode *curr = L->head;

    while (curr != NULL) {
        if (str_equal(curr->sub->id, id)) return curr->sub;
        curr = curr->next;
    }
    return NULL;
}

// Delete SubGroddit //
boolean deleteSubGrodditByID(ListSubGroddit *L, char id[]) {
    SubGrodditNode *curr = L->head;
    SubGrodditNode *prev = NULL;

    while (curr != NULL) {
        if (str_equal(curr->sub->id, id)) {
            if (prev == NULL) L->head = curr->next;
            else prev->next = curr->next;

            deleteSubGroddit(curr->sub);
            free(curr);
            return true;
        }
        prev = curr;
        curr = curr->next;
    }
    return false;
}

// Delete List //
void destroyListSubGroddit(ListSubGroddit *L) {
    SubGrodditNode *curr = L->head;
    SubGrodditNode *next;

    while (curr != NULL) {
        next = curr->next;

        deleteSubGroddit(curr->sub);
        free(curr);

        curr = next;
    }
    free(L);
}
