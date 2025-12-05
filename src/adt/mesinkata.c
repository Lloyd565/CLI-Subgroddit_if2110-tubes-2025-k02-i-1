#include <stdio.h>
#include "mesinkata.h"

boolean EndWord;
Word currentWord;

void IgnoreBlanks()
{
    /* Mengabaikan satu atau beberapa BLANK
       I.S. : currentChar sembarang
       F.S. : currentChar ≠ BLANK atau currentChar = MARK */
    while (currentChar == BLANK || currentChar == '\n' || currentChar == '\r' || currentChar == '\t')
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
    while (currentChar != BLANK &&
           currentChar != MARK &&
           currentChar != '\n' &&
           currentChar != '\r' &&
           currentChar != '\t')
    {
        if (currentWord.Length < NMax) {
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
    
    if (currentChar != EOF) {
        EndWord = false;
        CopyWordCSV();
    } else {
        EndWord = true;
        EOP = true;
    }
}

void CLOSEWORDFILE() {
    CLOSEFILE();
}

/* utils */

/* Mengecek apakah dua Word sama persis */
boolean isWordEqual(Word w1, Word w2) {
    if (w1.Length != w2.Length) return false;

    int i;
    for (i = 0; i < w1.Length; i++) {
        if (w1.TabWord[i] != w2.TabWord[i]) {
            return false;
        }
    }
    return true;
}

/* Konversi Word ke C-string biasa (null-terminated) */
void WordToString(Word w, char *str) {
    int i;
    for (i = 0; i < w.Length; i++) {
        str[i] = w.TabWord[i];
    }
    str[w.Length] = '\0';
}

/* Konversi Word yang berisi digit ke integer */
int WordToInt(Word w) {
    int sign = 1;
    int i = 0;

    if (w.Length > 0 && w.TabWord[0] == '-') {
        sign = -1;
        i = 1;
    }

    int value = 0;
    for (; i < w.Length; i++) {
        char c = w.TabWord[i];
        if (c < '0' || c > '9') {
            return 0;
        }
        value = value * 10 + (c - '0');
    }

    return sign * value;
}

/* Konversi C-string ke Word */
Word StringToWord(char *str) {
    Word w;
    int i = 0;

    while (str[i] != '\0' && i < NMax) {
        w.TabWord[i] = str[i];
        i++;
    }
    w.Length = i;

    return w;
}

/* New Helpers for Input Handling */

void ReadCommandWord(Word *command, int *argc, Word argv[], int maxArgs) {
    int i;

    /* Reset command */
    command->Length = 0;
    for (i = 0; i < NMax; i++) {
        command->TabWord[i] = '\0';
    }

    *argc = 0;

    /* Mulai baca satu baris command dari stdin */
    START();        // baca dari stdin
    IgnoreBlanks(); // lewati spasi / newline di depan

    /* Kalau langsung newline / ';' / EOF -> command kosong */
    if (currentChar == '\n' || currentChar == MARK || currentChar == EOF) {
        return;
    }

    /* ----- Baca kata pertama: command ----- */
    while (currentChar != BLANK &&
           currentChar != '\n' &&
           currentChar != MARK &&
           currentChar != EOF)
    {
        if (command->Length < NMax) {
            command->TabWord[command->Length] = currentChar;
            command->Length++;
        }
        ADV();
    }

    /* ----- Baca argumen selanjutnya ----- */
    while (currentChar != '\n' && currentChar != MARK && currentChar != EOF) {
        /* Skip spasi/tab antar argumen */
        while (currentChar == BLANK || currentChar == '\t') {
            ADV();
        }

        if (currentChar == '\n' || currentChar == MARK || currentChar == EOF) {
            break;
        }

        if (*argc < maxArgs) {
            /* Inisialisasi arg ke-*argc */
            argv[*argc].Length = 0;
            for (i = 0; i < NMax; i++) {
                argv[*argc].TabWord[i] = '\0';
            }

            /* Baca satu argumen sampai spasi/newline/';' */
            while (currentChar != BLANK &&
                   currentChar != '\n' &&
                   currentChar != MARK &&
                   currentChar != EOF)
            {
                if (argv[*argc].Length < NMax) {
                    argv[*argc].TabWord[argv[*argc].Length] = currentChar;
                    argv[*argc].Length++;
                }
                ADV();
            }

            (*argc)++;
        } else {
            /* Argumen kelebihan: baca dan buang */
            while (currentChar != BLANK &&
                   currentChar != '\n' &&
                   currentChar != MARK &&
                   currentChar != EOF)
            {
                ADV();
            }
        }
    }

    /* Di titik ini:
       - Sudah sampai ';' atau '\n' atau EOF
       - Pointer stdin ada di posisi setelah kata terakhir / sebelum newline
       - START berikutnya akan lanjut dari sini */
}



void ReadStringUntil(char delimiter) {
    /* Membaca string dari input pengguna hingga delimiter tertentu.
       Selalu mulai dari baris baru (panggil START). */

    START();            // mulai baca dari stdin (lanjutan stream)
    IgnoreBlanks();     // skip spasi/newline awal

    currentWord.Length = 0;
    while (currentChar != delimiter &&
           currentChar != '\n' &&
           currentChar != MARK &&
           currentChar != EOF)
    {
        if (currentWord.Length < NMax) {
            currentWord.TabWord[currentWord.Length++] = currentChar;
        }
        ADV();
    }
    currentWord.TabWord[currentWord.Length] = '\0';

    /* Consume delimiter kalau ada */
    if (currentChar == delimiter) {
        ADV();
    }
}


int ReadInt() {
    /* Membaca integer dari input pengguna. */
    ReadWord();
    return WordToInt(currentWord);
}

void ReadWord() {
    /* Membaca satu kata dari input pengguna, dipisah spasi/newline/';'. */

    START();            // mulai dari baris baru
    IgnoreBlanks();

    currentWord.Length = 0;
    while (currentChar != BLANK &&
           currentChar != '\n' &&
           currentChar != MARK &&
           currentChar != EOF)
    {
        if (currentWord.Length < NMax) {
            currentWord.TabWord[currentWord.Length++] = currentChar;
        }
        ADV();
    }
    currentWord.TabWord[currentWord.Length] = '\0';
}
