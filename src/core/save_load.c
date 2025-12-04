// #include <stdio.h>
// #include <string.h>
// #include "core/save_load.h"
// #include "sys/stat.h"
// #include "sys/time.h"
// #include <time.h>

// void SAVE(UserList *L, ListSubGroddit *LSG, User *currentUser, char *folderName) {
//     char folder[256];
//     printf("Masukkan nama folder penyimpanan: ");
//     STARTWORD();
//     WordToCString(currentWord, folder, 256);
    
//     // Copy folder name to the provided buffer
//     if (folderName != NULL) {
//         strcpy(folderName, folder);
//     }
    
//     if (IsFolderNotExists(folder) == -1) {
//         printf("Belum terdapat %s. Akan dilakukan pembuatan %s terlebih dahulu.\n", folder, folder);
//         printf("Mohon tunggu...\n");
//         PrintWithDots("1", 300);
//         PrintWithDots("2", 300);
//         PrintWithDots("3", 300);
//         printf("%s sudah berhasil dibuat.\n", folder);
//     }
    
//     printf("Anda akan melakukan penyimpanan di %s. \n", folder);
//     if (currentUser != NULL) {
//         printf("Pengguna saat ini: %s\n", currentUser->username);
//     } else {
//         printf("Pengguna saat ini: -\n");
//     }
    
//     printf("Mohon tunggu...\n");
//     PrintWithDots("1", 300);
//     SaveUser(*L, folder);
//     SaveSubgroddit(LSG, folder);
//     SavePost(LSG, folder);
//     SaveComment(LSG, folder);    
//     PrintWithDots("2", 300);
//     PrintWithDots("3", 300);
//     printf("Penyimpanan telah berhasil dilakukan!\n");
// }

// void LOAD (UserList *L, ListSubGroddit *LSG, User *currentUser) {
//     if (currentUser != NULL) {
//         printf("Anda harus keluar terlebih dahulu untuk melakukan perintah ini.\n");
//         printf(">>\n");
//         printf("Pengguna saat ini: %s\n", currentUser->username);
//         return;
//     }

//     char folder[256];

//     printf("Masukkan nama folder yang hendak dimuat: ");
//     STARTWORD();
//     WordToCString(currentWord, folder, 256);

//     if (IsFolderNotExists(folder) == -1) {
//         printf("Tidak ada folder yang dimaksud!\n");
//     }
//     printf("Anda akan melakukan pemuatan dari %s.\n", folder);
//     printf("Mohon tunggu...\n");
//     PrintWithDots("1", 300);
//     PrintWithDots("2", 300);

//     LoadUser(L, folder);
//     LoadSubgroddit(LSG, folder);
//     LoadPost(LSG, folder);
//     LoadComment(LSG, folder);
    
//     PrintWithDots("3", 300);
//     printf("Pemuatan selesai!\n");
// }

// void LoadUser(UserList *L, char *folder) {
//     char path[256];
//     path[0] = '\0';
//     StrConcat(path, folder);
//     StrConcat(path, "/user.csv");
//     STARTWORDFILE(path);

//     if (EOP || EndWord) {
//         printf("[LoadUser] File %s tidak dapat dibuka atau kosong\n", path);
//         CreateEmptyUserList(L);
//         CLOSEWORDFILE();
//         return;
//     }
    
//     CreateEmptyUserList(L);

//     /* Skip header */
//     while (!EndWord) {
//         ADVWORDFILE();
//     }
//     ADVLINE();
    
//     int userCnt = 0;
//     while (!EOP && !EndWord) {
//         User u;
//         // user_id
//         if (currentWord.Length == 0) break;
//         WordToCString(currentWord, u.id, 64);
//         ADVWORDFILE();        
//         // username
//         if (EndWord) {
//             printf("[LoadUser] Error: username kosong untuk user %s\n", u.id);
//             break;
//         }
//         WordToCString(currentWord, u.username, MAX_USERNAME_LEN);
//         ADVWORDFILE();        
//         // password
//         if (EndWord) {
//             printf("[LoadUser] Error: password kosong untuk user %s\n", u.id);
//             break;
//         }
//         WordToCString(currentWord, u.password, MAX_PASSWORD_STORED_LEN);
//         ADVWORDFILE();
//         // karma
//         if (EndWord) {
//             printf("[LoadUser] Error: karma kosong untuk user %s\n", u.id);
//             break;
//         }
//         u.karma = WordToInt(currentWord);
//         ADVWORDFILE();
//         // created_at
//         if (EndWord) {
//             printf("[LoadUser] Error: created_at kosong untuk user %s\n", u.id);
//             break;
//         }
//         WordToCString(currentWord, u.created_at, 256);
//         InsertUserLast(L, u);
//         userCnt++;
//         ADVLINE();
//     }
//     CLOSEWORDFILE();
// }

// void LoadSubgroddit(ListSubGroddit *LSG, char *folder) {
//     char path[256];
//     path[0] = '\0';
//     StrConcat(path, folder);
//     StrConcat(path, "/subgroddit.csv");
    
//     STARTWORDFILE(path);

//     if (EOP || EndWord) {
//         printf("[LoadSubGroddit] File %s tidak dapat dibuka atau kosong\n", path);
//         CLOSEWORDFILE();
//         return;
//     }

//     while (!EndWord) {
//         ADVWORDFILE();
//     }
//     ADVLINE();

//     int subCnt = 0;
//     while (!EOP && !EndWord) {
//         char subgroddit_id[5] = {0};
//         char name[MAX_SUB_NAME] = {0};

//         // subgroddit_id
//         if (currentWord.Length == 0) break;
//         WordToCString(currentWord, subgroddit_id, 5);
//         // strip CR/LF
//         int len = strlen(subgroddit_id);
//         while (len > 0 && (subgroddit_id[len-1] == '\r' || subgroddit_id[len-1] == '\n')) {
//             subgroddit_id[len-1] = '\0';
//             len--;
//         }
//         ADVWORDFILE();
//         // name
//         if (EndWord) {
//             printf("[LoadSubgroddit] Error: name kosong untuk subgroddit %s\n", subgroddit_id);
//             break;
//         }
//         WordToCString(currentWord, name, MAX_SUB_NAME);
//         // Strip CR/LF
//         len = strlen(name);
//         while (len > 0 && (name[len-1] == '\r' || name[len-1] == '\n')) {
//             name[len-1] = '\0';
//             len--;
//         }
//         name[MAX_SUB_NAME - 1] = '\0';
//         SubGroddit *sg = createSubGroddit(subgroddit_id, name);
//         if (sg != NULL) {
//             insertSubGroddit(LSG, sg);
//             subCnt++;
//         }
//         ADVLINE();
//     }

//     printf("[LoadSubGroddit] Berhasil memuat %d subgroddit\n", subCnt);
//     CLOSEWORDFILE();
// }

// void LoadPost(ListSubGroddit *LSG, char *folder) {
//     char path[256];
//     path[0] = '\0';
//     StrConcat(path, folder);
//     StrConcat(path, "/post.csv");
    
//     STARTWORDFILE(path);

//     if (EOP || EndWord) {
//         printf("[LoadPost] File %s tidak dapat dibuka atau kosong\n", path);
//         CLOSEWORDFILE();
//         return;
//     }

//     /* Skip header */
//     while (!EndWord) {
//         ADVWORDFILE();
//     }
//     ADVLINE();
    
//     int postCnt = 0;
//     while (!EOP && !EndWord) {
//         char post_id[5];
//         char subgroddit_id[5];
//         char author_id[64];
//         char title[256];
//         char content[2048];
//         char created_at[256];
//         int upvotes, downvotes;

//         // post_id
//         if (currentWord.Length == 0) break;
//         WordToCString(currentWord, post_id, 5);
//         ADVWORDFILE();        
//         // subgroddit_id
//         if (EndWord) {
//             printf("[LoadPost] Error: subgroddit_id kosong untuk post %s\n", post_id);
//             break;
//         }
//         WordToCString(currentWord, subgroddit_id, 5);
//         ADVWORDFILE();        
//         // author_id
//         if (EndWord) {
//             printf("[LoadPost] Error: author_id kosong untuk post %s\n", post_id);
//             break;
//         }
//         WordToCString(currentWord, author_id, 64);
//         ADVWORDFILE();
//         // title
//         if (EndWord) {
//             printf("[LoadPost] Error: title kosong untuk post %s\n", post_id);
//             break;
//         }
//         WordToCString(currentWord, title, 256);
//         ADVWORDFILE();
//         // content
//         if (EndWord) {
//             printf("[LoadPost] Error: content kosong untuk post %s\n", post_id);
//             break;
//         }
//         WordToCString(currentWord, content, 2048);
//         ADVWORDFILE();        
//         // created_at
//         if (EndWord) {
//             printf("[LoadPost] Error: created_at kosong untuk post %s\n", post_id);
//             break;
//         }
//         WordToCString(currentWord, created_at, 256);
//         ADVWORDFILE();
//         // upvotes
//         if (EndWord) {
//             printf("[LoadPost] Error: upvotes kosong untuk post %s\n", post_id);
//             break;
//         }
//         upvotes = WordToInt(currentWord);
//         ADVWORDFILE();
//         // downvotes
//         if (EndWord) {
//             printf("[LoadPost] Error: downvotes kosong untuk post %s\n", post_id);
//             break;
//         }
//         downvotes = WordToInt(currentWord);
//         // cari subgroddit
//         SubGroddit *sub = findSubGrodditByID(LSG, subgroddit_id);
//         if (sub != NULL) {
//             Post *p = createPost(content, post_id, title, author_id);
//             if (p == NULL) {
//                 printf("[ERROR] createPost returned NULL!\n");
//                 break;
//             }
//             // Override created_at with loaded value
//             if (p->created_at != NULL) {
//                 free(p->created_at);
//             }
//             p->created_at = malloc(str_len(created_at) + 1);
//             if (p->created_at != NULL) {
//                 str_copy(p->created_at, created_at, str_len(created_at) + 1);
//             }
//             p->upVote = upvotes;
//             p->downVote = downvotes;
            
//             // Tambahkan ke subgroddit
//             addPostToSubGroddit(sub, p);
//             postCnt++;
//         } else {
//             printf("[LoadPost] Warning: Subgroddit %s tidak ditemukan untuk post %s\n", 
//                    subgroddit_id, post_id);
//         }
//         ADVLINE();
//     }
    
//     printf("[LoadPost] Berhasil memuat %d post\n", postCnt);
//     CLOSEWORDFILE();
// }

// void LoadComment(ListSubGroddit *LSG, char *folder) {
//     char path[256];
//     path[0] = '\0';
//     StrConcat(path, folder);
//     StrConcat(path, "/comment.csv");
    
//     STARTWORDFILE(path);

//     if (EOP || EndWord) {
//         printf("[LoadComment] File %s tidak dapat dibuka atau kosong\n", path);
//         CLOSEWORDFILE();
//         return;
//     }

//     /* Skip header */
//     while (!EndWord) {
//         ADVWORDFILE();
//     }
//     ADVLINE();
    
//     int commentCnt = 0;
//     while (!EOP && !EndWord) {
//         int comment_id;
//         char post_id[5];
//         char author_id[64];
//         int parent_comment_id;
//         char content[2048];
//         int upvotes, downvotes;

//         // comment_id
//         if (currentWord.Length == 0) break;
//         comment_id = WordToInt(currentWord);
//         ADVWORDFILE();
        
//         // post_id
//         if (EndWord) {
//             printf("[LoadComment] Error: post_id kosong untuk comment %d\n", comment_id);
//             break;
//         }
//         WordToCString(currentWord, post_id, 5);
//         ADVWORDFILE();
        
//         // author_id
//         if (EndWord) {
//             printf("[LoadComment] Error: author_id kosong untuk comment %d\n", comment_id);
//             break;
//         }
//         WordToCString(currentWord, author_id, 64);
//         ADVWORDFILE();
        
//         // parent_comment_id
//         if (EndWord) {
//             printf("[LoadComment] Error: parent_comment_id kosong untuk comment %d\n", comment_id);
//             break;
//         }
//         parent_comment_id = WordToInt(currentWord);
//         ADVWORDFILE();
        
//         // content
//         if (EndWord) {
//             printf("[LoadComment] Error: content kosong untuk comment %d\n", comment_id);
//             break;
//         }
//         WordToCString(currentWord, content, 2048);
//         ADVWORDFILE();
        
//         // upvotes
//         if (EndWord) {
//             printf("[LoadComment] Error: upvotes kosong untuk comment %d\n", comment_id);
//             break;
//         }
//         upvotes = WordToInt(currentWord);
//         ADVWORDFILE();
        
//         // downvotes
//         if (EndWord) {
//             printf("[LoadComment] Error: downvotes kosong untuk comment %d\n", comment_id);
//             break;
//         }
//         downvotes = WordToInt(currentWord);
        
//         Post *targetPost = NULL;
//         SubGrodditNode *currSub = LSG->head;
        
//         while (currSub != NULL && targetPost == NULL) {
//             targetPost = findPostInSubGroddit(currSub->sub, post_id);
//             currSub = currSub->next;
//         }
        
//         if (targetPost != NULL) {
//             // Buat comment node baru
//             CommentTree newComment = createTreeNode(comment_id, content);
            
//             if (parent_comment_id == -1) {
//                 insertNode(targetPost->root, newComment);
//             } else {
//                 CommentTree parentComment = searchbyid(targetPost->root, parent_comment_id);
//                 if (parentComment != NULL) {
//                     insertNode(parentComment, newComment);
//                 } else {
//                     printf("[LoadComment] Warning: Parent comment %d tidak ditemukan untuk comment %d\n",
//                            parent_comment_id, comment_id);
//                     insertNode(targetPost->root, newComment);
//                 }
//             }
//             commentCnt++;
//         } else {
//             printf("[LoadComment] Warning: Post %s tidak ditemukan untuk comment %d\n", 
//                    post_id, comment_id);
//         }
        
//         ADVLINE();
//     }
    
//     printf("[LoadComment] Berhasil memuat %d comment\n", commentCnt);
//     CLOSEWORDFILE();
// }

// void SaveUser (UserList L, char *folder) {
//     char path[256];
//     path[0] = '\0';
//     StrConcat(path, folder);
//     StrConcat(path, "/user.csv");

//     FILE *f = fopen(path, "w");

//     fprintf(f, "user_id;username;password;karma;created_at\n");

//     UserAddress p = L.first;
//     while (p != NULL) {
//         fprintf(f, 
//                 "%s;%s;%s;%d;%s\n",
//                 p->info.id,
//                 p->info.username,
//                 p->info.password,
//                 p->info.karma,
//                 p->info.created_at);
//         p = p->next;
//     }
//     fclose(f);
// }

// void SaveSubgroddit(ListSubGroddit *LSG, char *folder) {
//     char path[256];
//     path[0] = '\0';
//     StrConcat(path, folder);
//     StrConcat(path, "/subgroddit.csv");

//     FILE *f = fopen(path, "w");
//     if (f == NULL) {
//         printf("[SaveSubgroddit] Error: Tidak dapat membuka file %s\n", path);
//         return;
//     }

//     fprintf(f, "subgroddit_id;name\n");

//     SubGrodditNode *curr = LSG->head;
//     int subCnt = 0;
//     while (curr != NULL) {
//         fprintf(f, "%s;%s\n",
//                 curr->sub->id,
//                 curr->sub->name);
//         subCnt++;
//         curr = curr->next;
//     }
//     fclose(f);
//     printf("[SaveSubgroddit] Berhasil menyimpan %d subgroddit\n", subCnt);
// }

// void SavePost(ListSubGroddit *LSG, char *folder) {
//     char path[256];
//     path[0] = '\0';
//     StrConcat(path, folder);
//     StrConcat(path, "/post.csv");

//     FILE *f = fopen(path, "w");
//     if (f == NULL) {
//         printf("[SavePost] Error: Tidak dapat membuka file %s\n", path);
//         return;
//     }

//     fprintf(f, "post_id;subgroddit_id;author_id;title;content;created_at;upvotes;downvotes\n");

//     SubGrodditNode *currSub = LSG->head;
//     int postCnt = 0;
    
//     while (currSub != NULL) {
//         PostNode *currPost = currSub->sub->posts.head;
        
//         while (currPost != NULL) {
//             Post *p = currPost->post;
            
//             boolean needQuotes = false;
//             for (int i = 0; p->content[i] != '\0'; i++) {
//                 if (p->content[i] == ';' || p->content[i] == '\n' || p->content[i] == '"') {
//                     needQuotes = true;
//                     break;
//                 }
//             }

//             boolean titleNeedQuotes = false;
//             for (int i = 0; p->title[i] != '\0'; i++) {
//                 if (p->title[i] == ';' || p->title[i] == '\n' || p->title[i] == '"') {
//                     titleNeedQuotes = true;
//                     break;
//                 }
//             }
            
//             fprintf(f, "%s;%s;%s;",
//                     p->id,
//                     currSub->sub->id,
//                     p->author_id);
            
//             if (titleNeedQuotes) {
//                 fprintf(f, "\"");
//                 for (int i = 0; p->title[i] != '\0'; i++) {
//                     if (p->title[i] == '"') fprintf(f, "\"\""); // Escape quotes
//                     else fprintf(f, "%c", p->title[i]);
//                 }
//                 fprintf(f, "\";");
//             } else {
//                 fprintf(f, "%s;", p->title);
//             }
//             if (needQuotes) {
//                 fprintf(f, "\"");
//                 for (int i = 0; p->content[i] != '\0'; i++) {
//                     if (p->content[i] == '"') fprintf(f, "\"\""); // Escape quotes
//                     else fprintf(f, "%c", p->content[i]);
//                 }
//                 fprintf(f, "\"");
//             } else {
//                 fprintf(f, "%s", p->content);
//             }

//             if (p->created_at != NULL) {
//                 fprintf(f, ";%s", p->created_at);
//             } else {
//                 // Fallback: use current timestamp if created_at is NULL
//                 time_t now = time(NULL);
//                 struct tm *tm_info = localtime(&now);
//                 char timestamp[20];
//                 strftime(timestamp, sizeof(timestamp), "%Y-%m-%d %H:%M:%S", tm_info);
//                 fprintf(f, ";%s", timestamp);
//             }
            
//             fprintf(f, ";%d;%d\n",
//                     p->upVote,
//                     p->downVote);
            
//             postCnt++;
//             currPost = currPost->next;
//         }
//         currSub = currSub->next;
//     }
//     fclose(f);
//     printf("[SavePost] Berhasil menyimpan %d post\n", postCnt);
// }

// void SaveComment(ListSubGroddit *LSG, char *folder) {
//     char path[256];
//     path[0] = '\0';
//     StrConcat(path, folder);
//     StrConcat(path, "/comment.csv");

//     FILE *f = fopen(path, "w");
//     if (f == NULL) {
//         printf("[SaveComment] Error: Tidak dapat membuka file %s\n", path);
//         return;
//     }

//     fprintf(f, "comment_id;post_id;author_id;parent_comment_id;content;upvotes;downvotes\n");

//     SubGrodditNode *currSub = LSG->head;
//     int commentCnt = 0;
    
//     while (currSub != NULL) {
//         PostNode *currPost = currSub->sub->posts.head;
        
//         while (currPost != NULL) {
//             Post *p = currPost->post;
//             if (p->root != NULL) {
//                 for (int i = 0; i < p->root->numChildren; i++) {
//                     SaveCommentRecursive(f, p->root->children[i], p->id, -1, &commentCnt);
//                 }
//             }
            
//             currPost = currPost->next;
//         }
//         currSub = currSub->next;
//     }
//     fclose(f);
//     printf("[SaveComment] Berhasil menyimpan %d comment\n", commentCnt);
// }

// // Helper
// int IsFolderNotExists(char *folder) {
//     struct stat st = {0};
//     if (stat(folder, &st) == -1) {
//         #ifdef _WIN32
//             return mkdir(folder);
//         #else
//             return mkdir(folder, 0755);
//         #endif
//     }
//     return 0;
// }

// void DelayMs(int ms) {
//     clock_t start = clock();
//     clock_t wait = (ms * CLOCKS_PER_SEC) / 1000;
//     while ((clock() - start) < wait) {}
// }

// void PrintWithDots(const char *text, int dotDelayMs) {
//     printf("%s", text);
    
//     for (int i = 0; i < 3; i++) {
//         printf(".");
//         fflush(stdout);
//         DelayMs(dotDelayMs);
//     }
//     printf("\n");
// }

// void SaveCommentRecursive(FILE *f, CommentTree node, char *post_id, int parent_id, int *count) {
//     if (node == NULL || node->id == -1) return;
    
//     boolean needQuotes = false;
//     for (int i = 0; node->content[i] != '\0'; i++) {
//         if (node->content[i] == ';' || node->content[i] == '\n' || node->content[i] == '"') {
//             needQuotes = true;
//             break;
//         }
//     }
    
//     fprintf(f, "%d;%s;author_id;%d;",
//             node->id,
//             post_id,
//             parent_id);
    
//     // Write content
//     if (needQuotes) {
//         fprintf(f, "\"");
//         for (int i = 0; node->content[i] != '\0'; i++) {
//             if (node->content[i] == '"') fprintf(f, "\"\"");
//             else fprintf(f, "%c", node->content[i]);
//         }
//         fprintf(f, "\"");
//     } else {
//         fprintf(f, "%s", node->content);
//     }
    
//     fprintf(f, ";0;0\n");
//     (*count)++;

//     for (int i = 0; i < node->numChildren; i++) {
//         SaveCommentRecursive(f, node->children[i], post_id, node->id, count);
//     }
// }