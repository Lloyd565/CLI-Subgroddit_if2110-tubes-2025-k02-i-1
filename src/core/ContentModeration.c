#include "ContentModeration.h"
#include "../utils/string.h"
#include "save_load.h"
#define MAXBADWORDLEN 100

static struct {
    char **words;
    int count;
    int capacity;
} banWordList = {NULL, 0, 0};

void createBanWordList(char *folder){
    char filename[256];
    snprintf(filename, sizeof(filename), "%s/bannedword.txt", folder);
    banWordList.capacity=16;
    banWordList.words=malloc((sizeof(char *))*banWordList.capacity);
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("File %s tidak dapat dibuka\n", filename);
        return;
    }
    STARWORD_FILE(file, ',');
    int i=0;
    while (!EOP)
    {
        if (EndWord || currentWord.Length == 0) break;
        if(i>=banWordList.capacity){
            banWordList.capacity*=2;
            banWordList.words=realloc(banWordList.words, sizeof(char *) * banWordList.capacity);
        }
        banWordList.words[i]=malloc(sizeof(char)*currentWord.Length+1);
        WordToCString(currentWord, banWordList.words[i], currentWord.Length+1);
        banWordList.count++;
        i++;
        IgnoreBlanks();
        if (currentChar == '\n') ADV();
        ADVWORD_FILE(',');
    }
}

char *CheckBanWord(char *content) {
    if (content == NULL || banWordList.count == 0) return NULL;    
    FILE *tempFile = tmpfile(); //bikin file temporary njir
    if (tempFile == NULL) return NULL;
    fputs(content, tempFile);
    fputc(';', tempFile);  // Add MARK at end
    rewind(tempFile);
    STARWORD_FILE(tempFile, ' ');
    while (!EOP) {
        for (int i = 0; i < banWordList.count; i++) {
            if (str_equal(currentWord.TabWord, banWordList.words[i])) {
                fclose(tempFile);
                return banWordList.words[i];
            }
        }
        while (currentChar == '\n') ADV();
        ADVWORD_FILE(' ');
    }
    for (int i = 0; i < banWordList.count; i++) {
                if (str_equal(currentWord.TabWord, banWordList.words[i])) {
                    fclose(tempFile);
                    return banWordList.words[i];
                }
            }
    fclose(tempFile);
    return NULL;
}