/* File: mesinkata.h */
/* Definisi Mesin Word: Model Akuisisi Versi I */

#ifndef __MESINKATA_H__
#define __MESINKATA_H__

#include "boolean.h"
#include "mesinkarakter.h"

#define NMax 1000
#define BLANK ' '
#define MAX_COMMAND_ARGS 10

typedef struct
{
   char TabWord[NMax]; /* container penyimpan kata, indeks yang dipakai [0..NMax-1] */
   int Length;
} Word;

/* State Mesin Word */
extern boolean EndWord;
extern Word currentWord;

void IgnoreBlanks();
/* Mengabaikan satu atau beberapa BLANK
   I.S. : currentChar sembarang
   F.S. : currentChar ≠ BLANK atau currentChar = MARK */

void WordEmpty();
/* Mengosongkan currentWord */

void STARTWORD();
/* I.S. : currentChar sembarang
   F.S. : EndWord = true, dan currentChar = MARK;
          atau EndWord = false, currentWord adalah kata yang sudah diakuisisi,
          currentChar karakter pertama sesudah karakter terakhir kata */

void ADVWORD();
/* I.S. : currentChar adalah karakter pertama kata yang akan diakuisisi
   F.S. : currentWord adalah kata terakhir yang sudah diakuisisi,
          currentChar adalah karakter pertama dari kata berikutnya, mungkin MARK
          Jika currentChar = MARK, EndWord = true.
   Proses : Akuisisi kata menggunakan procedure SalinWord */

void CopyWord();
/* Mengakuisisi kata, menyimpan dalam currentWord
   I.S. : currentChar adalah karakter pertama dari kata
   F.S. : currentWord berisi kata yang sudah diakuisisi;
          currentChar = BLANK atau currentChar = MARK;
          currentChar adalah karakter sesudah karakter terakhir yang diakuisisi.
          Jika panjang kata melebihi NMax, maka sisa kata "dipotong" */

void STARTWORDFILE(char *filename);
/* Mulai membaca kata dari file
   I.S. : sembarang
   F.S. : currentWord adalah kata pertama dari file */

void ADVWORDFILE();
/* Membaca kata berikutnya dari file
   Khusus untuk CSV dengan delimiter ';' */

void CopyWordCSV();
/* Menyalin kata dari CSV
   - Handle field dengan quotes: "ini text"
   - Handle field tanpa quotes: ini text
   - Stop pada delimiter ';' atau newline */

void ADVLINE();
/* ADV sampai akhir baris*/

void CLOSEWORDFILE();
/* Menutup file yang sedang dibaca */

/* utils */

boolean isWordEqual(Word w1, Word w2);
/* Mengecek apakah dua Word sama */

void WordToString(Word w, char *str);
/* Konversi Word ke string C biasa */

int WordToInt(Word w);
/* Konversi Word ke integer */

Word StringToWord(char *str);
/* Konversi string C ke Word */

/* New Helpers for Input Handling */

void ReadCommandWord(Word *command, int *argc, Word argv[], int maxArgc);
/* Membaca command dari input pengguna. 
   Membaca hingga BLANK atau newline atau semicolon. */

void ReadStringUntil(char delimiter);
/* Membaca string dari input pengguna hingga delimiter tertentu.
   Mengabaikan leading blanks. */

int ReadInt();
/* Membaca integer dari input pengguna. */

void ReadWord();
/* Wrapper untuk STARTWORD/ADVWORD untuk membaca satu kata. */

#endif