#ifndef SUBGRODDIT_H
#define SUBGRODDIT_H

/* === Pendefinisian dari ADT === */

// Definisi penggunaan header
#include "ListPost.h"

// Definisi constant
#define MAX_SUB_NAME 256

// Definisi structur awal Subgroddit
typedef struct post Post;

#include "ListPost.h"

#define MAX_SUB_NAME 256

typedef struct subgroddit {
    char id[5];                    
    char name[MAX_SUB_NAME];        
    ListPost posts;                 
} SubGroddit;

/* === Pembuatan Fungsi dari ADT === */

/**
 * @brief Membuat subgroddit baru dengan struktur nama dan id yang sudah terdefinisi
 * 
 * @param id sebuah char sebagai id dari subgroddit
 * @param name string untuk nama dari subgroddit
 * 
 * @return Mengembalikan subgroddit yang sudah terinisasi
 */
SubGroddit *createSubGroddit(char id[], char name[]);

/**
 * @brief Mengambil id dari sebuah subgroddit
 * 
 * @param S pointer kepada subgroddit yang sudah terdefinisi
 * 
 * @return Sebuah id dari subgroddit
 */
char *getSubGrodditID(SubGroddit *S);

/**
 * @brief Mengambil nama dari sebuah subgroddit
 * 
 * @param S pointer kepada subgroddit yang sudah terdefinisi
 * 
 * @return Sebuah nama dari subgroddit
 */
char *getSubGrodditName(SubGroddit *S);

/**
 * @brief Membuat subgroddit baru dengan struktur nama dan id yang sudah terdefinisi
 * 
 * @param S sebuah pointer kepada subgroddit yang akan diisi
 * @param p sebuah post yang nantinya akan dimasukkan ke dalam subgroddit
 */
void addPostToSubGroddit(SubGroddit *S, Post *p);

/**
 * @brief Melakukan sorting post dalam subgroddit berdasarkan hot (banyak upvotes)
 * 
 * @param S sebuah pointer kepada subgroddit
 * @param is_incr boolean yang mengecek apakah list menurun atau menaik 
 */
void sortSubGrodditHot(SubGroddit *S, boolean is_incr);

/**
 * @brief Melakukan sorting post dalam subgroddit berdasarkan new (waktu pembuatan post)
 * 
 * @param S sebuah pointer kepada subgroddit
 * @param is_incr boolean yang mengecek apakah list menurun atau menaik 
 */
void sortSubGrodditNew(SubGroddit *S, boolean is_incr);

/**
 * @brief Mencari sebuah post dalam sebuah subgroddit
 * 
 * @param S pointer kepada subgroddit yang sudah terdefinisi
 * @param id id dari sebuah post
 * 
 * @return Sebuah id dari subgroddit
 */
Post *findPostInSubGroddit(SubGroddit *S, char id[]);

/**
 * @brief Menghilangkan sebuah SubGroddit
 * 
 * @param S sebuah pointer kepada SubGroddit yang sudah terdefinisi
 */
void deleteSubGroddit(SubGroddit *S);

#endif