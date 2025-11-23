#ifndef LIST_SUBGRODDIT_H
#define LIST_SUBGRODDIT_H

/* === Pendefinisian dari ADT === */

// Definisi penggunaan header
#include "subgroddit.h"
#include "boolean.h"

// Definisi structur awal Subgroddit
typedef struct SubGrodditNode {
    SubGroddit *sub;
    struct SubGrodditNode *next;
} SubGrodditNode;

typedef struct {
    SubGrodditNode *head;
} ListSubGroddit;

/* === Pembuatan Fungsi dari ADT === */

/**
 * @brief Membuat subgroddit baru dengan struktur nama dan id yang sudah terdefinisi
 * 
 * @return Mengembalikan list subgroddit yang sudah terinisiasi
 */
ListSubGroddit *createListSubGroddit();

/**
 * @brief Memasukkan subgroddit ke dalam list subgroddit
 * 
 * @param L sebuah list subgroddit yang sudah terinisasi
 * @param S sebuah pointer ke subgroddit yang terdefinisi
 */
void insertSubGroddit(ListSubGroddit *L, SubGroddit *S);

/**
 * @brief Mencari sebuah subgroddit pada list subgroddit
 * 
 * @param L sebuah list subgroddit yang terdefinisi
 * @param name sebuah string yang merupakan nama dari subgroddit
 * 
 * @return Mengembalikan subgroddit yang dicari dan NULL jika tidak ditemukan
 */
SubGroddit *findSubGrodditByName(ListSubGroddit *L, char name[]);

/**
 * @brief Mencari sebuah subgroddit pada list subgroddit
 * 
 * @param L sebuah list subgroddit yang terdefinisi
 * @param id sebuah string yang merupakan id dari subgroddit
 * 
 * @return Mengembalikan subgroddit yang dicari dan NULL jika tidak ditemukan
 */
SubGroddit *findSubGrodditByID(ListSubGroddit *L, char id[]);

/**
 * @brief Mencari sebuah subgroddit pada list subgroddit
 * 
 * @param L sebuah list subgroddit yang terdefinisi
 * @param id sebuah string yang merupakan id dari subgroddit
 * 
 * @return Mengembalikan status dari hasil delete subgroddit
 */
boolean deleteSubGrodditByID(ListSubGroddit *L, char id[]);

/**
 * @brief Menghilangkan list subgroddit yang ada
 * 
 * @param L sebuah list subgroddit yang sudah terinisasi
 */
void destroyListSubGroddit(ListSubGroddit *L);

#endif
