#include <stdio.h>
#include "core/save_load.h"
#include "sys/stat.h"
#include "sys/time.h"

void SAVE(UserList *L, char *folder) {
    if (IsFolderNotExists(folder) == -1) {
        printf("Belum terdapat %s. Akan dilakukan pembuatan %s terlebih dahulu.\n", folder, folder);
        printf("Mohon tunggu...\n");
        PrintWithDots("1", 300);
        PrintWithDots("2", 300);
        PrintWithDots("3", 300);
        printf("%s sudah berhasil dibuat.\n", folder);
    }
    
    printf("Anda akan melakukan penyimpanan di %s. \n", folder);
    printf("Mohon tunggu...\n");
    PrintWithDots("1", 300);
    PrintWithDots("2", 300);
    PrintWithDots("3", 300);
    printf("%s sudah berhasil dibuat.\n", folder);

    // Soon to save all
}

void LoadUser(UserList *L, char *folder) {
    char path[256];
    path[0] = '\0';
    StrConcat(path, folder);
    StrConcat(path, "/user.csv");
    STARTWORDFILE(path);

    if (EOP || EndWord) {
        printf("[LoadUser] File %s tidak dapat dibuka atau kosong\n", path);
        CreateEmptyUserList(L);
        CLOSEWORDFILE();
        return;
    }
    
    CreateEmptyUserList(L);

    /* Skip header */
    while (!EndWord) {
        ADVWORDFILE();
    }
    ADVLINE();
    
    int userCount = 0;
    while (!EOP && !EndWord) {
        User u;
        // user_id
        if (currentWord.Length == 0) break;
        WordToCString(currentWord, u.id, 64);
        ADVWORDFILE();        
        // username
        if (EndWord) {
            printf("[LoadUser] Error: username kosong untuk user %s\n", u.id);
            break;
        }
        WordToCString(currentWord, u.username, MAX_USERNAME_LEN);
        ADVWORDFILE();        
        // password
        if (EndWord) {
            printf("[LoadUser] Error: password kosong untuk user %s\n", u.id);
            break;
        }
        WordToCString(currentWord, u.password, MAX_PASSWORD_STORED_LEN);
        ADVWORDFILE();
        // karma
        if (EndWord) {
            printf("[LoadUser] Error: karma kosong untuk user %s\n", u.id);
            break;
        }
        u.karma = WordToInt(currentWord);
        ADVWORDFILE();
        // created_at
        if (EndWord) {
            printf("[LoadUser] Error: created_at kosong untuk user %s\n", u.id);
            break;
        }
        WordToCString(currentWord, u.created_at, 256);
        InsertUserLast(L, u);
        userCount++;
        ADVLINE();
    }
    CLOSEWORDFILE();
}

void SaveUser (UserList L, char *folder) {
    char path[256];
    path[0] = '\0';
    StrConcat(path, folder);
    StrConcat(path, "/user.csv");

    FILE *f = fopen(path, "w");

    fprintf(f, "user_id;username;password;karma;created_at\n");

    UserAddress p = L.first;
    while (p != NULL) {
        fprintf(f, 
                "%s;%s;%s;%d;%s\n",
                p->info.id,
                p->info.username,
                p->info.password,
                p->info.karma,
                p->info.created_at);
        p = p->next;
    }
    fclose(f);
}

// Helper
int IsFolderNotExists(char *folder) {
    struct stat st = {0};
    if (stat(folder, &st) == -1) {
        #ifdef _WIN32
            return mkdir(folder);
        #else
            return mkdir(folder, 0755);
        #endif
    }
    return 0;
}

void DelayMs(int ms) {
    clock_t start = clock();
    clock_t wait = (ms * CLOCKS_PER_SEC) / 1000;
    while ((clock() - start) < wait) {
        // busy-wait
    }
}

void PrintWithDots(const char *text, int dotDelayMs) {
    printf("%s", text);
    
    for (int i = 0; i < 3; i++) {
        printf(".");
        fflush(stdout);
        DelayMs(dotDelayMs);
    }
    printf("\n");
}
