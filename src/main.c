#include <stdio.h>
#include "main.h"

void printWelcome()
{
    printf("═══════════════════════════════════════\n");
    printf("         Welcome to Groddit!\n");
    printf("═══════════════════════════════════════\n");
}

void printPrompt()
{
    if (isLoggedIn && currentUser != NULL)
    {
        printf("\n>> [%s] ", currentUser->username);
    }
    else
    {
        printf("\n>> ");
    }
}

void printHelp()
{
    printf("\n═══════════════════════════════════════\n");
    printf("Daftar Perintah:\n");
    printf("═══════════════════════════════════════\n");
    if (!isLoggedIn)
    {
        printf("REGISTER : Daftar akun baru\n");
        printf("LOGIN    : Masuk ke akun\n");
        printf("LOAD     : Muat konfigurasi\n");
    }
    else
    {
        printf("LOGOUT               : Keluar dari akun\n");
        printf("PROFILE [username]   : Lihat profil pengguna\n");

        printf("\nPost:\n");
        printf("POST                  : Buat post baru\n");
        printf("VIEW_POST [id]        : Lihat detail post\n");
        printf("DELETE_POST [id]      : Hapus post\n");

        printf("\nSubgroddit:\n");
        printf("CREATE_SUBGRODDIT [name] : Buat subgroddit baru\n");
        printf("VIEW_SUBGRODDIT [name] [mode] [order] : Lihat subgroddit\n");

        printf("\nComment:\n");
        printf("COMMENT [post_id] [comment_id] : Buat komentar\n");
        printf("DELETE_COMMENT [post_id] [comment_id] : Hapus komentar\n");

        printf("\nVoting:\n");
        printf("UPVOTE_POST [id]      : Upvote post\n");
        printf("DOWNVOTE_POST [id]    : Downvote post\n");
        printf("UNDO_VOTE_POST [id]   : Batalkan vote post\n");
        printf("UPVOTE_COMMENT [post_id] [comment_id] : Upvote komentar\n");
        printf("DOWNVOTE_COMMENT [post_id] [comment_id] : Downvote komentar\n");
        printf("UNDO_VOTE_COMMENT [post_id] [comment_id] : Batalkan vote komentar\n");

        printf("\nSocial:\n");
        printf("FOLLOW [username]     : Ikuti pengguna\n");
        printf("UNFOLLOW [username]   : Berhenti mengikuti\n");
        printf("FOLLOWERS [username]  : Lihat pengikut\n");
        printf("FOLLOWING [username]  : Lihat yang diikuti\n");

        printf("\nSave:\n");
        printf("SAVE                  : Simpan data\n");
    }
    printf("\nQUIT : Keluar dari program\n");
    printf("HELP : Tampilkan bantuan\n");
    printf("═══════════════════════════════════════\n");
}

void wordToCString(Word w, char *str, int maxLen);

void updateCounters(ListSubGroddit *l);

void handleRegister();

void handleLogin();

void handlePost();

void handleViewPost(char *postId);

void handleDeletePost(char *postId);

void handleCreateSubgroddit(char *name);

void handleViewSubgroddit(char *name, char *mode, char *order);

void handleComment(char *postId, int commentId);

void handleDeleteComment(char *postId, int commentId);

void handleUpvotePost(char *postId);

int main()
{
}