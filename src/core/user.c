#include <stdio.h>   
#include <stdlib.h>  
#include <time.h>   
#include "user.h"
#include "adt/boolean.h"
#include "utils/string.h"
#include "adt/mesinkata.h"


int   isLoggedIn           = 0;
User *currentUser          = NULL;
boolean passwordHashingEnabled = false;
UserList userList;

/* ====== UTIL HEX & HASH SEDERHANA ====== */

static boolean is_hex_char(char c) {
    return (c >= '0' && c <= '9') ||
           (c >= 'a' && c <= 'f') ||
           (c >= 'A' && c <= 'F');
}

/* Cek apakah string s "terlihat seperti hash" -> 16 karakter hex */
static boolean isLikelyHashed(const char *s) {
    int len = str_len(s);
    if (len != 16) return false;

    int i;
    for (i = 0; i < len; i++) {
        if (!is_hex_char(s[i])) return false;
    }
    return true;
}

/* Konversi unsigned int ke 8 karakter hex (tanpa '\0') */
static void uint_to_hex(unsigned int value, char *dest) {
    const char *hex = "0123456789abcdef";
    int i;
    for (i = 0; i < 8; i++) {
        int shift = (7 - i) * 4;
        dest[i] = hex[(value >> shift) & 0xF];
    }
}

/*
 * hashPassword:
 *   menghasilkan string 16 karakter hex dari password input.
 *   Ini BUKAN hash kriptografi kuat (ini tugas besar, bukan production).
 *   Algoritma: dua buah FNV-1a sederhana digabung.
 */
static void hashPassword(const char *input, char *output, int outSize) {
    unsigned int h1 = 2166136261u;  
    unsigned int h2 = 33554467u;   

    int i = 0;
    while (input[i] != '\0') {
        unsigned char c = (unsigned char) input[i];

        /* hash pertama */
        h1 ^= c;
        h1 *= 16777619u;

        /* hash kedua (variasi sedikit) */
        h2 ^= (c + 31u);
        h2 *= 16777619u;

        i++;
    }

    char tmp[17];          /* 16 hex + '\0' */
    uint_to_hex(h1, tmp);      /* isi tmp[0..7]  */
    uint_to_hex(h2, tmp + 8);  /* isi tmp[8..15] */
    tmp[16] = '\0';

    str_copy(output, tmp, outSize);
}

/* ====== UTIL ERROR ====== */

static void set_error(char *errorMsg, int errorSize, const char *text) {
    if (errorMsg == NULL || errorSize <= 0) return;
    str_copy(errorMsg, text, errorSize);
}


void EnablePasswordHashing(void) {
    passwordHashingEnabled = true;
}

void DisablePasswordHashing(void) {
    passwordHashingEnabled = false;
}

void TogglePasswordHashing(void) {
    passwordHashingEnabled = !passwordHashingEnabled;
}


/* ====== ADT LIST USER ====== */

void CreateEmptyUserList(UserList *L) {
    L->first  = NULL;
    L->length = 0;
}

boolean IsUserListEmpty(UserList L) {
    return (L.first == NULL);
}

void InsertUserLast(UserList *L, User u) {
    UserAddress newNode = (UserAddress) malloc(sizeof(UserNode));
    if (newNode == NULL) {
        /* jika gagal malloc, abaikan dulu */
        return;
    }

    newNode->info = u;
    newNode->next = NULL;

    if (IsUserListEmpty(*L)) {
        L->first = newNode;
    } else {
        UserAddress p = L->first;
        while (p->next != NULL) {
            p = p->next;
        }
        p->next = newNode;
    }
    L->length++;
}

User *FindUserByUsername(UserList *L, const char *username) {
    UserAddress p = L->first;
    while (p != NULL) {
        if (str_equal(p->info.username, username)) {
            return &(p->info);
        }
        p = p->next;
    }
    return NULL;
}

User *FindUserById(UserList *L, const char *id) {
    UserAddress p = L->first;
    while (p != NULL) {
        if (str_equal(p->info.id, id)) {
            return &(p->info);
        }
        p = p->next;
    }
    return NULL;
}

boolean IsUsernameAvailable(UserList *L, const char *username) {
    return (FindUserByUsername(L, username) == NULL);
}

void GenerateNextUserId(UserList *L, char *bufferId, int bufferSize) {
    int maxNum = 0;
    UserAddress p = L->first;

    while (p != NULL) {
        if (str_len(p->info.id) >= 7) {
            int num = atoi(p->info.id + 4);   
            if (num > maxNum) maxNum = num;
        }
        p = p->next;
    }

    int nextNum = maxNum + 1;

    if (bufferSize >= 8) {
        sprintf(bufferId, "USER%03d", nextNum);  
    } else {
        if (bufferSize > 0) bufferId[0] = '\0';
    }
}


boolean CheckPasswordPolicy(const char *passwordInput) {
    int len = str_len(passwordInput);
    return (len >= 8 && len <= MAX_PASSWORD_INPUT_LEN);
}


boolean RegisterUser(UserList *L,
                     const char *username,
                     const char *passwordInput,
                     char *errorMsg,
                     int errorSize) {

    if (username == NULL || str_len(username) == 0) {
        set_error(errorMsg, errorSize, "Username tidak boleh kosong");
        return false;
    }
    if (str_len(username) > MAX_USERNAME_LEN) {
        set_error(errorMsg, errorSize, "Username terlalu panjang");
        return false;
    }
    if (!IsUsernameAvailable(L, username)) {
        set_error(errorMsg, errorSize, "Username sudah terdaftar");
        return false;
    }

    if (!CheckPasswordPolicy(passwordInput)) {
        set_error(errorMsg, errorSize, "Password harus 8-20 karakter");
        return false;
    }

    User u;

    char idBuf[9];
    GenerateNextUserId(L, idBuf, 9);
    str_copy(u.id, idBuf, 9);

    str_copy(u.username, username, MAX_USERNAME_LEN + 1);

    if (passwordHashingEnabled) {
        char hashed[MAX_PASSWORD_STORED_LEN + 1];
        hashPassword(passwordInput, hashed, MAX_PASSWORD_STORED_LEN + 1);
        str_copy(u.password, hashed, MAX_PASSWORD_STORED_LEN + 1);
    } else {
        str_copy(u.password, passwordInput, MAX_PASSWORD_STORED_LEN + 1);
    }

    u.karma = 0;

    time_t now = time(NULL);
    struct tm *tm_info = localtime(&now);
    strftime(u.created_at, sizeof(u.created_at),
             "%Y-%m-%d %H:%M:%S", tm_info);

    InsertUserLast(L, u);

    set_error(errorMsg, errorSize, "");
    return true;
}

boolean LoginUser(UserList *L,
                  const char *username,
                  const char *passwordInput,
                  char *errorMsg,
                  int errorSize) {
    if (isLoggedIn) {
        set_error(errorMsg, errorSize, "Anda sudah login");
        return false;
    }

    User *u = FindUserByUsername(L, username);
    if (u == NULL) {
        set_error(errorMsg, errorSize, "Username tidak ditemukan");
        return false;
    }

    if (isLikelyHashed(u->password)) {
        /* password tersimpan sebagai hash → hash input dulu */
        char hashed[MAX_PASSWORD_STORED_LEN + 1];
        hashPassword(passwordInput, hashed, MAX_PASSWORD_STORED_LEN + 1);

        if (!str_equal(u->password, hashed)) {
            set_error(errorMsg, errorSize, "Password salah");
            return false;
        }
    } else {
        /* password tersimpan sebagai plain-text */
        if (!str_equal(u->password, passwordInput)) {
            set_error(errorMsg, errorSize, "Password salah");
            return false;
        }
    }

    isLoggedIn  = 1;
    currentUser = u;
    set_error(errorMsg, errorSize, "");
    return true;
}

void LogoutUser(void) {
    isLoggedIn  = 0;
    currentUser = NULL;
}

// void PrintListUsers(UserList L) {
//     UserAddress p = L.first;

//     if (p == NULL) {
//         printf("UserList kosong\n");
//         return;
//     }
//     printf("===Daftar User===\n");
//     while (p != NULL) {
//         printf("ID          : %s\n", p->info.id);
//         printf("Username    : %s\n", p->info.username);
//         printf("Password    : %s\n", p->info.password);
//         printf("Karma       : %d\n", p->info.karma);
//         printf("Created At  : %s\n", p->info.created_at);
//         printf("------------------------------------\n");

//         p = p->next;
//     }
//}