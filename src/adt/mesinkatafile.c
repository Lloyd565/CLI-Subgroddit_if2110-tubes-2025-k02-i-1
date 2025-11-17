#include "mesinkarakterfile.h"
#include "mesinkata.h"

boolean EndWordFile;
Word currentWordFile;

void IgnoreBlanksFile() {
    while (currentCharFile == ' ' || currentCharFile == '\t') {
        ADVFILE();
    }
}

void STARTWORDFILE(char *filename) {
    STARTFILE(filename);
    IgnoreBlanksFile();
    if (EOPFile) {
        EndWordFile = true;
    } else {
        EndWordFile = false;
        CopyWordFile();
    }
}

void ADVWORDFILE() 
{
    if (EOPFile) {
        EndWordFile = true;
        return;
    }

    if (currentCharFile == ',') {
        ADVFILE();
    } 
    else if (currentCharFile == '\n') {
        ADVFILE();
        if (EOPFile) {
            EndWordFile = true;
            return;
        }
    }

    if (EOPFile) {
        EndWordFile = true;
        return;
    }

    CopyWordFile();

    if (EOPFile) {
        EndWordFile = true;
    }
}


void CopyWordFile() {
    currentWordFile.Length = 0;
    while (!EOPFile && currentCharFile != ',' && currentCharFile != '\n') {
        if (currentWordFile.Length < NMax) {
            currentWordFile.TabWord[currentWordFile.Length++] = currentCharFile;
        }
        ADVFILE();
    }
}

