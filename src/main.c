#include "main.h"
#include "adt/mesinkarakterfile.h"
#include "adt/mesinkata.h"

int main() {
    printf("=== Testing CSV Loader ===\n");

    STARTWORDFILE("config/user.csv");

    int row = 1;
    while (!EndWordFile) {
        printf("Row %d:\n", row);

        Word user_id = currentWordFile;
        printf("  user_id     : %.*s\n", user_id.Length, user_id.TabWord);
        ADVWORDFILE();

        Word username = currentWordFile;
        printf("  username    : %.*s\n", username.Length, username.TabWord);
        ADVWORDFILE();

        Word password = currentWordFile;
        printf("  password    : %.*s\n", password.Length, password.TabWord);
        ADVWORDFILE();

        Word karma = currentWordFile;
        printf("  karma       : %.*s\n", karma.Length, karma.TabWord);
        ADVWORDFILE();

        Word created_at = currentWordFile;
        printf("  created_at  : %.*s\n", created_at.Length, created_at.TabWord);

        ADVWORDFILE();
        row++;
    }

    CLOSEFILE();
    return 0;
}