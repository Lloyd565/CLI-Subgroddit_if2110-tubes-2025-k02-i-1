#include <stdio.h>
#include "mesinkata.h"

boolean EndWord;
Word currentWord;

void IgnoreBlanks()
{
    /* Mengabaikan satu atau beberapa BLANK
       I.S. : currentChar sembarang
       F.S. : currentChar ≠ BLANK atau currentChar = MARK */
    while (currentChar == BLANK)
    {
        ADV();
    }
}

void WordEmpty() {
    currentWord.Length = 0;
    for (int i = 0; i < NMax; i++) {
        currentWord.TabWord[i] = '\0';
    }
}

void STARTWORD()
{
    /* I.S. : currentChar sembarang
       F.S. : EndWord = true, dan currentChar = MARK;
              atau EndWord = false, currentWord adalah kata yang sudah diakuisisi,
              currentChar karakter pertama sesudah karakter terakhir kata */
    START();
    IgnoreBlanks();
    if (currentChar == MARK)
    {
        EndWord = true;
    }
    else
    {
        EndWord = false;
        CopyWord();
    }
}

void ADVWORD()
{
    /* I.S. : currentChar adalah karakter pertama kata yang akan diakuisisi
       F.S. : currentWord adalah kata terakhir yang sudah diakuisisi,
              currentChar adalah karakter pertama dari kata berikutnya, mungkin MARK
              Jika currentChar = MARK, EndWord = true.
       Proses : Akuisisi kata menggunakan procedure CopyWord */
    IgnoreBlanks();
    if (currentChar == MARK)
    {
        EndWord = true;
    }
    else
    {
        EndWord = false;
        CopyWord();
        IgnoreBlanks();
    }
}

void CopyWord()
{
    /* Mengakuisisi kata, menyimpan dalam currentWord
       I.S. : currentChar adalah karakter pertama dari kata
       F.S. : currentWord berisi kata yang sudah diakuisisi;
              currentChar = BLANK atau currentChar = MARK;
              currentChar adalah karakter sesudah karakter terakhir yang diakuisisi.
              Jika panjang kata melebihi CAPACITY, maka sisa kata terpotong */
    currentWord.Length = 0;
    while (currentChar != BLANK && currentChar != MARK)
    {
        if (currentWord.Length < NMax)
        { // jika lebih akan terpotong
            currentWord.TabWord[currentWord.Length++] = currentChar;
            ADV();
        }
        else
            break;
    }
}

void STARTWORDFILE(char *filename) {
    STARTFILE(filename);
    if (EOP) {
        EndWord = true;
        return;
    }
    
    EndWord = false;
    CopyWordCSV();
}

void ADVWORDFILE() {
    if (currentChar == ';') {
        ADVFILE();
    }
    
    if (currentChar == '\n' || currentChar == EOF) {
        EndWord = true;
    } else {
        EndWord = false;
        CopyWordCSV();
    }    
}

void CopyWordCSV() {
    WordEmpty();

    /* Field quotes: "..." */
    if (currentChar == '"') {
        ADVFILE(); // skip opening quote

        while (currentChar != '"' &&
               currentChar != EOF &&
               currentWord.Length < NMax) {

            currentWord.TabWord[currentWord.Length] = currentChar;
            currentWord.Length++;
            ADVFILE();
        }

        currentWord.TabWord[currentWord.Length] = '\0';

        if (currentChar == '"')
            ADVFILE(); // skip closing quote

        return;
    }

    /* Field tanpa quotes */
    while (currentChar != ';' &&
           currentChar != '\n' &&
           currentChar != EOF &&
           currentWord.Length < NMax) {

        currentWord.TabWord[currentWord.Length] = currentChar;
        currentWord.Length++;
        ADVFILE();
    }

    currentWord.TabWord[currentWord.Length] = '\0';
}

void ADVLINE() {
    while (currentChar != '\n' && currentChar != EOF) {
        ADVFILE();
    }
    if (currentChar == '\n') {
        ADVFILE();
    }
}

void CLOSEWORDFILE() {
    CLOSEFILE();
}