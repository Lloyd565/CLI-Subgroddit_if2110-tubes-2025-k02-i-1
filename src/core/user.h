#ifndef USER_H
#define USER_H

#include "../adt/boolean.h"   

#define MAX_USERNAME_LEN            255    
#define MAX_PASSWORD_INPUT_LEN      20     
#define MAX_PASSWORD_STORED_LEN     64      

typedef struct {
    char id[9];                                  /* "USER" + 3 digit + '\0' */
    char username[MAX_USERNAME_LEN + 1];         /* +1 untuk '\0' */
    char password[MAX_PASSWORD_STORED_LEN + 1];  /* bisa hash atau plain */
    int  karma;
    char created_at[20];                         /* "YYYY-MM-DD HH:MM:SS" */
} User;

typedef struct userNode *UserAddress;
typedef struct userNode {
    User        info;
    UserAddress next;
} UserNode;

typedef struct {
    UserAddress first;
    int         length;
} UserList;

/* ====== STATE LOGIN GLOBAL ====== */
extern int   isLoggedIn;     /* 1 jika sudah login, 0 jika belum */
extern User *currentUser;    /* pointer ke user yang sedang login */
extern UserList userList;

/* ====== STATE DATA SECURITY (PASSWORD HASHING) ====== */
/*
 * Jika passwordHashingEnabled == true:
 *   - RegisterUser menyimpan password dalam bentuk hash
 * Jika false:
 *   - RegisterUser menyimpan password sebagai plain text
 *
 * LoginUser TIDAK bergantung pada flag ini; ia mendeteksi sendiri apakah
 * password tersimpan berupa hash atau plain.
 *
 * PENTING: Setelah hashing diaktifkan, TIDAK BISA dinonaktifkan lagi!
 */
extern boolean passwordHashingEnabled;

/* Mengatur mode hashing global (mempengaruhi REGISTER / penyimpanan baru) */
void EnablePasswordHashing(void);

/* 
 * DisablePasswordHashing - TIDAK AKAN BERPENGARUH jika hashing sudah pernah aktif!
 * Setelah hashing diaktifkan, tidak bisa dinonaktifkan.
 */
void DisablePasswordHashing(void);

/* 
 * TogglePasswordHashing - Hanya bisa mengaktifkan, tidak bisa menonaktifkan
 * Jika sudah aktif, toggle tidak akan menonaktifkan.
 */
void TogglePasswordHashing(void);

/* Cek status hashing saat ini */
boolean IsPasswordHashingEnabled(void);

/* ====== OPERASI LIST USER ====== */
void    CreateEmptyUserList(UserList *L);
boolean IsUserListEmpty(UserList L);
void    InsertUserLast(UserList *L, User u);

User   *FindUserByUsername(UserList *L, const char *username);
User   *FindUserById(UserList *L, const char *id);
boolean IsUsernameAvailable(UserList *L, const char *username);
void    GenerateNextUserId(UserList *L, char *bufferId, int bufferSize);

/* ====== AUTENTIKASI ====== */
/* Mengecek apakah password input memenuhi panjang 8–20 karakter */
boolean CheckPasswordPolicy(const char *passwordInput);

/*
 * RegisterUser
 *  - username dan passwordInput dibaca dari user (SEBELUM hash)
 *  - jika passwordHashingEnabled == true  -> password disimpan sebagai hash
 *  - jika passwordHashingEnabled == false -> password disimpan apa adanya
 *  - errorMsg diisi jika gagal (misal username sudah terdaftar)
 */
boolean RegisterUser(UserList *L,
                     const char *username,
                     const char *passwordInput,
                     char *errorMsg,
                     int errorSize);

/*
 * LoginUser
 *  - passwordInput = password asli yang dimasukkan user
 *  - fungsi otomatis mendeteksi apakah field u->password tersimpan sebagai:
 *      * hash (16 karakter hex) -> input di-hash dulu lalu dibandingkan
 *      * plain                   -> dibandingkan langsung
 */
boolean LoginUser(UserList *L,
                  const char *username,
                  const char *passwordInput,
                  char *errorMsg,
                  int errorSize);

/* Menghapus status login */
void LogoutUser(void);

#endif
