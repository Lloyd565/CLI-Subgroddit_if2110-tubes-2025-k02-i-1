#include <stdio.h>
#include "adt/boolean.h"
#include "core/user.h"
#include "core/profile.h"
#include "utils/string.h"  
#include "adt/mesinkata.h"
#include "core/save_load.h"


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
    if (EndWord) {
        printf("Username tidak boleh kosong.\n");
        return;
    }
    WordToCString(currentWord, uname, 256);

    if (!IsUsernameAvailable(&userList, uname)) {
        printf("Maaf, username %s sudah terdaftar :(. Harap pilih username yang lain.\n",
               uname);
        return;     
    }

    printf("Masukkan kata sandi (akhiri dengan ';'):\n");
    STARTWORD();                         
    if (EndWord) {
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
    if (EndWord) {
        printf("Username tidak boleh kosong.\n");
        return;
    }
    WordToCString(currentWord, uname, 256);

    printf("Masukkan kata sandi (akhiri dengan ';'):\n");
    STARTWORD();
    if (EndWord) {
        printf("Password tidak boleh kosong.\n");
        return;
    }
    WordToCString(currentWord, pass, 64);

    if (LoginUser(&userList, uname, pass, err, 128)) {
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

    LogoutUser();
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

    /* viewer = user yang sedang login */
    ShowUserProfile(&userList, currentUser->username, targetUname);
}


int main() {
    CreateEmptyUserList(&userList);
    LoadUser(&userList, "config");
    PrintListUsers(userList);
    EnablePasswordHashing();  


    printf("Perintah yang tersedia:\n");
    printf("  REGISTER;\n");
    printf("  LOGIN;\n");
    printf("  LOGOUT;\n");
    printf("  PROFILE;\n"); 
    printf("  QUIT;\n\n");

    while (1) {
        printf(">> ");
        STARTWORD();

        if (EndWord || currentWord.Length == 0) {
            continue;
        }

        if (isWordEqual(currentWord, StringToWord("REGISTER"))) {
            handleRegister();
        } else if (isWordEqual(currentWord, StringToWord("LOGIN"))) {
            handleLogin();
        } else if (isWordEqual(currentWord, StringToWord("LOGOUT"))) {
            handleLogout();
        } else if (isWordEqual(currentWord, StringToWord("PROFILE"))) {
            handleProfile();
        } else if (isWordEqual(currentWord, StringToWord("QUIT"))) {
            printf("Anda telah keluar dari program Groddit.\n");
            break;
        } else {
            if (!isLoggedIn) {
                printf("Anda harus login terlebih dahulu untuk menggunakan perintah ini.\n");
            } else {
                printf("Perintah belum diimplementasikan atau tidak dikenali.\n");
            }
        }
    }

    return 0;
}