/* File: mesinkarakter.h */
/* Definisi Mesin Karakter */

#ifndef __MESIN_KAR_H_
#define __MESIN_KAR_H_

#include "boolean.h"
#include <stdio.h>

#define MARK ';'
/* State Mesin */
extern char currentChar;
extern boolean EOP;

typedef enum {
    MODE_STDIN,
    MODE_FILE
} InputMode;

extern InputMode inputMode;
extern FILE *pita;

void START();
/* Mesin siap dioperasikan. Pita disiapkan untuk dibaca.
   Karakter pertama yang ada pada pita posisinya adalah pada jendela.
   I.S. : sembarang
   F.S. : currentChar adalah karakter pertama pada pita
          Jika currentChar != MARK maka EOP akan padam (false)
          Jika currentChar = MARK maka EOP akan menyala (true) */

void ADV();
/* Pita dimajukan satu karakter.
   I.S. : Karakter pada jendela = currentChar, currentChar != MARK
   F.S. : currentChar adalah karakter berikutnya dari currentChar yang lama,
          currentChar mungkin = MARK
          Jika  currentChar = MARK maka EOP akan menyala (true) */

void STARTFILE(char *filename);
/* Membaca dari file
   I.S. : sembarang
   F.S. : currentChar adalah karakter pertama dari file
          EOP = true jika file kosong atau gagal dibuka */

void ADVFILE();
/* Majukan karakter dari file */

void CLOSEFILE();
/* Menutup file yang sedang dibaca */

#endif