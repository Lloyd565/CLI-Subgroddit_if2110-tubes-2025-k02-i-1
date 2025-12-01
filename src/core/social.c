#include <stdio.h>
#include <stdlib.h>
#include "social.h"
#include "adt/boolean.h"
#include "utils/string.h"

Graph socialGraph;

void InitSocialGraph(int maxUsers){
    CreateGraph(&socialGraph, maxUsers);
}

static int getUserIndexByUsername(const char *username) {
    UserAddress p = userList.first;
    int index = 0;
    
    while (p != NULL) {
        if (str_equal(p->info.username, username)) {
            return index;
        }
        p = p->next;
        index++;
    }
    return -1;
}

static int getUserIndexById(const char *userId) {
    UserAddress p = userList.first;
    int index = 0;
    
    while (p != NULL) {
        if (str_equal(p->info.id, userId)) {
            return index;
        }
        p = p->next;
        index++;
    }
    return -1;
}

static const char* getUsernameByIndex(int index) {
    UserAddress p = userList.first;
    int i = 0;
    
    while (p != NULL && i < index) {
        p = p->next;
        i++;
    }
    
    if (p != NULL) {
        return p->info.username;
    }
    return NULL;
}