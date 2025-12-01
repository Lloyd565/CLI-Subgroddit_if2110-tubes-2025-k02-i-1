#include <stdio.h>
#include "profile.h"

void ShowUserProfile(UserList *users,
                     const char *viewerUsername,
                     const char *targetUsername)
{
    User *target = FindUserByUsername(users, targetUsername);
    if (target == NULL) {
        printf("Tidak ada pengguna dengan username %s. Harap periksa masukan Anda!\n",
               targetUsername);
        return;
    }

    int postCount      = 0;  /* TODO: ambil dari modul Post */
    int commentCount   = 0;  /* TODO: ambil dari modul Comment */
    int followersCount = 0;  /* TODO: dari modul Social/Graph */
    int followingCount = 0;  /* TODO: dari modul Social/Graph */

    /* TODO: cek dari modul Social apakah viewer mengikuti target */
    int viewerFollowsTarget = 0;  /* 0 = false, 1 = true */

    printf("USER PROFILE : %s\n", target->username);
    printf("---------------------\n\n");

    printf("ID              : %s\n", target->id);
    printf("Karma           : %d\n", target->karma);
    printf("Account Created : %s\n", target->created_at);
    printf("Posts           : %d\n", postCount);
    printf("Comments        : %d\n", commentCount);
    printf("Followers       : %d\n", followersCount);
    printf("Following       : %d\n\n", followingCount);

    if (viewerFollowsTarget) {
        printf("Anda mengikuti pengguna ini.\n\n");
    }

    printf("Post Terbaru:\n");
    printf("(Belum ada implementasi modul Post – TODO)\n");
    printf("---------------------\n");
}

void HandleProfileCommand(const char *targetUsername) {
    if (!isLoggedIn || currentUser == NULL) {
        printf("Anda harus login terlebih dahulu untuk melihat profil!\n");
        return;
    }
    
    ShowUserProfile(&userList, currentUser->username, targetUsername);
}