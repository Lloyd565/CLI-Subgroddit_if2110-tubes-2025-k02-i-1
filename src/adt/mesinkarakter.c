#include <stdio.h>
#include "mesinkarakter.h"

char currentChar;
boolean EOP;
InputMode inputMode = MODE_STDIN;
FILE *pita = NULL;

void START() {
    inputMode = MODE_STDIN;
    pita = stdin;
    currentChar = fgetc(pita);
    EOP = (currentChar == MARK);
}

void ADV() {
    currentChar = fgetc(pita);
    EOP = (currentChar == MARK);
}

/* FILE */

void STARTFILE(char *filename) {
    inputMode = MODE_FILE;
    pita = fopen(filename, "r");

    if (pita == NULL) {
        currentChar = EOF;
        EOP = true;
        return;
    }

    currentChar = fgetc(pita);
    EOP = (currentChar == EOF);
}

void ADVFILE() {
    if (pita == NULL) return;

    currentChar = fgetc(pita);
    if (currentChar == EOF) {
        EOP = true;
    } else {
        EOP = false;
    }
}

void CLOSEFILE() {
    if (pita != NULL && pita != stdin) {
        fclose(pita);
    }
    pita = NULL;
}
