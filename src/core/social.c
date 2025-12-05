#include <stdio.h>
#include <stdlib.h>
#include "social.h"
#include "../boolean.h"
#include "../utils/string.h"
#include "../adt/mesinkata.h"

Graph socialGraph;

void InitSocialGraph(int maxUsers)
{
    CreateGraph(&socialGraph, maxUsers);
}

int getUserIndexByUsername(const char *username)
{
    UserAddress p = userList.first;
    int index = 0;

    while (p != NULL)
    {
        if (str_equal(p->info.username, username))
        {
            return index;
        }
        p = p->next;
        index++;
    }
    return -1;
}

int getUserIndexById(const char *userId)
{
    UserAddress p = userList.first;
    int index = 0;

    while (p != NULL)
    {
        if (str_equal(p->info.id, userId))
        {
            return index;
        }
        p = p->next;
        index++;
    }
    return -1;
}

const char *getUsernameByIndex(int index)
{
    UserAddress p = userList.first;
    int i = 0;

    while (p != NULL && i < index)
    {
        p = p->next;
        i++;
    }

    if (p != NULL)
    {
        return p->info.username;
    }
    return NULL;
}

boolean FollowUser(const char *followerUsername, const char *targetUsername, char *errorMsg, int errorSize)
{

    if (!isLoggedIn)
    {
        if (errorMsg)
            str_copy(errorMsg, "Anda harus login terlebih dahulu!", errorSize);
        return false;
    }

    if (str_equal(followerUsername, targetUsername))
    {
        if (errorMsg)
            str_copy(errorMsg, "Anda tidak dapat mengikuti diri sendiri!", errorSize);
        return false;
    }

    User *target = FindUserByUsername(&userList, targetUsername);
    if (target == NULL)
    {
        if (errorMsg)
        {
            char temp[512];
            sprintf(temp, "Pengguna dengan username %s tidak ditemukan!", targetUsername);
            str_copy(errorMsg, temp, errorSize);
        }
        return false;
    }

    int followerIdx = getUserIndexByUsername(followerUsername);
    int targetIdx = getUserIndexByUsername(targetUsername);

    if (followerIdx == -1 || targetIdx == -1)
    {
        if (errorMsg)
            str_copy(errorMsg, "Terjadi kesalahan dalam sistem!", errorSize);
        return false;
    }

    if (isFollowing(socialGraph, followerIdx, targetIdx))
    {
        if (errorMsg)
        {
            char temp[512];
            sprintf(temp, "Anda sudah mengikuti %s.", targetUsername);
            str_copy(errorMsg, temp, errorSize);
        }
        return false;
    }

    addFollow(&socialGraph, followerIdx, targetIdx);

    if (errorMsg)
        str_copy(errorMsg, "", errorSize);
    return true;
}

boolean UnfollowUser(const char *followerUsername, const char *targetUsername, char *errorMsg, int errorSize)
{

    if (!isLoggedIn)
    {
        if (errorMsg)
            str_copy(errorMsg, "Anda harus login terlebih dahulu!", errorSize);
        return false;
    }

    if (str_equal(followerUsername, targetUsername))
    {
        if (errorMsg)
            str_copy(errorMsg, "Anda tidak dapat berhenti mengikuti diri sendiri!", errorSize);
        return false;
    }

    User *target = FindUserByUsername(&userList, targetUsername);
    if (target == NULL)
    {
        if (errorMsg)
        {
            char temp[512];
            sprintf(temp, "Pengguna dengan username %s tidak ditemukan!", targetUsername);
            str_copy(errorMsg, temp, errorSize);
        }
        return false;
    }

    int followerIdx = getUserIndexByUsername(followerUsername);
    int targetIdx = getUserIndexByUsername(targetUsername);

    if (followerIdx == -1 || targetIdx == -1)
    {
        if (errorMsg)
            str_copy(errorMsg, "Terjadi kesalahan dalam sistem!", errorSize);
        return false;
    }

    if (!isFollowing(socialGraph, followerIdx, targetIdx))
    {
        if (errorMsg)
        {
            char temp[512];
            sprintf(temp, "Anda tidak sedang mengikuti %s.", targetUsername);
            str_copy(errorMsg, temp, errorSize);
        }
        return false;
    }

    unfollow(&socialGraph, followerIdx, targetIdx);

    if (errorMsg)
        str_copy(errorMsg, "", errorSize);
    return true;
}

void ShowFollowers(const char *username)
{
    if (!isLoggedIn)
    {
        printf("Anda harus login terlebih dahulu!\n");
        return;
    }

    User *target = FindUserByUsername(&userList, username);
    if (target == NULL)
    {
        printf("Pengguna dengan username %s tidak ditemukan!\n", username);
        return;
    }

    int targetIdx = getUserIndexByUsername(username);
    if (targetIdx == -1)
    {
        printf("Terjadi kesalahan dalam sistem!\n");
        return;
    }

    int count = 0;
    int *followers = getFollowers(socialGraph, targetIdx, &count);

    printf("\n");
    printf("===================================\n");
    printf("Pengikut %s:\n", username);
    printf("===================================\n");

    if (count == 0)
    {
        printf("%s belum memiliki pengikut.\n", username);
    }
    else
    {
        int i;
        for (i = 0; i < count; i++)
        {
            const char *followerName = getUsernameByIndex(followers[i]);
            if (followerName != NULL)
            {
                printf("%d. %s\n", i + 1, followerName);
            }
        }
    }
    printf("===================================\n\n");

    if (followers != NULL)
    {
        free(followers);
    }
}

void ShowFollowing(const char *username)
{
    if (!isLoggedIn)
    {
        printf("Anda harus login terlebih dahulu!\n");
        return;
    }

    User *target = FindUserByUsername(&userList, username);
    if (target == NULL)
    {
        printf("Pengguna dengan username %s tidak ditemukan!\n", username);
        return;
    }

    int targetIdx = getUserIndexByUsername(username);
    if (targetIdx == -1)
    {
        printf("Terjadi kesalahan dalam sistem!\n");
        return;
    }

    int count = 0;
    int *following = getFollowing(socialGraph, targetIdx, &count);

    printf("\n");
    printf("===================================\n");
    printf("%s mengikuti:\n", username);
    printf("===================================\n");

    if (count == 0)
    {
        printf("%s belum mengikuti siapa pun.\n", username);
    }
    else
    {
        int i;
        for (i = 0; i < count; i++)
        {
            const char *followingName = getUsernameByIndex(following[i]);
            if (followingName != NULL)
            {
                printf("%d. %s\n", i + 1, followingName);
            }
        }
    }
    printf("===================================\n\n");

    if (following != NULL)
    {
        free(following);
    }
}

int GetFollowersCount(const char *username)
{
    int targetIdx = getUserIndexByUsername(username);
    if (targetIdx == -1)
    {
        return 0;
    }

    int count = 0;
    int *followers = getFollowers(socialGraph, targetIdx, &count);

    if (followers != NULL)
    {
        free(followers);
    }

    return count;
}

int GetFollowingCount(const char *username)
{
    int targetIdx = getUserIndexByUsername(username);
    if (targetIdx == -1)
    {
        return 0;
    }

    int count = 0;
    int *following = getFollowing(socialGraph, targetIdx, &count);

    if (following != NULL)
    {
        free(following);
    }

    return count;
}

boolean IsUserFollowing(const char *follower, const char *target)
{
    int followerIdx = getUserIndexByUsername(follower);
    int targetIdx = getUserIndexByUsername(target);

    if (followerIdx == -1 || targetIdx == -1)
    {
        return false;
    }
    return isFollowing(socialGraph, followerIdx, targetIdx);
}

void HandleFollowCommand(const char *targetUsername)
{
    if (!isLoggedIn || currentUser == NULL)
    {
        printf("Anda harus login terlebih dahulu\n");
        return;
    }

    char errorMsg[512];
    boolean success = FollowUser(currentUser->username, targetUsername, errorMsg, sizeof(errorMsg));

    if (success)
    {
        printf("%s is now following %s.\n", currentUser->username, targetUsername);
    }
    else
    {
        printf("%s\n", errorMsg);
    }
}

void HandleUnfollowCommand(const char *targetUsername)
{
    if (!isLoggedIn || currentUser == NULL)
    {
        printf("Anda harus login terlebih dahulu!\n");
        return;
    }

    char errorMsg[512];
    boolean success = UnfollowUser(currentUser->username, targetUsername, errorMsg, sizeof(errorMsg));

    if (success)
    {
        printf("%s has unfollowed %s.\n", currentUser->username, targetUsername);
    }
    else
    {
        printf("%s\n", errorMsg);
    }
}

void HandleFollowersCommand(const char *targetUsername)
{
    ShowFollowers(targetUsername);
}

void HandleFollowingCommand(const char *targetUsername)
{
    ShowFollowing(targetUsername);
}