#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "main.h"

int main()
{
    // Initialize system
    initializeSystem();

    // Show welcome message and do initial load
    performInitialLoad();

    // Main command loop
    Word cmd;
    Word argv[MAX_COMMAND_ARGS];
    int argc;

    while (1)
    {
        printf("\n>> ");
        ReadCommandWord(&cmd, &argc, argv, MAX_COMMAND_ARGS);

        if (cmd.Length == 0)
        {
            if (currentChar == EOF)
                break;
            continue;
        }

        // Process commands
        if (isWordEqual(cmd, StringToWord("QUIT")))
        {
            printf("Anda telah keluar dari program Groddit.\n");
            break;
        }
        else if (isWordEqual(cmd, StringToWord("REGISTER")))
        {
            if (isLoggedIn)
            {
                printf("Anda tidak dapat melakukan registrasi karena telah login sebagai %s\n", currentUser->username);
            }
            else
            {
                char username[MAX_USERNAME_LEN + 1];
                char password[MAX_PASSWORD_INPUT_LEN + 1];
                char errorMsg[500];

                printf("Masukkan username: ");
                ReadStringUntil(';');
                WordToString(currentWord, username);

                printf("Masukkan kata sandi: ");
                ReadStringUntil(';');
                WordToString(currentWord, password);

                if (RegisterUser(&userList, username, password, errorMsg, sizeof(errorMsg)))
                {
                    printf("Akun dengan username %s berhasil didaftarkan! Silahkan gunakan perintah LOGIN untuk mengakses fitur-fitur Groddit\n", username);
                }
                else
                {
                    printf("%s\n", errorMsg);
                }
            }
        }
        else if (isWordEqual(cmd, StringToWord("LOGIN")))
        {
            if (isLoggedIn)
            {
                printf("Anda sudah login sebagai %s\n", currentUser->username);
            }
            else
            {
                char username[MAX_USERNAME_LEN + 1];
                char password[MAX_PASSWORD_INPUT_LEN + 1];
                char errorMsg[500];

                printf("Masukkan username: ");
                ReadStringUntil(';');
                WordToString(currentWord, username);

                printf("Masukkan kata sandi: ");
                ReadStringUntil(';');
                WordToString(currentWord, password);

                if (LoginUser(&userList, username, password, errorMsg, sizeof(errorMsg)))
                {
                    printf("Login berhasil, selamat datang di Groddit!\n");
                    showMainMenu();
                }
                else
                {
                    printf("%s\n", errorMsg);
                }
            }
        }
        else if (isWordEqual(cmd, StringToWord("LOGOUT")))
        {
            if (!isLoggedIn)
            {
                printf("Anda belum login! Masuk terlebih dahulu untuk dapat mengakses Groddit.\n");
            }
            else
            {
                LogoutUser();
                printf("Anda berhasil logout. Sampai jumpa di pertemuan berikutnya!\n");
            }
        }
        else if (isWordEqual(cmd, StringToWord("PROFILE")))
        {
            if (!isLoggedIn)
            {
                printf("Anda belum login! Masuk terlebih dahulu untuk dapat mengakses Groddit.\n");
            }
            else
            {
                if (argc < 1)
                {
                    printf("Gunakan: PROFILE <username>;\n");
                }
                else
                {
                    char uname[MAX_USERNAME_LEN + 1];
                    WordToString(argv[0], uname);
                    ShowUserProfile(&userList, currentUser->username, uname);
                }
            }
        }
        else if (isWordEqual(cmd, StringToWord("POST")))
        {
            if (!isLoggedIn)
            {
                printf("Anda belum login! Masuk terlebih dahulu untuk dapat mengakses Groddit.\n");
            }
            else
            {
                if (currentChar == ';')
                    ADV();
                POST();
            }
        }
        else if (isWordEqual(cmd, StringToWord("VIEW_POST")))
        {
            if (!isLoggedIn)
            {
                printf("Anda belum login! Masuk terlebih dahulu untuk dapat mengakses Groddit.\n");
            }
            else
            {
                if (argc < 1)
                {
                    printf("Gunakan: VIEW_POST <post_id>;\n");
                }
                else
                {
                    char postId[64];
                    WordToString(argv[0], postId);
                    VIEW_POST(postId);
                }
            }
        }
        else if (isWordEqual(cmd, StringToWord("DELETE_POST")))
        {
            if (!isLoggedIn)
            {
                printf("Anda belum login! Masuk terlebih dahulu untuk dapat mengakses Groddit.\n");
            }
            else
            {
                if (argc < 1)
                {
                    printf("Gunakan: DELETE_POST <post_id>;");
                }
                else
                {
                    char postId[64];
                    WordToString(argv[0], postId);
                    DELETE_POST(postId);
                }
            }
        }
        else if (isWordEqual(cmd, StringToWord("CREATE_SUBGRODDIT")))
        {
            if (!isLoggedIn)
            {
                printf("Anda belum login! Masuk terlebih dahulu untuk dapat mengakses Groddit.\n");
            }
            else
            {
                if (argc < 1)
                {
                    printf("Gunakan: CREATE_SUBGRODDIT <nama_subgroddit>;\n");
                }
                else
                {
                    char subName[MAX_SUB_NAME];
                    WordToString(argv[0], subName);
                    CREATE_SUBGRODDIT(subName);
                }
            }
        }
        else if (isWordEqual(cmd, StringToWord("VIEW_SUBGRODDIT")))
        {
            if (!isLoggedIn)
            {
                printf("Anda belum login! Masuk terlebih dahulu untuk dapat mengakses Groddit.\n");
            }
            else
            {
                if (argc < 3)
                {
                    printf("Gunakan: VIEW_SUBGRODDIT <name> <mode> <order>\n");
                    printf("Mode: HOT atau NEW\n");
                    printf("Order: INCR atau DECR\n");
                }
                else
                {
                    char name[100];
                    char mode[10];
                    char order[10];

                    WordToString(argv[0], name);
                    WordToString(argv[1], mode);
                    WordToString(argv[2], order);

                    VIEW_SUBGRODDIT(name, mode, order);
                }
            }
        }
        else if (isWordEqual(cmd, StringToWord("COMMENT")))
        {
            if (!isLoggedIn)
            {
                printf("Anda belum login! Masuk terlebih dahulu untuk dapat mengakses Groddit.\n");
            }
            else
            {
                if (argc < 2)
                {
                    printf("Gunakan: COMMENT <post_id> <comment_id>\n");
                    printf("Gunakan -1 untuk komentar baru pada post\n");
                }
                else
                {
                    char postId[10];
                    int commentId;

                    WordToString(argv[0], postId);
                    commentId = WordToInt(argv[1]);
                    COMMENT(postId, commentId);
                }
            }
        }
        else if (isWordEqual(cmd, StringToWord("DELETE_COMMENT")))
        {
            if (!isLoggedIn)
            {
                printf("Anda belum login! Masuk terlebih dahulu untuk dapat mengakses Groddit.\n");
            }
            else
            {
                if (argc < 2)
                {
                    printf("Gunakan: DELETE_COMMENT <post_id> <comment_id>\n");
                }
                else
                {
                    char postId[10];
                    int commentId;

                    WordToString(argv[0], postId);
                    commentId = WordToInt(argv[1]);
                    DELETE_COMMENT(postId, commentId);
                }
            }
        }
        else if (isWordEqual(cmd, StringToWord("UPVOTE_POST")))
        {
            if (!isLoggedIn)
            {
                printf("Anda belum login! Masuk terlebih dahulu untuk dapat mengakses Groddit.\n");
            }
            else
            {
                if (argc < 1)
                {
                    printf("Gunakan: UPVOTE_POST <post_id>;\n");
                }
                else
                {
                    char postId[10];
                    WordToString(argv[0], postId);
                    UPVOTE_POST(postId);
                }
            }
        }
        else if (isWordEqual(cmd, StringToWord("DOWNVOTE_POST")))
        {
            if (!isLoggedIn)
            {
                printf("Anda belum login! Masuk terlebih dahulu untuk dapat mengakses Groddit.\n");
            }
            else
            {
                if (argc < 1)
                {
                    printf("Gunakan: DOWNVOTE_POST <post_id>\n");
                }
                else
                {
                    char postId[10];
                    WordToString(argv[0], postId);
                    DOWNVOTE_POST(postId);
                }
            }
        }
        else if (isWordEqual(cmd, StringToWord("UNDO_VOTE_POST")))
        {
            if (!isLoggedIn)
            {
                printf("Anda belum login! Masuk terlebih dahulu untuk dapat mengakses Groddit.\n");
            }
            else
            {
                if (argc < 1)
                {
                    printf("Gunakan: UNDO_VOTE_POST <post_id>\n");
                }
                else
                {
                    char postId[10];
                    WordToString(argv[0], postId);
                    UNDO_VOTE_POST(postId);
                }
            }
        }
        else if (isWordEqual(cmd, StringToWord("UPVOTE_COMMENT")))
        {
            if (!isLoggedIn)
            {
                printf("Anda belum login! Masuk terlebih dahulu untuk dapat mengakses Groddit.\n");
            }
            else
            {
                if (argc < 2)
                {
                    printf("Gunakan: UPVOTE_COMMENT <post_id> <comment_id>\n");
                }
                else
                {
                    char postId[10];
                    int commentId;

                    WordToString(argv[0], postId);
                    commentId = WordToInt(argv[1]);
                    UPVOTE_COMMENT(postId, commentId);
                }
            }
        }
        else if (isWordEqual(cmd, StringToWord("DOWNVOTE_COMMENT")))
        {
            if (!isLoggedIn)
            {
                printf("Anda belum login! Masuk terlebih dahulu untuk dapat mengakses Groddit.\n");
            }
            else
            {
                if (argc < 2)
                {
                    printf("Gunakan: DOWNVOTE_COMMENT <post_id> <comment_id>\n");
                }
                else
                {
                    char postId[10];
                    int commentId;

                    WordToString(argv[0], postId);
                    commentId = WordToInt(argv[1]);
                    DOWNVOTE_COMMENT(postId, commentId);
                }
            }
        }
        else if (isWordEqual(cmd, StringToWord("UNDO_VOTE_COMMENT")))
        {
            if (!isLoggedIn)
            {
                printf("Anda belum login! Masuk terlebih dahulu untuk dapat mengakses Groddit.\n");
            }
            else
            {
                if (argc < 2)
                {
                    printf("Gunakan: UNDO_VOTE_COMMENT <post_id> <comment_id>\n");
                }
                else
                {
                    char postId[10];
                    int commentId;

                    WordToString(argv[0], postId);
                    commentId = WordToInt(argv[1]);
                    DOWNVOTE_COMMENT(postId, commentId);
                }
            }
        }
        else if (isWordEqual(cmd, StringToWord("UNDO_VOTE_COMMENT")))
        {
            if (!isLoggedIn)
            {
                printf("Anda belum login! Masuk terlebih dahulu untuk dapat mengakses Groddit.\n");
            }
            else
            {
                if (argc < 2)
                {
                    printf("Gunakan: UNDO_VOTE_COMMENT <post_id> <comment_id>\n");
                }
                else
                {
                    char postId[10];
                    int commentId;

                    WordToString(argv[0], postId);
                    commentId = WordToInt(argv[1]);
                    UNDO_VOTE_COMMENT(postId, commentId);
                }
            }
        }
        else if (isWordEqual(cmd, StringToWord("FOLLOW")))
        {
            if (!isLoggedIn)
            {
                printf("Anda belum login! Masuk terlebih dahulu untuk dapat mengakses Groddit.\n");
            }
            else
            {
                if (argc < 1)
                {
                    printf("Gunakan: FOLLOW <username>\n");
                }
                else
                {
                    char username[MAX_USERNAME_LEN + 1];
                    WordToString(argv[0], username);
                    char errorMsg[500];
                    if (FollowUser(currentUser->username, username, errorMsg, sizeof(errorMsg)))
                    {
                        printf("Anda berhasil mengikuti %s.\n", username);
                    }
                    else
                    {
                        printf("%s\n", errorMsg);
                    }
                }
            }
        }
        else if (isWordEqual(cmd, StringToWord("UNFOLLOW")))
        {
            if (!isLoggedIn)
            {
                printf("Anda belum login! Masuk terlebih dahulu untuk dapat mengakses Groddit.\n");
            }
            else
            {
                if (argc < 1)
                {
                    printf("Gunakan: UNFOLLOW <username>\n");
                }
                else
                {
                    char username[MAX_USERNAME_LEN + 1];
                    WordToString(argv[0], username);
                    char errorMsg[500];
                    if (UnfollowUser(currentUser->username, username, errorMsg, sizeof(errorMsg)))
                    {
                        printf("Anda berhasil berhenti mengikuti %s.\n", username);
                    }
                    else
                    {
                        printf("%s\n", errorMsg);
                    }
                }
            }
        }
        else if (isWordEqual(cmd, StringToWord("FOLLOWERS")))
        {
            if (!isLoggedIn)
            {
                printf("Anda belum login! Masuk terlebih dahulu untuk dapat mengakses Groddit.\n");
            }
            else
            {
                char username[MAX_USERNAME_LEN + 1];
                if (argc < 1)
                {
                    str_copy(username, currentUser->username, sizeof(username));
                }
                else
                {
                    WordToString(argv[0], username);
                }
                ShowFollowers(username);
            }
        }
        else if (isWordEqual(cmd, StringToWord("FOLLOWING")))
        {
            if (!isLoggedIn)
            {
                printf("Anda belum login! Masuk terlebih dahulu untuk dapat mengakses Groddit.\n");
            }
            else
            {
                char username[MAX_USERNAME_LEN + 1];
                if (argc < 1)
                {
                    str_copy(username, currentUser->username, sizeof(username));
                }
                else
                {
                    WordToString(argv[0], username);
                }
                ShowFollowing(username);
            }
        }
        else if (isWordEqual(cmd, StringToWord("HELP")))
        {
            showHelp();
        }
        else if (isWordEqual(cmd, StringToWord("LOAD")))
        {
            LOAD(&userList, subgroddits, currentUser);
        }
        else if (isWordEqual(cmd, StringToWord("SAVE")))
        {
            char folder[256] = {0};
            if (argc >= 1)
            {
                WordToString(argv[0], folder);
                SAVE(&userList, subgroddits, currentUser, folder);
            }
            else
            {
                SAVE(&userList, subgroddits, currentUser, NULL);
            }
        }
        else if (cmd.Length == 0)
        {
            // Empty command, continue
            continue;
        }
        else
        {
            printf("Perintah '%s' tidak dikenal. Silakan coba lagi.\n", cmd.TabWord);
        }
    }

    return 0;
}

void initializeSystem()
{
    // Initialize user list
    CreateEmptyUserList(&userList);

    // Initialize login state
    isLoggedIn = 0;
    currentUser = NULL;

    // Initialize password hashing (default disabled)
    DisablePasswordHashing();

    // Initialize social graph (assuming max 1000 users)
    InitSocialGraph(1000);

    // Initialize subgroddit list
    subgroddits = createListSubGroddit();

    // Initialize vote list
    initVoteList();

    // Initialize global comment ID counter
    initGlobalCommentId();

    // Initialize global ID counters
    PostBiggestID = 0;
    SubGrodditBiggestID = 0;
}
void showWelcomeMessage()
{
    printf("=================================\n");
    printf("    Selamat datang di Groddit!   \n");
    printf("=================================\n");
    printf("Silakan gunakan perintah berikut:\n");
    printf("- REGISTER: Daftar akun baru\n");
    printf("- LOGIN: Masuk ke akun\n");
    printf("- LOAD: Muat folder\n");
    printf("- QUIT: Keluar dari program\n");
    printf("=================================\n");
}

void performInitialLoad()
{
    char folder[256];
    boolean folderValid = false;
    
    while (!folderValid) {
        printf("\n");
        printf("Masukkan folder konfigurasi untuk dimuat: ");
        ReadStringUntil(';');
        WordToString(currentWord, folder);
        
        if (FolderExists(folder)) {
            folderValid = true;
            
            LoadUser(&userList, folder);
            LoadSubgroddit(subgroddits, folder);
            LoadPost(subgroddits, folder);
            LoadComment(subgroddits, folder);
            LoadSocial(folder);
            LoadVoting(folder);
            
            printf("File konfigurasi berhasil dimuat!\n");
            printf("\n");
            showWelcomeMessage();
        } else {
            printf("Tidak ada folder yang dimaksud!\n");
            printf("Silakan coba lagi.\n");
        }
    }
}

// this is placeholder, nanti ganti pake mesin kata

void showMainMenu()
{
    printf("=================================\n");
    printf("Selamat datang, %s!\n", currentUser->username);
    showHelp();
}

void showHelp()
{

    printf("\n==============================================\n");
    printf("Daftar Perintah:\n");
    printf("==============================================\n");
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

    printf("\nQUIT : Keluar dari program\n");
    printf("HELP : Tampilkan bantuan\n");

    printf("==============================================\n");
}