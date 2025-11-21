#include <stdio.h>
#include "adt/mesinkata.h"
#include "adt/mesinkarakter.h"

void PrintCurrentWord() {
    printf("[length=%d] \"", currentWord.Length);
    for (int i = 0; i < currentWord.Length; i++) {
        putchar(currentWord.TabWord[i]);
    }
    printf("\"\n");
}

void TestCSV(char *filename) {
    printf("=== TEST FILE: %s ===\n", filename);
    STARTWORDFILE(filename);

    int fieldCount = 1;
    int rowCount = 1;

    while (!EOP) {
        printf("Row %d, Field %d: ", rowCount, fieldCount);
        PrintCurrentWord();
        ADVWORDFILE();

        if (EndWord) {
            printf("--- END OF ROW %d ---\n\n", rowCount);
            rowCount++;
            fieldCount = 1;   
            ADVLINE();
            if (!EOP) {
                EndWord = false;
                CopyWordCSV();
            }
        } else {
            fieldCount++;
        }
    }
}

int main() {
    TestCSV("config/comment.csv");
    TestCSV("config/post.csv");
    return 0;
}