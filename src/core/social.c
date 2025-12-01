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

boolean FollowUser(const char *followerUsername, const char *targetUsername, char *errorMsg, int errorSize) {
    
    if (!isLoggedIn) {
        if (errorMsg) str_copy(errorMsg, "Anda harus login terlebih dahulu!", errorSize);
        return false;
    }
    
    if (str_equal(followerUsername, targetUsername)) {
        if (errorMsg) str_copy(errorMsg, "Anda tidak dapat mengikuti diri sendiri!", errorSize);
        return false;
    }
    
    User *target = FindUserByUsername(&userList, targetUsername);
    if (target == NULL) {
        if (errorMsg) {
            char temp[512];
            sprintf(temp, "Pengguna dengan username %s tidak ditemukan!", targetUsername);
            str_copy(errorMsg, temp, errorSize);
        }
        return false;
    }
    
    int followerIdx = getUserIndexByUsername(followerUsername);
    int targetIdx = getUserIndexByUsername(targetUsername);
    
    if (followerIdx == -1 || targetIdx == -1) {
        if (errorMsg) str_copy(errorMsg, "Terjadi kesalahan dalam sistem!", errorSize);
        return false;
    }
    
    if (isFollowing(socialGraph, followerIdx, targetIdx)) {
        if (errorMsg) {
            char temp[512];
            sprintf(temp, "Anda sudah mengikuti %s.", targetUsername);
            str_copy(errorMsg, temp, errorSize);
        }
        return false;
    }
    
    addFollow(&socialGraph, followerIdx, targetIdx);
    
    if (errorMsg) str_copy(errorMsg, "", errorSize);
    return true;
}

boolean UnfollowUser(const char *followerUsername, const char *targetUsername, char *errorMsg, int errorSize) {
    
    if (!isLoggedIn) {
        if (errorMsg) str_copy(errorMsg, "Anda harus login terlebih dahulu!", errorSize);
        return false;
    }
    
    if (str_equal(followerUsername, targetUsername)) {
        if (errorMsg) str_copy(errorMsg, "Anda tidak dapat berhenti mengikuti diri sendiri!", errorSize);
        return false;
    }
    
    User *target = FindUserByUsername(&userList, targetUsername);
    if (target == NULL) {
        if (errorMsg) {
            char temp[512];
            sprintf(temp, "Pengguna dengan username %s tidak ditemukan!", targetUsername);
            str_copy(errorMsg, temp, errorSize);
        }
        return false;
    }
    
    int followerIdx = getUserIndexByUsername(followerUsername);
    int targetIdx = getUserIndexByUsername(targetUsername);
    
    if (followerIdx == -1 || targetIdx == -1) {
        if (errorMsg) str_copy(errorMsg, "Terjadi kesalahan dalam sistem!", errorSize);
        return false;
    }
    
    if (!isFollowing(socialGraph, followerIdx, targetIdx)) {
        if (errorMsg) {
            char temp[512];
            sprintf(temp, "Anda tidak sedang mengikuti %s.", targetUsername);
            str_copy(errorMsg, temp, errorSize);
        }
        return false;
    }
    
    unfollow(&socialGraph, followerIdx, targetIdx);
    
    if (errorMsg) str_copy(errorMsg, "", errorSize);
    return true;
}