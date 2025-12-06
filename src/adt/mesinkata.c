#include <stdio.h>
#include "mesinkata.h"
#include "mesinkarakter.h"

boolean EndWord;
Word currentWord;

void IgnoreBlanks(){
   while ((currentChar == BLANK || currentChar == '\n' || currentChar == '\t' || currentChar == '\r') && currentChar != MARK) /*mengabaikan Blank*/
   {
    ADV();
   }
   
}   

void STARTWORD(){
    START();
    IgnoreBlanks();
    if(currentChar == MARK){
        EndWord = true;
    }else{
        EndWord = false;
        CopyWord();
    }
}
void ADVWORD(){
    IgnoreBlanks();
    if(currentChar == MARK){
        EndWord = true;
    }else{
        CopyWord();
        IgnoreBlanks();
    }
}
void CopyWord(){
    int i = 0;
    while ((currentChar != MARK) && (currentChar != BLANK) && (currentChar != '\n') && (currentChar != '\t') && (currentChar != '\r'))
    {
        if (i < NMax)
        {
           currentWord.TabWord[i] = currentChar;
            i++;
        }
        ADV();
    }
    currentWord.Length = (i <= NMax) ? i : NMax;
    currentWord.TabWord[i] = '\0';
    
}

void STARWORD_FILE(FILE *file, char delimiter){
    START_FILE(file);
    if (currentChar == MARK)
    {
        EndWord = true;
    }else{
        EndWord = false;
        CopyWord_FILE(delimiter);
    }
    
}

void ADVWORD_FILE(char delimiter){
    if(currentChar == MARK){
        EndWord = true;
    }else{
        EndWord = false;
        CopyWord_FILE(delimiter);
    }
}

void CopyWord_FILE(char delimiter){
    int i = 0;
    currentWord.Length = 0;
    
    // Check if field starts with quote
    boolean inQuotes = false;
    if (currentChar == '"') {
        inQuotes = true;
        ADV(); // Skip opening quote
    }
    
    if (inQuotes) {
        // Read quoted field
        while (!EOP && currentChar != MARK) {
            if (currentChar == '"') {
                // Check for escaped quote ("")
                ADV();
                if (currentChar == '"') {
                    // It's an escaped quote, add one quote to result
                    if (i < NMax) {
                        currentWord.TabWord[i] = '"';
                        i++;
                    }
                    ADV();
                } else {
                    // It's the closing quote
                    break;
                }
            } else {
                // Normal character inside quotes
                if (i < NMax) {
                    currentWord.TabWord[i] = currentChar;
                    i++;
                }
                ADV();
            }
        }
        
        // Skip delimiter after closing quote
        if (currentChar == delimiter) {
            ADV();
        }
        // Handle CRLF after quoted field
        if (currentChar == '\r') {
            ADV();
        }
    } else {
        // Read unquoted field (original logic)
        while ((currentChar != MARK) && (currentChar != '\n') && (currentChar != '\r') && (currentChar != delimiter)) {
            if (i < NMax) {
                currentWord.TabWord[i] = currentChar;
                i++;
            }
            ADV();
        }
        
        if (currentChar == delimiter) {
            ADV();
        }
        // Handle CRLF after unquoted field
        if (currentChar == '\r') {
            ADV();
        }
    }
    
    currentWord.Length = (i <= NMax) ? i : NMax;
    currentWord.TabWord[i] = '\0';
}

/* Helpers */

boolean isWordEqual(Word w1, Word w2) {
    if (w1.Length != w2.Length) return false;
    
    for (int i = 0; i < w1.Length; i++) {
        if (w1.TabWord[i] != w2.TabWord[i]) {
            return false;
        }
    }
    return true;
}

void WordToString(Word w, char *str) {
    int i;
    for (i = 0; i < w.Length; i++) {
        str[i] = w.TabWord[i];
    }
    str[w.Length] = '\0';
}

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

Word StringToWord(char *str) {
    Word w;
    int i = 0;

    while (str[i] != '\0' && i < NMax) {
        w.TabWord[i] = str[i];
        i++;
    }
    w.Length = i;
    w.TabWord[i] = '\0';

    return w;
}

void ReadStringUntil(char delimiter) {
    START();
    int i = 0;
    currentWord.Length = 0;
    
    while (currentChar != delimiter && currentChar != MARK && !EOP) {
        if (i < NMax) {
            currentWord.TabWord[i] = currentChar;
            i++;
        }
        ADV();
    }

    if (currentChar == delimiter) {
        ADV();
    }
    
    currentWord.Length = i;
    currentWord.TabWord[i] = '\0';

    int start = 0;
    while (start < i && (currentWord.TabWord[start] == ' ' || 
                         currentWord.TabWord[start] == '\t' || 
                         currentWord.TabWord[start] == '\n' ||
                         currentWord.TabWord[start] == '\r')) {
        start++;
    }

    int end = i - 1;
    while (end >= start && (currentWord.TabWord[end] == ' ' || 
                            currentWord.TabWord[end] == '\t' || 
                            currentWord.TabWord[end] == '\n' ||
                            currentWord.TabWord[end] == '\r')) {
        end--;
    }

    if (start > 0 || end < i - 1) {
        int newLen = 0;
        for (int j = start; j <= end; j++) {
            currentWord.TabWord[newLen++] = currentWord.TabWord[j];
        }
        currentWord.Length = newLen;
        currentWord.TabWord[newLen] = '\0';
    }
}

void ReadCommandWord(Word *cmd, int *argc, Word argv[], int maxArgs) {
    STARTWORD();
    *cmd = currentWord;
    *argc = 0;
    
    while (!EndWord && *argc < maxArgs) {
        ADVWORD();
        if (!EndWord && currentWord.Length > 0) {
            argv[*argc] = currentWord;
            (*argc)++;
        }
    }
}