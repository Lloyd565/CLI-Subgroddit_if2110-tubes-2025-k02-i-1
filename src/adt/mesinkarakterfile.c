#include "mesinkarakterfile.h"

FILE *pita;
char currentCharFile;
boolean EOPFile;

void STARTFILE(char *filename) {
    pita = fopen(filename, "r");
    if (pita == NULL) {
        printf("[ERROR] File not found: %s\n", filename);
        EOPFile = true;
        currentCharFile = MARK_FILE;
        return;
    }
    ADVFILE();
}

void ADVFILE() {
    int c = fgetc(pita);
    if (c == EOF) {
        EOPFile = true;
    } else {
        currentCharFile = (char)c;
        EOPFile = false;
    }
}

void CLOSEFILE() {
    fclose(pita);
}
