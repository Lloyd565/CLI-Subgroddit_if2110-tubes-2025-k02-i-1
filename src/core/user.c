#include <stdio.h>   
#include <stdlib.h>  
#include <time.h>   
#include "user.h"
#include "../boolean.h"
#include "../utils/string.h"
#include "../adt/mesinkata.h"


int   isLoggedIn           = 0;
User *currentUser          = NULL;
UserList userList;


static boolean is_hex_char(char c) {
    return (c >= '0' && c <= '9') ||
           (c >= 'a' && c <= 'f') ||
           (c >= 'A' && c <= 'F');
}

static void uint_to_hex(unsigned int value, char *dest) {
    const char *hex = "0123456789abcdef";
    int i;
    for (i = 0; i < 8; i++) {
        int shift = (7 - i) * 4;
        dest[i] = hex[(value >> shift) & 0xF];
    }
}


static void set_error(char *errorMsg, int errorSize, const char *text) {
    if (errorMsg == NULL || errorSize <= 0) return;
    str_copy(errorMsg, text, errorSize);
}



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
    str_copy(u.password, passwordInput, MAX_PASSWORD_INPUT_LEN + 1);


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
     else {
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

