#ifndef LIST_POST_H
#define LIST_POST_H

/* === Pendefinisian dari ADT === */

// Definisi penggunaan header
#include "post.h"
#include "boolean.h"

// Definisi constant
#define MAX_POST 300 

// Definisi structur awal Subgroddit
typedef struct {
    Post *buffer[MAX_POST];
    int nEff;
} ListPost;

/* === Pembuatan Fungsi dari ADT === */

/**
 * @brief Membuat sebuah List Post baru
 * 
 * @param L sebuah list post baru yang akan diinisiasi
 */
void createListPost(ListPost *L);

/**
 * @brief Mengecek apakah sebuah ListPost kosong atau tidak
 * 
 * @param L sebuah ListPost yang sudah terdefinisi
 * 
 * @return boolean value yang bernilai true atau tidak
 */
boolean isListPostEmpty(ListPost *L);

/**
 * @brief Mengecek apakah sebuah ListPost full atau tidak
 * 
 * @param L sebuah ListPost yang sudah terdefinisi
 * 
 * @return boolean value yang bernilai true atau tidak
 */
boolean isListPostFull(ListPost *L);

/**
 * @brief Memasukkan sebuah post ke dalam list post
 * 
 * @param L sebuah list post baru yang sudah diinisiasi
 * @param p pointer ke sebuah post yang akan dimasukkan ke dalam ListPost
 */
void insertPost(ListPost *L, Post *p);

/**
 * @brief Men-delete sebuah post berdasarkan Id 
 * 
 * @param L sebuah list post baru yang sudah diinisiasi
 * @param id id dari post yang akan di delete
 * 
 * @return mengembalikan boolean apakah post berhasil didelete atau tidak
 */
boolean deletePostByID(ListPost *L, char id[]);

/**
 * @brief Mencari sebuah post berdasarkan Id
 * 
 * @param L sebuah list post baru yang sudah diinisiasi
 * @param id id dari sebuah post yang akan dicari
 * 
 * @return mengembalikan pointer kepada post yang dicari (memberikan null apabila tidak ditemukan)
 */
Post *findPostByID(ListPost *L, char id[]);

/**
 * @brief Melakukan sorting dari sebuah ListPost berdasarkan hot
 * 
 * @param L sebuah ListPost yang terdefinisi
 * @param is_incr nilai boolean yang menyatakan apakah sorting menurun (false) atau menaik (true)
 */
void sortListPostByHot(ListPost *L, boolean is_incr);

/**
 * @brief Melakukan sorting dari sebuah ListPost berdasarkan new
 * 
 * @param L sebuah ListPost yang terdefinisi
 * @param is_incr nilai boolean yang menyatakan apakah sorting menurun (false) atau menaik (true)
 */
void sortListPostByNew(ListPost *L, boolean is_incr);

#endif