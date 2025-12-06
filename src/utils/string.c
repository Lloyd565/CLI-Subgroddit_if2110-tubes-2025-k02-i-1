#include "string.h"
#include <stdio.h>  
#include "../adt/mesinkata.h"


int str_len(const char *s) {
    int n = 0;
    while (s[n] != '\0') n++;
    return n;
}

boolean str_equal(const char *a, const char *b) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (a[i] != b[i]) return false;
        i++;
    }
    return a[i] == b[i];
}

void str_copy(char *dest, const char *src, int maxLen) {
    int i = 0;
    while (i < maxLen - 1 && src[i] != '\0') {
        dest[i] = src[i];
        i++;
    }
    dest[i] = '\0';
}

void WordToCString(Word w, char *str, int maxLen) {
    int copyLen = w.Length;
    if (copyLen >= maxLen) {
        copyLen = maxLen - 1;
    }
    
    int i;
    for (i = 0; i < copyLen; i++) {
        str[i] = w.TabWord[i];
    }
    
    str[i] = '\0';
}

void StrConcat(char *dest, const char *src) {
    int i = 0;
    while (dest[i] != '\0') i++;
    int j = 0;
    while (src[j] != '\0') {
        dest[i] = src[j];
        i++;
        j++;
    }

    dest[i] = '\0';
}

int str_atoi(const char *str) {
    int value = 0;
    int i = 0;
    while (str[i] >= '0' && str[i] <= '9') {
        value = value * 10 + (str[i] - '0');
        i++; 
    }
    return value;
}

int str_cmp(const char *s1, const char *s2) {
    int i = 0;
    while (s1[i] != '\0' && s2[i] != '\0') {
        if (s1[i] != s2[i]) {
            return (s1[i] - s2[i]);
        }
        i++;
    }
    return (s1[i] - s2[i]);
}
