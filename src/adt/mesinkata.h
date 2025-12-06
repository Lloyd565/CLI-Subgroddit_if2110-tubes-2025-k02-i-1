/* File: mesinkata.h */
#ifndef __MESINKATA_H__
#define __MESINKATA_H__

#include "boolean.h"
#include "mesinkarakter.h"

#define NMax 1000
#define BLANK ' '
#define MAX_COMMAND_ARGS 10

typedef struct
{
   char TabWord[NMax];
   int Length;
} Word;

extern boolean EndWord;
extern Word currentWord;

void IgnoreBlanks();
void STARTWORD();
void ADVWORD();
void CopyWord();

// Fungsi untuk membaca file
void STARWORD_FILE(FILE *file, char delimiter);
void ADVWORD_FILE(char delimiter);
void CopyWord_FILE(char delimiter);

// Helper functions
boolean isWordEqual(Word w1, Word w2);
void WordToString(Word w, char *str);
int WordToInt(Word w);
Word StringToWord(char *str);

void ReadCommandWord(Word *cmd, int *argc, Word argv[], int maxArgs);
void ReadStringUntil(char delimiter);

#endif