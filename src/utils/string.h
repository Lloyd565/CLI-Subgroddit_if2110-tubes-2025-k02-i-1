#ifndef UTIL_STRING_H
#define UTIL_STRING_H

#include "../adt/boolean.h"
#include "../adt/mesinkata.h"


/* Mengembalikan panjang string (tidak termasuk '\0') */
int str_len(const char *s);

/* Mengembalikan true jika dua string sama persis */
boolean str_equal(const char *a, const char *b);

/* Menyalin src ke dest dengan batas maxLen (selalu menutup '\0') */
void str_copy(char *dest, const char *src, int maxLen);

/* Konversi Word (mesin kata) ke C-string biasa */
void WordToCString(Word w, char *str, int maxLen);

/* Menggabungkan 2 buah string berbeda*/
void StrConcat(char *dest, const char *src);

/* konversi string ke integer */
int str_atoi(const char *str);

/* Membandingkan dua string string, return 0 jika sama */
int str_cmp(const char *s1, const char *s2);

#endif
