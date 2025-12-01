#include <stdio.h>
#include "main.h"
#include "adt/boolean.h"
#include "adt/mesinkata.h"
#include "core/user.h"
#include "core/profile.h"
#include "core/save_load.h"
#include "core/comment.h"
#include "core/vote.h"
#include "adt/post.h"
#include "adt/CommentTree.h"
#include "adt/ListSubGroddit.h"
#include "adt/ListPost.h"
#include "utils/string.h"

/* ====== GLOBAL STATE ====== */
/* Note: userList, currentUser, isLoggedIn sudah didefinisikan di core/user.c */
ListSubGroddit *listSubGroddit;

/* ====== FUNCTION PROTOTYPES ====== */
void handleRegister();
void handleLogin();
void handleLogout();
void handleProfile();
void handlePost();
void handleViewPost();
void handleDeletePost();
void handleComment();
void handleReply();
void handleDeleteComment();
void handleVotePost();
void handleVoteComment();
void handleFollow();
void handleUnfollow();
void handleSave();
void handleLoad();
void printWelcomeMessage();
void printHelp();

/* ====== MAIN FUNCTION ====== */
int main() {
    /* Inisialisasi */
    CreateEmptyUserList(&userList);  /* userList sudah extern dari user.h */
    listSubGroddit = createListSubGroddit();
    
    printWelcomeMessage();
    
    /* Main loop */
    while (1) {
        printf(">> ");
        STARTWORD();
        
        if (EndWord || currentWord.Length == 0) {
            continue;
        }
        
        /* Parse command */
        if (isWordEqual(currentWord, StringToWord("REGISTER"))) {
            handleRegister();
        } else if (isWordEqual(currentWord, StringToWord("LOGIN"))) {
            handleLogin();
        } else if (isWordEqual(currentWord, StringToWord("LOGOUT"))) {
            handleLogout();
        } else if (isWordEqual(currentWord, StringToWord("PROFILE"))) {
            handleProfile();
        } else if (isWordEqual(currentWord, StringToWord("POST"))) {
            handlePost();
        } else if (isWordEqual(currentWord, StringToWord("VIEW_POST"))) {
            handleViewPost();
        } else if (isWordEqual(currentWord, StringToWord("DELETE_POST"))) {
            handleDeletePost();
        } else if (isWordEqual(currentWord, StringToWord("COMMENT"))) {
            handleComment();
        } else if (isWordEqual(currentWord, StringToWord("REPLY"))) {
            handleReply();
        } else if (isWordEqual(currentWord, StringToWord("DELETE_COMMENT"))) {
            handleDeleteComment();
        } else if (isWordEqual(currentWord, StringToWord("VOTE_POST"))) {
            handleVotePost();
        } else if (isWordEqual(currentWord, StringToWord("VOTE_COMMENT"))) {
            handleVoteComment();
        } else if (isWordEqual(currentWord, StringToWord("FOLLOW"))) {
            handleFollow();
        } else if (isWordEqual(currentWord, StringToWord("UNFOLLOW"))) {
            handleUnfollow();
        } else if (isWordEqual(currentWord, StringToWord("SAVE"))) {
            handleSave();
        } else if (isWordEqual(currentWord, StringToWord("LOAD"))) {
            handleLoad();
        } else if (isWordEqual(currentWord, StringToWord("QUIT"))) {
            printf("Anda telah keluar dari program Groddit.\n");
            break;
        } else if (isWordEqual(currentWord, StringToWord("HELP"))) {
            printHelp();
        } else {
            printf("Perintah tidak dikenali. Ketik HELP untuk melihat daftar perintah.\n");
        }
        
        printf("\n");
    }
    
    /* Cleanup */
    if (listSubGroddit != NULL) {
        destroyListSubGroddit(listSubGroddit);
    }
    
    return 0;
}

/* ====== COMMAND HANDLERS ====== */

void handleRegister() {
    if (isLoggedIn) {
        printf("Anda tidak dapat melakukan registrasi karena telah login sebagai %s\n",
               currentUser->username);
        return;
    }
    
    char uname[256];
    char pass[64];
    char err[128];
    
    printf("Masukkan username (akhiri dengan ';'):\n");
    STARTWORD();
    if (EndWord || currentWord.Length == 0) {
        printf("Username tidak boleh kosong.\n");
        return;
    }
    WordToCString(currentWord, uname, 256);
    
    if (!IsUsernameAvailable(&userList, uname)) {
        printf("Maaf, username %s sudah terdaftar :(. Harap pilih username yang lain.\n", uname);
        return;
    }
    
    printf("Masukkan kata sandi (akhiri dengan ';'):\n");
    STARTWORD();
    if (EndWord || currentWord.Length == 0) {
        printf("Password tidak boleh kosong.\n");
        return;
    }
    WordToCString(currentWord, pass, 64);
    
    if (RegisterUser(&userList, uname, pass, err, 128)) {
        printf("Akun dengan username %s berhasil didaftarkan!\n", uname);
        printf("Silahkan gunakan perintah LOGIN untuk mengakses fitur-fitur Groddit\n");
    } else {
        printf("Registrasi gagal: %s\n", err);
    }
}

void handleLogin() {
    if (isLoggedIn) {
        printf("Anda sudah login sebagai %s\n", currentUser->username);
        return;
    }
    
    char uname[256];
    char pass[64];
    char err[128];
    
    printf("Masukkan username (akhiri dengan ';'):\n");
    STARTWORD();
    if (EndWord || currentWord.Length == 0) {
        printf("Username tidak boleh kosong.\n");
        return;
    }
    WordToCString(currentWord, uname, 256);
    
    printf("Masukkan kata sandi (akhiri dengan ';'):\n");
    STARTWORD();
    if (EndWord || currentWord.Length == 0) {
        printf("Password tidak boleh kosong.\n");
        return;
    }
    WordToCString(currentWord, pass, 64);
    
    if (LoginUser(&userList, uname, pass, err, 128)) {
        /* currentUser dan isLoggedIn sudah di-set oleh LoginUser */
        printf("Login berhasil, selamat datang di Groddit!\n");
    } else {
        printf("%s\n", err);
    }
}

void handleLogout() {
    if (!isLoggedIn) {
        printf("Anda belum login! Masuk terlebih dahulu untuk dapat mengakses Groddit.\n");
        return;
    }
    
    LogoutUser();  /* LogoutUser sudah mengatur currentUser dan isLoggedIn */
    printf("Anda berhasil logout. Sampai jumpa di pertemuan berikutnya!\n");
}

void handleProfile() {
    if (!isLoggedIn) {
        printf("Anda belum login! Masuk terlebih dahulu untuk dapat mengakses Groddit.\n");
        return;
    }
    
    char targetUname[256];
    
    printf("Masukkan username yang ingin dilihat profilnya (akhiri dengan ';'):\n");
    STARTWORD();
    if (EndWord || currentWord.Length == 0) {
        printf("Username tidak boleh kosong.\n");
        return;
    }
    
    WordToCString(currentWord, targetUname, 256);
    ShowUserProfile(&userList, currentUser->username, targetUname);
}

void handlePost() {
    if (!isLoggedIn) {
        printf("Anda belum login! Masuk terlebih dahulu untuk dapat mengakses Groddit.\n");
        return;
    }
    
    char subgrodditName[256];
    char title[256];
    char content[2048];
    
    printf("Masukkan nama Subgroddit:\n");
    STARTWORD();
    if (EndWord || currentWord.Length == 0) {
        printf("Nama Subgroddit tidak boleh kosong.\n");
        return;
    }
    WordToCString(currentWord, subgrodditName, 256);
    
    SubGroddit *sub = findSubGrodditByName(listSubGroddit, subgrodditName);
    if (sub == NULL) {
        printf("Subgroddit %s tidak ditemukan.\n", subgrodditName);
        return;
    }
    
    printf("Masukkan judul post:\n");
    STARTWORD();
    if (EndWord || currentWord.Length == 0) {
        printf("Judul tidak boleh kosong.\n");
        return;
    }
    WordToCString(currentWord, title, 256);
    
    printf("Masukkan konten post:\n");
    STARTWORD();
    if (EndWord || currentWord.Length == 0) {
        printf("Konten tidak boleh kosong.\n");
        return;
    }
    WordToCString(currentWord, content, 2048);
    
    /* Generate post ID */
    char postId[5];
    int postCount = 0;
    SubGrodditNode *currSub = listSubGroddit->head;
    while (currSub != NULL) {
        PostNode *currPost = currSub->sub->posts.head;
        while (currPost != NULL) {
            postCount++;
            currPost = currPost->next;
        }
        currSub = currSub->next;
    }
    snprintf(postId, sizeof(postId), "P%03d", postCount + 1);
    
    Post *newPost = createPost(content, postId, title, currentUser->id);
    if (newPost != NULL) {
        addPostToSubGroddit(sub, newPost);
        printf("Post berhasil dibuat dengan ID: %s\n", postId);
    } else {
        printf("Gagal membuat post.\n");
    }
}

void handleViewPost() {
    char postId[5];
    
    printf("Masukkan ID post yang ingin dilihat:\n");
    STARTWORD();
    if (EndWord || currentWord.Length == 0) {
        printf("ID post tidak boleh kosong.\n");
        return;
    }
    WordToCString(currentWord, postId, 5);
    
    /* Cari post di semua subgroddit */
    Post *targetPost = NULL;
    SubGrodditNode *currSub = listSubGroddit->head;
    
    while (currSub != NULL && targetPost == NULL) {
        targetPost = findPostInSubGroddit(currSub->sub, postId);
        currSub = currSub->next;
    }
    
    if (targetPost != NULL) {
        displayPost(*targetPost);
    } else {
        printf("Post dengan ID %s tidak ditemukan.\n", postId);
    }
}

void handleDeletePost() {
    if (!isLoggedIn) {
        printf("Anda belum login! Masuk terlebih dahulu untuk dapat mengakses Groddit.\n");
        return;
    }
    
    char postId[5];
    
    printf("Masukkan ID post yang ingin dihapus:\n");
    STARTWORD();
    if (EndWord || currentWord.Length == 0) {
        printf("ID post tidak boleh kosong.\n");
        return;
    }
    WordToCString(currentWord, postId, 5);
    
    /* Cari post di semua subgroddit */
    Post *targetPost = NULL;
    SubGrodditNode *targetSub = NULL;
    SubGrodditNode *currSub = listSubGroddit->head;
    
    while (currSub != NULL && targetPost == NULL) {
        targetPost = findPostInSubGroddit(currSub->sub, postId);
        if (targetPost != NULL) {
            targetSub = currSub;
        }
        currSub = currSub->next;
    }
    
    if (targetPost == NULL) {
        printf("Post dengan ID %s tidak ditemukan.\n", postId);
        return;
    }
    
    /* Cek apakah user adalah author */
    if (str_equal(targetPost->author, currentUser->id)) {
        if (deletePostByID(&targetSub->sub->posts, postId)) {
            printf("Post dengan ID %s berhasil dihapus.\n", postId);
        } else {
            printf("Gagal menghapus post.\n");
        }
    } else {
        printf("Anda tidak memiliki izin untuk menghapus post ini.\n");
    }
}

void handleComment() {
    if (!isLoggedIn) {
        printf("Anda belum login! Masuk terlebih dahulu untuk dapat mengakses Groddit.\n");
        return;
    }
    
    char postId[5];
    char commentContent[2048];
    
    printf("Masukkan ID post:\n");
    STARTWORD();
    if (EndWord || currentWord.Length == 0) {
        printf("ID post tidak boleh kosong.\n");
        return;
    }
    WordToCString(currentWord, postId, 5);
    
    /* Cari post */
    Post *targetPost = NULL;
    SubGrodditNode *currSub = listSubGroddit->head;
    
    while (currSub != NULL && targetPost == NULL) {
        targetPost = findPostInSubGroddit(currSub->sub, postId);
        currSub = currSub->next;
    }
    
    if (targetPost == NULL) {
        printf("Post dengan ID %s tidak ditemukan.\n", postId);
        return;
    }
    
    printf("Masukkan isi komentar:\n");
    STARTWORD();
    if (EndWord || currentWord.Length == 0) {
        printf("Isi komentar tidak boleh kosong.\n");
        return;
    }
    WordToCString(currentWord, commentContent, 2048);
    
    postComment(targetPost->root, -1, commentContent);
    printf("Komentar berhasil ditambahkan.\n");
}

void handleReply() {
    if (!isLoggedIn) {
        printf("Anda belum login! Masuk terlebih dahulu untuk dapat mengakses Groddit.\n");
        return;
    }
    
    char postId[5];
    int parentCommentId;
    char replyContent[2048];
    
    printf("Masukkan ID post:\n");
    STARTWORD();
    if (EndWord || currentWord.Length == 0) {
        printf("ID post tidak boleh kosong.\n");
        return;
    }
    WordToCString(currentWord, postId, 5);
    
    /* Cari post */
    Post *targetPost = NULL;
    SubGrodditNode *currSub = listSubGroddit->head;
    
    while (currSub != NULL && targetPost == NULL) {
        targetPost = findPostInSubGroddit(currSub->sub, postId);
        currSub = currSub->next;
    }
    
    if (targetPost == NULL) {
        printf("Post dengan ID %s tidak ditemukan.\n", postId);
        return;
    }
    
    printf("Masukkan ID komentar yang ingin dibalas:\n");
    STARTWORD();
    if (EndWord || currentWord.Length == 0) {
        printf("ID komentar tidak boleh kosong.\n");
        return;
    }
    parentCommentId = WordToInt(currentWord);
    
    printf("Masukkan isi balasan:\n");
    STARTWORD();
    if (EndWord || currentWord.Length == 0) {
        printf("Isi balasan tidak boleh kosong.\n");
        return;
    }
    WordToCString(currentWord, replyContent, 2048);
    
    postComment(targetPost->root, parentCommentId, replyContent);
    printf("Balasan berhasil ditambahkan.\n");
}

void handleDeleteComment() {
    if (!isLoggedIn) {
        printf("Anda belum login! Masuk terlebih dahulu untuk dapat mengakses Groddit.\n");
        return;
    }
    
    char postId[5];
    int commentId;
    
    printf("Masukkan ID post:\n");
    STARTWORD();
    if (EndWord || currentWord.Length == 0) {
        printf("ID post tidak boleh kosong.\n");
        return;
    }
    WordToCString(currentWord, postId, 5);
    
    /* Cari post */
    Post *targetPost = NULL;
    SubGrodditNode *currSub = listSubGroddit->head;
    
    while (currSub != NULL && targetPost == NULL) {
        targetPost = findPostInSubGroddit(currSub->sub, postId);
        currSub = currSub->next;
    }
    
    if (targetPost == NULL) {
        printf("Post dengan ID %s tidak ditemukan.\n", postId);
        return;
    }
    
    printf("Masukkan ID komentar yang ingin dihapus:\n");
    STARTWORD();
    if (EndWord || currentWord.Length == 0) {
        printf("ID komentar tidak boleh kosong.\n");
        return;
    }
    commentId = WordToInt(currentWord);
    
    deleteComment(targetPost->root, commentId);
    printf("Komentar dengan ID %d berhasil dihapus.\n", commentId);
}

void handleVotePost() {
    if (!isLoggedIn) {
        printf("Anda belum login! Masuk terlebih dahulu untuk dapat mengakses Groddit.\n");
        return;
    }
    
    char postId[5];
    char voteType[10];
    
    printf("Masukkan ID post:\n");
    STARTWORD();
    if (EndWord || currentWord.Length == 0) {
        printf("ID post tidak boleh kosong.\n");
        return;
    }
    WordToCString(currentWord, postId, 5);
    
    /* Cari post */
    Post *targetPost = NULL;
    SubGrodditNode *currSub = listSubGroddit->head;
    
    while (currSub != NULL && targetPost == NULL) {
        targetPost = findPostInSubGroddit(currSub->sub, postId);
        currSub = currSub->next;
    }
    
    if (targetPost == NULL) {
        printf("Post dengan ID %s tidak ditemukan.\n", postId);
        return;
    }
    
    printf("Masukkan jenis vote (UP/DOWN/UNVOTE):\n");
    STARTWORD();
    if (EndWord || currentWord.Length == 0) {
        printf("Jenis vote tidak boleh kosong.\n");
        return;
    }
    WordToCString(currentWord, voteType, 10);
    
    if (str_equal(voteType, "UP")) {
        upVotePost(targetPost, currentUser->id);
        printf("Upvote berhasil diberikan.\n");
    } else if (str_equal(voteType, "DOWN")) {
        downVotePost(targetPost, currentUser->id);
        printf("Downvote berhasil diberikan.\n");
    } else if (str_equal(voteType, "UNVOTE")) {
        /* Cek apakah user sudah vote sebelumnya */
        int postIdInt = WordToInt(StringToWord(postId + 1)); /* Skip 'P' */
        boolean hasVoted = isVoted(currentUser->id, postIdInt, POST_TYPE);
        if (hasVoted) {
            if (unvote(currentUser->id, postIdInt, POST_TYPE)) {
                /* Update vote count - perlu cek apakah sebelumnya upvote atau downvote */
                /* Untuk sementara, kita akan mengurangi yang lebih besar */
                /* TODO: Implementasi yang lebih baik untuk tracking vote type */
                if (targetPost->upVote > 0) {
                    targetPost->upVote--;
                } else if (targetPost->downVote > 0) {
                    targetPost->downVote--;
                }
                printf("Unvote berhasil dilakukan.\n");
            } else {
                printf("Gagal melakukan unvote.\n");
            }
        } else {
            printf("Anda belum memberikan vote pada post ini.\n");
        }
    } else {
        printf("Jenis vote tidak valid. Gunakan UP, DOWN, atau UNVOTE.\n");
    }
}

void handleVoteComment() {
    if (!isLoggedIn) {
        printf("Anda belum login! Masuk terlebih dahulu untuk dapat mengakses Groddit.\n");
        return;
    }
    
    char postId[5];
    int commentId;
    char voteType[10];
    
    printf("Masukkan ID post:\n");
    STARTWORD();
    if (EndWord || currentWord.Length == 0) {
        printf("ID post tidak boleh kosong.\n");
        return;
    }
    WordToCString(currentWord, postId, 5);
    
    /* Cari post */
    Post *targetPost = NULL;
    SubGrodditNode *currSub = listSubGroddit->head;
    
    while (currSub != NULL && targetPost == NULL) {
        targetPost = findPostInSubGroddit(currSub->sub, postId);
        currSub = currSub->next;
    }
    
    if (targetPost == NULL) {
        printf("Post dengan ID %s tidak ditemukan.\n", postId);
        return;
    }
    
    printf("Masukkan ID komentar:\n");
    STARTWORD();
    if (EndWord || currentWord.Length == 0) {
        printf("ID komentar tidak boleh kosong.\n");
        return;
    }
    commentId = WordToInt(currentWord);
    
    printf("Masukkan jenis vote (UP/DOWN/UNVOTE):\n");
    STARTWORD();
    if (EndWord || currentWord.Length == 0) {
        printf("Jenis vote tidak boleh kosong.\n");
        return;
    }
    WordToCString(currentWord, voteType, 10);
    
    if (str_equal(voteType, "UP")) {
        if (upvoteComment(targetPost, commentId, currentUser->id)) {
            printf("Upvote berhasil diberikan.\n");
        } else {
            printf("Gagal memberikan upvote.\n");
        }
    } else if (str_equal(voteType, "DOWN")) {
        if (downvoteComment(targetPost, commentId, currentUser->id)) {
            printf("Downvote berhasil diberikan.\n");
        } else {
            printf("Gagal memberikan downvote.\n");
        }
    } else if (str_equal(voteType, "UNVOTE")) {
        if (unvoteComment(targetPost, commentId, currentUser->id)) {
            printf("Unvote berhasil dilakukan.\n");
        } else {
            printf("Gagal melakukan unvote.\n");
        }
    } else {
        printf("Jenis vote tidak valid. Gunakan UP, DOWN, atau UNVOTE.\n");
    }
}

void handleFollow() {
    if (!isLoggedIn) {
        printf("Anda belum login! Masuk terlebih dahulu untuk dapat mengakses Groddit.\n");
        return;
    }
    
    char targetUsername[256];
    
    printf("Masukkan username yang ingin diikuti:\n");
    STARTWORD();
    if (EndWord || currentWord.Length == 0) {
        printf("Username tidak boleh kosong.\n");
        return;
    }
    WordToCString(currentWord, targetUsername, 256);
    
    /* TODO: Implement follow functionality */
    printf("Fitur follow belum diimplementasikan.\n");
}

void handleUnfollow() {
    if (!isLoggedIn) {
        printf("Anda belum login! Masuk terlebih dahulu untuk dapat mengakses Groddit.\n");
        return;
    }
    
    char targetUsername[256];
    
    printf("Masukkan username yang ingin di-unfollow:\n");
    STARTWORD();
    if (EndWord || currentWord.Length == 0) {
        printf("Username tidak boleh kosong.\n");
        return;
    }
    WordToCString(currentWord, targetUsername, 256);
    
    /* TODO: Implement unfollow functionality */
    printf("Fitur unfollow belum diimplementasikan.\n");
}

void handleSave() {
    char folderName[256];
    SAVE(&userList, listSubGroddit, currentUser, folderName);
}

void handleLoad() {
    LOAD(&userList, listSubGroddit, currentUser);
    /* currentUser akan tetap sama setelah load jika masih login */
}

void printWelcomeMessage() {
    printf("╔════════════════════════════════════════════════════════════╗\n");
    printf("║                                                            ║\n");
    printf("║              SELAMAT DATANG DI GRODDIT                     ║\n");
    printf("║                                                            ║\n");
    printf("║         Gro's Digital Discussion Terminal                   ║\n");
    printf("║                                                            ║\n");
    printf("╚════════════════════════════════════════════════════════════╝\n");
    printf("\n");
    printf("Ketik HELP untuk melihat daftar perintah yang tersedia.\n");
    printf("\n");
}

void printHelp() {
    printf("╔════════════════════════════════════════════════════════════╗\n");
    printf("║                    DAFTAR PERINTAH                        ║\n");
    printf("╠════════════════════════════════════════════════════════════╣\n");
    printf("║ Perintah Pengguna:                                         ║\n");
    printf("║   REGISTER          - Daftar akun baru                      ║\n");
    printf("║   LOGIN             - Masuk ke akun                        ║\n");
    printf("║   LOGOUT            - Keluar dari akun                     ║\n");
    printf("║   PROFILE           - Lihat profil pengguna                ║\n");
    printf("╠════════════════════════════════════════════════════════════╣\n");
    printf("║ Perintah Post:                                             ║\n");
    printf("║   POST              - Buat post baru                       ║\n");
    printf("║   VIEW_POST         - Lihat post                            ║\n");
    printf("║   DELETE_POST       - Hapus post                            ║\n");
    printf("╠════════════════════════════════════════════════════════════╣\n");
    printf("║ Perintah Komentar:                                         ║\n");
    printf("║   COMMENT           - Tambah komentar ke post               ║\n");
    printf("║   REPLY             - Balas komentar                        ║\n");
    printf("║   DELETE_COMMENT    - Hapus komentar                        ║\n");
    printf("╠════════════════════════════════════════════════════════════╣\n");
    printf("║ Perintah Vote:                                             ║\n");
    printf("║   VOTE_POST         - Vote post (UP/DOWN/UNVOTE)           ║\n");
    printf("║   VOTE_COMMENT      - Vote komentar (UP/DOWN/UNVOTE)        ║\n");
    printf("╠════════════════════════════════════════════════════════════╣\n");
    printf("║ Perintah Sosial:                                           ║\n");
    printf("║   FOLLOW            - Ikuti pengguna                        ║\n");
    printf("║   UNFOLLOW          - Berhenti ikuti pengguna               ║\n");
    printf("╠════════════════════════════════════════════════════════════╣\n");
    printf("║ Perintah Sistem:                                           ║\n");
    printf("║   SAVE              - Simpan data ke folder                 ║\n");
    printf("║   LOAD              - Muat data dari folder                 ║\n");
    printf("║   QUIT              - Keluar dari program                  ║\n");
    printf("║   HELP              - Tampilkan bantuan ini                ║\n");
    printf("╚════════════════════════════════════════════════════════════╝\n");
}
