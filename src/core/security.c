#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "security.h"
#include "../utils/string.h"

/* Global state for file encryption */
boolean fileEncryptionEnabled = false;

/* Magic header to identify encrypted files */
static const char *ENCRYPTED_HEADER = "GRODDIT_ENC:";
static const int HEADER_LEN = 12;

/* Encryption key */
static const char *KEY = ENCRYPTION_KEY;
static int keyLen = 0;

/* Initialize key length on first use */
static void initKeyLen(void) {
    if (keyLen == 0) {
        keyLen = str_len(KEY);
    }
}

void EnableFileEncryption(void) {
    fileEncryptionEnabled = true;
}

void DisableFileEncryption(void) {
    fileEncryptionEnabled = false;
}

void ToggleFileEncryption(void) {
    fileEncryptionEnabled = !fileEncryptionEnabled;
}

boolean IsFileEncryptionEnabled(void) {
    return fileEncryptionEnabled;
}

void EncryptString(const char *input, char *output, int outSize) {
    initKeyLen();
    
    int inputLen = str_len(input);
    int maxLen = (inputLen < outSize - 1) ? inputLen : outSize - 1;
    
    for (int i = 0; i < maxLen; i++) {
        /* XOR each character with key character */
        output[i] = input[i] ^ KEY[i % keyLen];
    }
    output[maxLen] = '\0';
}

void DecryptString(const char *input, char *output, int outSize) {
    /* XOR cipher is symmetric - decryption is same as encryption */
    EncryptString(input, output, outSize);
}

boolean IsFileEncrypted(const char *content) {
    if (content == NULL) return false;
    
    /* Check if content starts with magic header */
    for (int i = 0; i < HEADER_LEN; i++) {
        if (content[i] == '\0' || content[i] != ENCRYPTED_HEADER[i]) {
            return false;
        }
    }
    return true;
}

int WriteEncryptedFile(const char *path, const char *content) {
    if (path == NULL || content == NULL) return 0;
    
    FILE *f = fopen(path, "wb");
    if (f == NULL) {
        return 0;
    }
    
    int contentLen = str_len(content);
    
    /* Write magic header first */
    fprintf(f, "%s", ENCRYPTED_HEADER);
    
    initKeyLen();
    
    /* Write encrypted content */
    for (int i = 0; i < contentLen; i++) {
        char encrypted = content[i] ^ KEY[i % keyLen];
        fputc(encrypted, f);
    }
    
    fclose(f);
    return 1;
}

char *ReadAndDecryptFile(const char *path) {
    if (path == NULL) return NULL;
    
    FILE *f = fopen(path, "rb");
    if (f == NULL) {
        return NULL;
    }
    
    /* Get file size */
    fseek(f, 0, SEEK_END);
    long fileSize = ftell(f);
    fseek(f, 0, SEEK_SET);
    
    if (fileSize <= 0) {
        fclose(f);
        return NULL;
    }
    
    /* Allocate buffer for file content */
    char *buffer = (char *)malloc(fileSize + 1);
    if (buffer == NULL) {
        fclose(f);
        return NULL;
    }
    
    /* Read entire file */
    size_t bytesRead = fread(buffer, 1, fileSize, f);
    buffer[bytesRead] = '\0';
    fclose(f);
    
    /* Check if file is encrypted */
    if (IsFileEncrypted(buffer)) {
        /* Skip header and decrypt content */
        int encryptedLen = bytesRead - HEADER_LEN;
        char *decrypted = (char *)malloc(encryptedLen + 1);
        if (decrypted == NULL) {
            free(buffer);
            return NULL;
        }
        
        initKeyLen();
        
        /* Decrypt content after header */
        for (int i = 0; i < encryptedLen; i++) {
            decrypted[i] = buffer[HEADER_LEN + i] ^ KEY[i % keyLen];
        }
        decrypted[encryptedLen] = '\0';
        
        free(buffer);
        return decrypted;
    }
    
    /* File is not encrypted, return as-is */
    return buffer;
}
