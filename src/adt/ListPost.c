/* === Definisi penggunaan header ADT === */
#include "ListPost.h"
#include "post.h"
#include <stdlib.h>

/* === Implementasi fungsi ADT === */

// Konstruktor //
void createListPost(ListPost *L) {
    L->head = NULL;
}

// Predikat //
boolean isListPostEmpty(ListPost *L) {
    return L->head == NULL;
}

// Inserter //
void insertPost(ListPost *L, Post *p) {
    PostNode *newNode = malloc(sizeof(PostNode));
    newNode->post = p;
    newNode->next = NULL;

    if (L->head == NULL) {
        L->head = newNode;
        return;
    }

    PostNode *curr = L->head;
    while (curr->next != NULL) {
        curr = curr->next;
    }

    curr->next = newNode;
    return;
}

// Deleter //
boolean deletePostByID(ListPost *L, char id[]) {
    PostNode *curr = L->head;
    PostNode *prev = NULL;

    while (curr != NULL) {
        if (str_equal(curr->post->id, id)) {
            if (prev == NULL) L->head = curr->next;
            else prev->next = curr->next;
            deletePost(curr->post);
            free(curr);
            return true;
        }
        prev = curr;
        curr = curr->next;
    }

    return false;
}

// Finder //
Post *findPostByID(ListPost *L, char id[]) {
    PostNode *curr = L->head;

    while (curr != NULL) {
        if (str_equal(curr->post->id, id)) return curr->post;
        curr = curr->next;
    }
    return NULL;
}

// Helper Merge Sort //
static PostNode *mergeHot(PostNode *a, PostNode *b, boolean is_incr) {
    if (!a) return b;
    if (!b) return a;

    boolean cond = is_incr ? (a->post->upVote <= b->post->upVote) : (a->post->upVote >= b->post->upVote);

    if (cond) {
        a->next = mergeHot(a->next, b, is_incr);
        return a;
    }
    else {
        b->next = mergeHot(a, b->next, is_incr);
        return b;
    }
}

static PostNode *mergeNew(PostNode *a, PostNode *b, boolean is_incr) {
    if (!a) return b;
    if (!b) return a;

    int cmp = 0;
    for (int i = 0; i < 22; i++) {
        if (a->post->created_at[i] != b->post->created_at[i]) {
            cmp = a->post->created_at[i] - b->post->created_at[i];
            break;
        }
    }
    boolean cond = is_incr ? cmp <= 0 : cmp >= 0;

    if (cond) {
        a->next = mergeNew(a->next, b, is_incr);
        return a;
    }
    else {
        b->next = mergeNew(a, b->next, is_incr);
        return b;
    }
}

static void splitList(PostNode *source, PostNode **frontRef, PostNode **backRef) {
    PostNode *fast = source->next;
    PostNode *slow = source;

    while (fast != NULL) {
        fast = fast->next;
        if (fast != NULL) {
            slow = slow->next;
            fast = fast->next;
        }
    }

    *frontRef = source;
    *backRef = slow->next;

    slow->next = NULL;
}

static PostNode *mergeSortHot(PostNode *head, boolean incr) {
    if (!head || !head->next) return head;

    PostNode *a;
    PostNode *b;

    splitList(head, &a, &b);

    a = mergeSortHot(a, incr);
    b = mergeSortHot(b, incr);

    return mergeHot(a, b, incr);
}

static PostNode *mergeSortNew(PostNode *head, boolean incr) {
    if (!head || !head->next) return head;

    PostNode *a;
    PostNode *b;

    splitList(head, &a, &b);

    a = mergeSortNew(a, incr);
    b = mergeSortNew(b, incr);

    return mergeNew(a, b, incr);
}

// Sorter (Hot) //
void sortListPostByHot(ListPost *L, boolean is_incr) {
    L->head = mergeSortHot(L->head, is_incr);
}

// Sorter (New) //
void sortListPostByNew(ListPost *L, boolean is_incr) {
    L->head = mergeSortNew(L->head, is_incr);
}