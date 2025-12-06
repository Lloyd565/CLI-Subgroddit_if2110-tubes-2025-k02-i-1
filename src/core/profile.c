#include <stdio.h>
#include "profile.h"
#include "social.h"
#include "postController.h"
#include "commentController.h"
void ShowUserProfile(UserList *users,
                     const char *viewerUsername,
                     const char *targetUsername)
{
    User *target = FindUserByUsername(users, targetUsername);
    if (target == NULL)
    {
        printf("Tidak ada pengguna dengan username %s. Harap periksa masukan Anda!\n", targetUsername);
        return;
    }

    int postCount = CountUserPost(target->id);
    int commentCount = CountUserComment(target->id);
    int followersCount = GetFollowersCount(targetUsername);
    int followingCount = GetFollowingCount(targetUsername);

    boolean viewerFollowsTarget = false;
    if (viewerUsername != NULL && targetUsername != NULL)
    {
        viewerFollowsTarget = IsUserFollowing(viewerUsername, targetUsername);
    }

    printf("USER PROFILE : %s\n", target->username);
    printf("---------------------\n\n");

    printf("ID              : %s\n", target->id);
    printf("Karma           : %d\n", target->karma);
    printf("Account Created : %s\n", target->created_at);
    printf("Posts           : %d\n", postCount);
    printf("Comments        : %d\n", commentCount);
    printf("Followers       : %d\n", followersCount);
    printf("Following       : %d\n\n", followingCount);

    if (viewerFollowsTarget)
    {
        printf("Anda mengikuti pengguna ini.\n\n");
    }
    ListPost lp = findPostsByIdUserId(target->id);
    sortListPostByNew(&lp, false);
    PostNode *p = lp.head;
    int i = 0;
    printf("Post Terbaru:\n");
    while (p != NULL && i < 3)
    {
        Post *post = p->post;
        printf("%d. [%s] %s (^%d) posted: %s\n", i + 1, post->subgroddit->name, post->title, post->upVote, post->created_at);
        p = p->next;
        i++;
    }
    printf("---------------------\n");
}

void HandleProfileCommand(const char *targetUsername)
{
    if (!isLoggedIn || currentUser == NULL)
    {
        printf("Anda harus login terlebih dahulu untuk melihat profil!\n");
        return;
    }

    ShowUserProfile(&userList, currentUser->username, targetUsername);
}
