#ifndef __SECURITY_H
#define __SECURITY_H

#include "../adt/boolean.h"

/* ====== FILE ENCRYPTION STATE ====== */
/*
 * File encryption can be toggled on/off freely.
 * When enabled, all saved CSV files will be encrypted using XOR cipher.
 * When loading, the system auto-detects if file is encrypted.
 */
extern boolean fileEncryptionEnabled;

/* ====== ENCRYPTION KEY ====== */
#define ENCRYPTION_KEY "GrodditSecure2025"

/* ====== FILE ENCRYPTION FUNCTIONS ====== */

/* Enable file encryption for save operations */
void EnableFileEncryption(void);

/* Disable file encryption for save operations */
void DisableFileEncryption(void);

/* Toggle file encryption on/off */
void ToggleFileEncryption(void);

/* Check if file encryption is currently enabled */
boolean IsFileEncryptionEnabled(void);

/* 
 * Encrypt a string using XOR cipher
 * Input: plaintext string, output buffer, output buffer size
 * Output is null-terminated
 */
void EncryptString(const char *input, char *output, int outSize);

/*
 * Decrypt a string using XOR cipher (same as encrypt due to XOR properties)
 * Input: encrypted string, output buffer, output buffer size
 * Output is null-terminated
 */
void DecryptString(const char *input, char *output, int outSize);

/*
 * Encrypt file content and write to file
 * Returns 1 on success, 0 on failure
 */
int WriteEncryptedFile(const char *path, const char *content);

/*
 * Read file and decrypt content if encrypted
 * Returns dynamically allocated string (caller must free), or NULL on failure
 * Auto-detects if file is encrypted based on header
 */
char *ReadAndDecryptFile(const char *path);

/*
 * Check if file content appears to be encrypted
 * Encrypted files start with magic header "GRODDIT_ENC:"
 */
boolean IsFileEncrypted(const char *content);

#endif
