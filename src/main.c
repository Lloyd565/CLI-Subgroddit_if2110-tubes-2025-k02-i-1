#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "main.h"
#include "creativity/interface.h"

int main()
{
    initializeSystem();

    theme_intro_sequence();
    performInitialLoad();

    Word cmd;
    Word argv[MAX_COMMAND_ARGS];
    int argc;

    while (1)
    {
        printf("\n");
        theme_print_prompt_prefix();
        ReadCommandWord(&cmd, &argc, argv, MAX_COMMAND_ARGS);

        if (cmd.Length == 0)
        {
            if (currentChar == EOF)
                break;
            continue;
        }


        if (isWordEqual(cmd, StringToWord("QUIT")))
        {
            theme_print_info("Anda telah keluar dari Groddit. Sampai jumpa, minion!");
            break;
        }
        else if (isWordEqual(cmd, StringToWord("REGISTER")))
        {
            if (isLoggedIn)
            {
                char buf[256];
                snprintf(buf, sizeof(buf),
                         "Anda tidak dapat melakukan registrasi karena telah login sebagai %s.",
                         currentUser->username);
                theme_print_error(buf);
            }
            else
            {
                char username[MAX_USERNAME_LEN + 1];
                char password[MAX_PASSWORD_INPUT_LEN + 1];
                char errorMsg[500];

                theme_print_section("Registrasi Akun Baru");
                printf("Masukkan username: ");
                ReadStringUntil(';');
                WordToString(currentWord, username);

                printf("Masukkan kata sandi: ");
                ReadStringUntil(';');
                WordToString(currentWord, password);

                if (RegisterUser(&userList, username, password, errorMsg, sizeof(errorMsg)))
                {
                    char buf[400];
                    snprintf(buf, sizeof(buf),
                             "Akun dengan username %s berhasil didaftarkan! Gunakan perintah LOGIN untuk mengakses Groddit.",
                             username);
                    theme_print_success(buf);
                }
                else
                {
                    theme_print_error(errorMsg);
                }
            }
        }
        else if (isWordEqual(cmd, StringToWord("LOGIN")))
        {
            if (isLoggedIn)
            {
                char buf[256];
                snprintf(buf, sizeof(buf),
                         "Anda sudah login sebagai %s.", currentUser->username);
                theme_print_info(buf);
            }
            else
            {
                char username[MAX_USERNAME_LEN + 1];
                char password[MAX_PASSWORD_INPUT_LEN + 1];
                char errorMsg[500];

                theme_print_section("Login ke Groddit");
                printf("Masukkan username: ");
                ReadStringUntil(';');
                WordToString(currentWord, username);

                printf("Masukkan kata sandi: ");
                ReadStringUntil(';');
                WordToString(currentWord, password);

                if (LoginUser(&userList, username, password, errorMsg, sizeof(errorMsg)))
                {
                    theme_print_success("Login berhasil, selamat datang di Groddit Pisang!");
                    showMainMenu();
                }
                else
                {
                    theme_print_error(errorMsg);
                }
            }
        }
        else if (isWordEqual(cmd, StringToWord("LOGOUT")))
        {
            if (!isLoggedIn)
            {
                theme_print_error("Anda belum login! Masuk terlebih dahulu untuk dapat mengakses Groddit.");
            }
            else
            {
                LogoutUser();
                theme_print_info("Anda berhasil logout. Sampai jumpa di pertemuan berikutnya!");
            }
        }
        else if (isWordEqual(cmd, StringToWord("PROFILE")))
        {
            if (!isLoggedIn)
            {
                theme_print_error("Anda belum login! Masuk terlebih dahulu untuk dapat mengakses Groddit.");
            }
            else
            {
                if (argc < 1)
                {
                    theme_print_error("Gunakan: PROFILE <username>;");
                }
                else
                {
                    char uname[MAX_USERNAME_LEN + 1];
                    WordToString(argv[0], uname);

                    theme_print_section("Profil Pengguna");
                    ShowUserProfile(&userList, currentUser->username, uname);
                }
            }
        }
        else if (isWordEqual(cmd, StringToWord("POST")))
        {
            if (!isLoggedIn)
            {
                theme_print_error("Anda belum login! Masuk terlebih dahulu untuk dapat mengakses Groddit.");
            }
            else
            {
                theme_print_section("Mode Pisang: Buat Post Baru");
                if (currentChar == ';')
                    ADV();
                POST();
            }
        }
        else if (isWordEqual(cmd, StringToWord("VIEW_POST")))
        {
            if (!isLoggedIn)
            {
                theme_print_error("Anda belum login! Masuk terlebih dahulu untuk dapat mengakses Groddit.");
            }
            else
            {
                if (argc < 1)
                {
                    theme_print_error("Gunakan: VIEW_POST <post_id>;");
                }
                else
                {
                    char postId[64];
                    WordToString(argv[0], postId);

                    theme_print_section("Detail Post");
                    VIEW_POST(postId);
                }
            }
        }
        else if (isWordEqual(cmd, StringToWord("DELETE_POST")))
        {
            if (!isLoggedIn)
            {
                theme_print_error("Anda belum login! Masuk terlebih dahulu untuk dapat mengakses Groddit.");
            }
            else
            {
                if (argc < 1)
                {
                    theme_print_error("Gunakan: DELETE_POST <post_id>;");
                }
                else
                {
                    char postId[64];
                    WordToString(argv[0], postId);

                    theme_print_section("Hapus Post");
                    DELETE_POST(postId);
                }
            }
        }
        else if (isWordEqual(cmd, StringToWord("CREATE_SUBGRODDIT")))
        {
            if (!isLoggedIn)
            {
                theme_print_error("Anda belum login! Masuk terlebih dahulu untuk dapat mengakses Groddit.");
            }
            else
            {
                if (argc < 1)
                {
                    theme_print_error("Gunakan: CREATE_SUBGRODDIT <nama_subgroddit>;");
                }
                else
                {
                    char subName[MAX_SUB_NAME];
                    WordToString(argv[0], subName);

                    theme_print_section("Buat Subgroddit Baru");
                    CREATE_SUBGRODDIT(subName);
                }
            }
        }
        else if (isWordEqual(cmd, StringToWord("VIEW_SUBGRODDIT")))
        {
            if (!isLoggedIn)
            {
                theme_print_error("Anda belum login! Masuk terlebih dahulu untuk dapat mengakses Groddit.");
            }
            else
            {
                if (argc < 3)
                {
                    theme_print_error("Gunakan: VIEW_SUBGRODDIT <name> <mode> <order>");
                    printf("Mode : HOT atau NEW\n");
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

                    theme_print_section("Lihat Subgroddit");
                    VIEW_SUBGRODDIT(name, mode, order);
                }
            }
        }
        else if (isWordEqual(cmd, StringToWord("COMMENT")))
        {
            if (!isLoggedIn)
            {
                theme_print_error("Anda belum login! Masuk terlebih dahulu untuk dapat mengakses Groddit.");
            }
            else
            {
                if (argc < 2)
                {
                    theme_print_error("Gunakan: COMMENT <post_id> <comment_id>");
                    printf("Gunakan -1 untuk komentar baru pada post.\n");
                }
                else
                {
                    char postId[10];
                    int commentId;

                    WordToString(argv[0], postId);
                    commentId = WordToInt(argv[1]);

                    theme_print_section("Komentar / Reply");
                    COMMENT(postId, commentId);
                }
            }
        }
        else if (isWordEqual(cmd, StringToWord("DELETE_COMMENT")))
        {
            if (!isLoggedIn)
            {
                theme_print_error("Anda belum login! Masuk terlebih dahulu untuk dapat mengakses Groddit.");
            }
            else
            {
                if (argc < 2)
                {
                    theme_print_error("Gunakan: DELETE_COMMENT <post_id> <comment_id>");
                }
                else
                {
                    char postId[10];
                    int commentId;

                    WordToString(argv[0], postId);
                    commentId = WordToInt(argv[1]);

                    theme_print_section("Hapus Komentar");
                    DELETE_COMMENT(postId, commentId);
                }
            }
        }
        else if (isWordEqual(cmd, StringToWord("UPVOTE_POST")))
        {
            if (!isLoggedIn)
            {
                theme_print_error("Anda belum login! Masuk terlebih dahulu untuk dapat mengakses Groddit.");
            }
            else
            {
                if (argc < 1)
                {
                    theme_print_error("Gunakan: UPVOTE_POST <post_id>;");
                }
                else
                {
                    char postId[10];
                    WordToString(argv[0], postId);

                    theme_print_section("Upvote Post");
                    UPVOTE_POST(postId);
                }
            }
        }
        else if (isWordEqual(cmd, StringToWord("DOWNVOTE_POST")))
        {
            if (!isLoggedIn)
            {
                theme_print_error("Anda belum login! Masuk terlebih dahulu untuk dapat mengakses Groddit.");
            }
            else
            {
                if (argc < 1)
                {
                    theme_print_error("Gunakan: DOWNVOTE_POST <post_id>");
                }
                else
                {
                    char postId[10];
                    WordToString(argv[0], postId);

                    theme_print_section("Downvote Post");
                    DOWNVOTE_POST(postId);
                }
            }
        }
        else if (isWordEqual(cmd, StringToWord("UNDO_VOTE_POST")))
        {
            if (!isLoggedIn)
            {
                theme_print_error("Anda belum login! Masuk terlebih dahulu untuk dapat mengakses Groddit.");
            }
            else
            {
                if (argc < 1)
                {
                    theme_print_error("Gunakan: UNDO_VOTE_POST <post_id>");
                }
                else
                {
                    char postId[10];
                    WordToString(argv[0], postId);

                    theme_print_section("Batalkan Vote Post");
                    UNDO_VOTE_POST(postId);
                }
            }
        }
        else if (isWordEqual(cmd, StringToWord("UPVOTE_COMMENT")))
        {
            if (!isLoggedIn)
            {
                theme_print_error("Anda belum login! Masuk terlebih dahulu untuk dapat mengakses Groddit.");
            }
            else
            {
                if (argc < 2)
                {
                    theme_print_error("Gunakan: UPVOTE_COMMENT <post_id> <comment_id>");
                }
                else
                {
                    char postId[10];
                    int commentId;

                    WordToString(argv[0], postId);
                    commentId = WordToInt(argv[1]);

                    theme_print_section("Upvote Komentar");
                    UPVOTE_COMMENT(postId, commentId);
                }
            }
        }
        else if (isWordEqual(cmd, StringToWord("DOWNVOTE_COMMENT")))
        {
            if (!isLoggedIn)
            {
                theme_print_error("Anda belum login! Masuk terlebih dahulu untuk dapat mengakses Groddit.");
            }
            else
            {
                if (argc < 2)
                {
                    theme_print_error("Gunakan: DOWNVOTE_COMMENT <post_id> <comment_id>");
                }
                else
                {
                    char postId[10];
                    int commentId;

                    WordToString(argv[0], postId);
                    commentId = WordToInt(argv[1]);

                    theme_print_section("Downvote Komentar");
                    DOWNVOTE_COMMENT(postId, commentId);
                }
            }
        }
        else if (isWordEqual(cmd, StringToWord("UNDO_VOTE_COMMENT")))
        {
            if (!isLoggedIn)
            {
                theme_print_error("Anda belum login! Masuk terlebih dahulu untuk dapat mengakses Groddit.");
            }
            else
            {
                if (argc < 2)
                {
                    theme_print_error("Gunakan: UNDO_VOTE_COMMENT <post_id> <comment_id>");
                }
                else
                {
                    char postId[10];
                    int commentId;

                    WordToString(argv[0], postId);
                    commentId = WordToInt(argv[1]);

                    theme_print_section("Batalkan Vote Komentar");
                    UNDO_VOTE_COMMENT(postId, commentId);
                }
            }
        }
        else if (isWordEqual(cmd, StringToWord("FOLLOW")))
        {
            if (!isLoggedIn)
            {
                theme_print_error("Anda belum login! Masuk terlebih dahulu untuk dapat mengakses Groddit.");
            }
            else
            {
                if (argc < 1)
                {
                    theme_print_error("Gunakan: FOLLOW <username>");
                }
                else
                {
                    char username[MAX_USERNAME_LEN + 1];
                    char errorMsg[500];

                    WordToString(argv[0], username);

                    theme_print_section("Ikuti Pengguna");
                    if (FollowUser(currentUser->username, username, errorMsg, sizeof(errorMsg)))
                    {
                        char buf[256];
                        snprintf(buf, sizeof(buf),
                                 "Anda berhasil mengikuti %s.", username);
                        theme_print_success(buf);
                    }
                    else
                    {
                        theme_print_error(errorMsg);
                    }
                }
            }
        }
        else if (isWordEqual(cmd, StringToWord("UNFOLLOW")))
        {
            if (!isLoggedIn)
            {
                theme_print_error("Anda belum login! Masuk terlebih dahulu untuk dapat mengakses Groddit.");
            }
            else
            {
                if (argc < 1)
                {
                    theme_print_error("Gunakan: UNFOLLOW <username>");
                }
                else
                {
                    char username[MAX_USERNAME_LEN + 1];
                    char errorMsg[500];

                    WordToString(argv[0], username);

                    theme_print_section("Berhenti Mengikuti Pengguna");
                    if (UnfollowUser(currentUser->username, username, errorMsg, sizeof(errorMsg)))
                    {
                        char buf[256];
                        snprintf(buf, sizeof(buf),
                                 "Anda berhasil berhenti mengikuti %s.", username);
                        theme_print_success(buf);
                    }
                    else
                    {
                        theme_print_error(errorMsg);
                    }
                }
            }
        }
        else if (isWordEqual(cmd, StringToWord("FOLLOWERS")))
        {
            if (!isLoggedIn)
            {
                theme_print_error("Anda belum login! Masuk terlebih dahulu untuk dapat mengakses Groddit.");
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

                theme_print_section("Daftar Pengikut");
                ShowFollowers(username);
            }
        }
        else if (isWordEqual(cmd, StringToWord("FOLLOWING")))
        {
            if (!isLoggedIn)
            {
                theme_print_error("Anda belum login! Masuk terlebih dahulu untuk dapat mengakses Groddit.");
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

                theme_print_section("Daftar yang Diikuti");
                ShowFollowing(username);
            }
        }
        else if (isWordEqual(cmd, StringToWord("TOGGLE_PASSWORD_HASHING")))
        {
            if (IsPasswordHashingEnabled())
            {
                printf("Password hashing sudah aktif dan TIDAK DAPAT dinonaktifkan.\n");
                printf("Fitur ini akan tetap aktif untuk menjaga keamanan data pengguna.\n");
            }
            else
            {
                EnablePasswordHashing();
                printf("Password hashing berhasil DIAKTIFKAN.\n");
                printf("PERHATIAN: Fitur ini tidak dapat dinonaktifkan setelah diaktifkan!\n");
                printf("Semua password baru akan disimpan dalam bentuk hash.\n");
            }
        }
        else if (isWordEqual(cmd, StringToWord("TOGGLE_FILE_ENCRYPTION")))
        {
            if (IsFileEncryptionEnabled())
            {
                DisableFileEncryption();
                printf("File encryption berhasil DINONAKTIFKAN.\n");
                printf("File konfigurasi akan disimpan dalam bentuk plain text.\n");
            }
            else
            {
                EnableFileEncryption();
                printf("File encryption berhasil DIAKTIFKAN.\n");
                printf("File konfigurasi akan disimpan dalam bentuk terenkripsi.\n");
            }
        }
        else if (isWordEqual(cmd, StringToWord("HELP")))
        {
            showHelp();
        }
        else if (isWordEqual(cmd, StringToWord("LOAD")))
        {
            theme_print_section("Muat Data dari Folder");
            LOAD(&userList, subgroddits, currentUser);
        }
        else if (isWordEqual(cmd, StringToWord("SAVE")))
        {
            char folder[256] = {0};

            if (argc >= 1)
            {
                WordToString(argv[0], folder);
                theme_print_section("Simpan Data ke Folder");
                SAVE(&userList, subgroddits, currentUser, folder);
            }
            else
            {
                theme_print_section("Simpan Data");
                SAVE(&userList, subgroddits, currentUser, NULL);
            }

            theme_print_success("Data berhasil disimpan.");
        }
        else
        {
            char buf[256];
            snprintf(buf, sizeof(buf),
                     "Perintah '%s' tidak dikenal. Coba HELP; untuk melihat daftar perintah.",
                     cmd.TabWord);
            theme_print_error(buf);
        }
    }

    return 0;
}


void initializeSystem()
{
    CreateEmptyUserList(&userList);
    isLoggedIn = 0;
    currentUser = NULL;
    DisablePasswordHashing();
    InitSocialGraph(1000);
    subgroddits = createListSubGroddit();
    initVoteList();
    initGlobalCommentId();
    PostBiggestID = 0;
    SubGrodditBiggestID = 0;
}


void showWelcomeMessage()
{
    theme_print_section("Selamat Datang di Groddit Pisang");
    theme_print_info("Gunakan perintah berikut setelah login:");
    printf("- REGISTER; : Daftar akun baru\n");
    printf("- LOGIN;    : Masuk ke akun\n");
    printf("- LOAD;     : Muat folder konfigurasi lain\n");
    printf("- QUIT;     : Keluar dari program\n");
}

void performInitialLoad()
{
    char folder[256];
    boolean folderValid = false;
    
    while (!folderValid) {
        printf("\n");
        theme_print_info("Masukkan folder konfigurasi untuk dimuat;");
        printf("Folder: ");
        ReadStringUntil(';');
        WordToString(currentWord, folder);
        
        if (FolderExists(folder)) {
            folderValid = true;

            theme_banana_loading("Memuat data Groddit", 10);
            
            LoadSecurityConfig(folder);
            LoadUser(&userList, folder);
            LoadSubgroddit(subgroddits, folder);
            LoadPost(subgroddits, folder);
            LoadComment(subgroddits, folder);
            LoadSocial(folder);
            LoadVoting(folder);
            
            theme_print_success("File konfigurasi berhasil dimuat!");
            printf("\n");
            showWelcomeMessage();
        } else {
            theme_print_error("Tidak ada folder yang dimaksud! Silakan coba lagi.");
        }
    }
}

void showMainMenu()
{
    clear_screen();
    theme_print_section("Dashboard Minion");

    theme_print_info("Pengguna aktif:");
    set_style(STYLE_BOLD);
    set_color(COLOR_BRIGHT_YELLOW);
    printf(" %s\n", currentUser->username);
    reset_style();
    reset_color();

    printf("\nGunakan HELP; untuk melihat daftar perintah.\n");
}

void showHelp()
{
    printf("\n");
    theme_print_section("Daftar Perintah Groddit");

    printf("LOGOUT               : Keluar dari akun\n");
    printf("PROFILE [username]   : Lihat profil pengguna\n");

    theme_print_section("Post");
    printf("POST                  : Buat post baru\n");
    printf("VIEW_POST [id]        : Lihat detail post\n");
    printf("DELETE_POST [id]      : Hapus post\n");

    theme_print_section("Subgroddit");
    printf("CREATE_SUBGRODDIT [name]                    : Buat subgroddit baru\n");
    printf("VIEW_SUBGRODDIT [name] [mode] [order]       : Lihat subgroddit\n");

    theme_print_section("Comment");
    printf("COMMENT [post_id] [comment_id]              : Buat komentar (komentar baru: comment_id = -1)\n");
    printf("DELETE_COMMENT [post_id] [comment_id]       : Hapus komentar\n");

    theme_print_section("Voting");
    printf("UPVOTE_POST [id]                            : Upvote post\n");
    printf("DOWNVOTE_POST [id]                          : Downvote post\n");
    printf("UNDO_VOTE_POST [id]                         : Batalkan vote post\n");
    printf("UPVOTE_COMMENT [post_id] [comment_id]       : Upvote komentar\n");
    printf("DOWNVOTE_COMMENT [post_id] [comment_id]     : Downvote komentar\n");
    printf("UNDO_VOTE_COMMENT [post_id] [comment_id]    : Batalkan vote komentar\n");

    theme_print_section("Social");
    printf("FOLLOW [username]                           : Ikuti pengguna\n");
    printf("UNFOLLOW [username]                         : Berhenti mengikuti pengguna\n");
    printf("FOLLOWERS [username]                        : Lihat pengikut\n");
    printf("FOLLOWING [username]                        : Lihat yang diikuti\n");

    theme_print_section("Save / Load");
    printf("LOAD [folder]                               : Muat data dari folder\n");
    printf("SAVE [folder]                               : Simpan data ke folder\n");

    theme_print_section("Security");
    printf("TOGGLE_PASSWORD_HASHING   : Aktifkan hash password (tidak dapat dinonaktifkan)\n");
    printf("TOGGLE_FILE_ENCRYPTION    : Toggle enkripsi file on/off\n");


    theme_print_section("Lainnya");
    printf("QUIT                                        : Keluar dari program\n");
    printf("HELP                                        : Tampilkan bantuan ini\n");

    printf("==============================================\n");
}
