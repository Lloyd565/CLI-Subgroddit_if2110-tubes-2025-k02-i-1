#include <stdio.h>
#include <stdlib.h>
#include "social.h"
#include "adt/boolean.h"
#include "utils/string.h"

Graph socialGraph;

void InitSocialGraph(int maxUsers)
{
    CreateGraph(&socialGraph, maxUsers);
}

static int getUserIndexByUsername(const char *username)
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

static int getUserIndexById(const char *userId)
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

static const char *getUsernameByIndex(int index)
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
    printf("═══════════════════════════════════\n");
    printf("Pengikut %s:\n", username);
    printf("═══════════════════════════════════\n");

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
    printf("═══════════════════════════════════\n\n");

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
    printf("═══════════════════════════════════\n");
    printf("%s mengikuti:\n", username);
    printf("═══════════════════════════════════\n");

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
    printf("═══════════════════════════════════\n\n");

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

boolean SaveSocialData(const char *filename)
{
    FILE *f = fopen(filename, "w");
    if (f == NULL)
    {
        return false;
    }

    fprintf(f, "user_id,following_id\n");

    UserAddress p = userList.first;
    int userIdx = 0;

    while (p != NULL)
    {
        int count = 0;
        int *following = getFollowing(socialGraph, userIdx, &count);

        int i;
        for (i = 0; i < count; i++)
        {
            const char *followingName = getUsernameByIndex(following[i]);
            if (followingName != NULL)
            {
                User *followingUser = FindUserByUsername(&userList, followingName);
                if (followingUser != NULL)
                {
                    fprintf(f, "%s,%s\n", p->info.id, followingUser->id);
                }
            }
        }

        if (following != NULL)
        {
            free(following);
        }

        p = p->next;
        userIdx++;
    }

    fclose(f);
    return true;
}

boolean LoadSocialData(const char *filename)
{
    FILE *f = fopen(filename, "r");
    if (f == NULL)
    {
        return false;
    }

    char line[512];

    if (fgets(line, sizeof(line), f) == NULL)
    {
        fclose(f);
        return false;
    }

    while (fgets(line, sizeof(line), f) != NULL)
    {
        char userId[16];
        char followingId[16];

        if (sscanf(line, "%[^,],%s", userId, followingId) == 2)
        {
            int userIdx = getUserIndexById(userId);
            int followingIdx = getUserIndexById(followingId);

            if (userIdx != -1 && followingIdx != -1)
            {
                if (!isFollowing(socialGraph, userIdx, followingIdx))
                {
                    NodeGraphPtr newNode = (NodeGraphPtr)malloc(sizeof(NodeGraph));
                    newNode->userIndex = followingIdx;
                    newNode->next = socialGraph.adj[userIdx];
                    socialGraph.adj[userIdx] = newNode;

                    NodeGraphPtr newRevNode = (NodeGraphPtr)malloc(sizeof(NodeGraph));
                    newRevNode->userIndex = userIdx;
                    newRevNode->next = socialGraph.rev[followingIdx];
                    socialGraph.rev[followingIdx] = newRevNode;
                }
            }
        }
    }

    fclose(f);
    return true;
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
        printf("Anda berhasil mengikuti %s. \n", targetUsername);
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
        printf("Anda berhasil berhenti mengikuti %s.\n", targetUsername);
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