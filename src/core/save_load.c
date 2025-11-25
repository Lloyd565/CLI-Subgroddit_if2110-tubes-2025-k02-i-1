#include <stdio.h>
#include <string.h>
#include "core/save_load.h"
#include "sys/stat.h"
#include "sys/time.h"

void SAVE(UserList *L, char *folder) {
    if (IsFolderNotExists(folder) == -1) {
        printf("Belum terdapat %s. Akan dilakukan pembuatan %s terlebih dahulu.\n", folder, folder);
        printf("Mohon tunggu...\n");
        PrintWithDots("1", 300);
        PrintWithDots("2", 300);
        PrintWithDots("3", 300);
        printf("%s sudah berhasil dibuat.\n", folder);
    }
    
    printf("Anda akan melakukan penyimpanan di %s. \n", folder);
    printf("Mohon tunggu...\n");
    PrintWithDots("1", 300);
    PrintWithDots("2", 300);
    PrintWithDots("3", 300);
    printf("%s sudah berhasil dibuat.\n", folder);

    // Soon to save all
}

void LoadUser(UserList *L, char *folder) {
    char path[256];
    path[0] = '\0';
    StrConcat(path, folder);
    StrConcat(path, "/user.csv");
    STARTWORDFILE(path);

    if (EOP || EndWord) {
        printf("[LoadUser] File %s tidak dapat dibuka atau kosong\n", path);
        CreateEmptyUserList(L);
        CLOSEWORDFILE();
        return;
    }
    
    CreateEmptyUserList(L);

    /* Skip header */
    while (!EndWord) {
        ADVWORDFILE();
    }
    ADVLINE();
    
    int userCnt = 0;
    while (!EOP && !EndWord) {
        User u;
        // user_id
        if (currentWord.Length == 0) break;
        WordToCString(currentWord, u.id, 64);
        ADVWORDFILE();        
        // username
        if (EndWord) {
            printf("[LoadUser] Error: username kosong untuk user %s\n", u.id);
            break;
        }
        WordToCString(currentWord, u.username, MAX_USERNAME_LEN);
        ADVWORDFILE();        
        // password
        if (EndWord) {
            printf("[LoadUser] Error: password kosong untuk user %s\n", u.id);
            break;
        }
        WordToCString(currentWord, u.password, MAX_PASSWORD_STORED_LEN);
        ADVWORDFILE();
        // karma
        if (EndWord) {
            printf("[LoadUser] Error: karma kosong untuk user %s\n", u.id);
            break;
        }
        u.karma = WordToInt(currentWord);
        ADVWORDFILE();
        // created_at
        if (EndWord) {
            printf("[LoadUser] Error: created_at kosong untuk user %s\n", u.id);
            break;
        }
        WordToCString(currentWord, u.created_at, 256);
        InsertUserLast(L, u);
        userCnt++;
        ADVLINE();
    }
    CLOSEWORDFILE();
}

void SaveUser (UserList L, char *folder) {
    char path[256];
    path[0] = '\0';
    StrConcat(path, folder);
    StrConcat(path, "/user.csv");

    FILE *f = fopen(path, "w");

    fprintf(f, "user_id;username;password;karma;created_at\n");

    UserAddress p = L.first;
    while (p != NULL) {
        fprintf(f, 
                "%s;%s;%s;%d;%s\n",
                p->info.id,
                p->info.username,
                p->info.password,
                p->info.karma,
                p->info.created_at);
        p = p->next;
    }
    fclose(f);
}

void LoadSubgroddit(ListSubGroddit *LSG, char *folder) {
    char path[256];
    path[0] = '\0';
    StrConcat(path, folder);
    StrConcat(path, "/subgroddit.csv");
    
    STARTWORDFILE(path);

    if (EOP || EndWord) {
        printf("[LoadSubGroddit] File %s tidak dapat dibuka atau kosong\n", path);
        CLOSEWORDFILE();
        return;
    }

    while (!EndWord) {
        ADVWORDFILE();
    }
    ADVLINE();

    int subCnt = 0;
    while (!EOP && !EndWord) {
        char subgroddit_id[5] = {0};
        char name[MAX_SUB_NAME] = {0};

        // subgroddit_id
        if (currentWord.Length == 0) break;
        WordToCString(currentWord, subgroddit_id, 5);
        // strip CR/LF
        int len = strlen(subgroddit_id);
        while (len > 0 && (subgroddit_id[len-1] == '\r' || subgroddit_id[len-1] == '\n')) {
            subgroddit_id[len-1] = '\0';
            len--;
        }
        ADVWORDFILE();
        // name
        if (EndWord) {
            printf("[LoadSubgroddit] Error: name kosong untuk subgroddit %s\n", subgroddit_id);
            break;
        }
        WordToCString(currentWord, name, MAX_SUB_NAME);
        // Strip CR/LF
        len = strlen(name);
        while (len > 0 && (name[len-1] == '\r' || name[len-1] == '\n')) {
            name[len-1] = '\0';
            len--;
        }
        name[MAX_SUB_NAME - 1] = '\0';
        SubGroddit *sg = createSubGroddit(subgroddit_id, name);
        if (sg != NULL) {
            insertSubGroddit(LSG, sg);
            subCnt++;
        }
        ADVLINE();
    }

    printf("[LoadSubGroddit] Berhasil memuat %d subgroddit\n", subCnt);
    CLOSEWORDFILE();
}

void LoadPost(ListSubGroddit *LSG, char *folder) {
    char path[256];
    path[0] = '\0';
    StrConcat(path, folder);
    StrConcat(path, "/post.csv");
    
    STARTWORDFILE(path);

    if (EOP || EndWord) {
        printf("[LoadPost] File %s tidak dapat dibuka atau kosong\n", path);
        CLOSEWORDFILE();
        return;
    }

    /* Skip header */
    while (!EndWord) {
        ADVWORDFILE();
    }
    ADVLINE();
    
    int postCnt = 0;
    while (!EOP && !EndWord) {
        char post_id[5];
        char subgroddit_id[5];
        char author_id[64];
        char title[256];
        char content[2048];
        char created_at[256];
        int upvotes, downvotes;

        // post_id
        if (currentWord.Length == 0) break;
        WordToCString(currentWord, post_id, 5);
        ADVWORDFILE();        
        // subgroddit_id
        if (EndWord) {
            printf("[LoadPost] Error: subgroddit_id kosong untuk post %s\n", post_id);
            break;
        }
        WordToCString(currentWord, subgroddit_id, 5);
        ADVWORDFILE();        
        // author_id
        if (EndWord) {
            printf("[LoadPost] Error: author_id kosong untuk post %s\n", post_id);
            break;
        }
        WordToCString(currentWord, author_id, 64);
        ADVWORDFILE();
        // title
        if (EndWord) {
            printf("[LoadPost] Error: title kosong untuk post %s\n", post_id);
            break;
        }
        WordToCString(currentWord, title, 256);
        ADVWORDFILE();
        // content
        if (EndWord) {
            printf("[LoadPost] Error: content kosong untuk post %s\n", post_id);
            break;
        }
        WordToCString(currentWord, content, 2048);
        ADVWORDFILE();        
        // created_at
        if (EndWord) {
            printf("[LoadPost] Error: created_at kosong untuk post %s\n", post_id);
            break;
        }
        WordToCString(currentWord, created_at, 256);
        ADVWORDFILE();
        // upvotes
        if (EndWord) {
            printf("[LoadPost] Error: upvotes kosong untuk post %s\n", post_id);
            break;
        }
        upvotes = WordToInt(currentWord);
        ADVWORDFILE();
        // downvotes
        if (EndWord) {
            printf("[LoadPost] Error: downvotes kosong untuk post %s\n", post_id);
            break;
        }
        downvotes = WordToInt(currentWord);
        // cari subgroddit
        SubGroddit *sub = findSubGrodditByID(LSG, subgroddit_id);
        if (sub != NULL) {
            Post *p = createPost(content, post_id, title, author_id);
            if (p == NULL) {
                printf("[ERROR] createPost returned NULL!\n");
                break;
            }
            p->upVote = upvotes;
            p->downVote = downvotes;
            
            // Tambahkan ke subgroddit
            addPostToSubGroddit(sub, p);
            postCnt++;
        } else {
            printf("[LoadPost] Warning: Subgroddit %s tidak ditemukan untuk post %s\n", 
                   subgroddit_id, post_id);
        }
        ADVLINE();
    }
    
    printf("[LoadPost] Berhasil memuat %d post\n", postCnt);
    CLOSEWORDFILE();
}

void LoadComment(ListSubGroddit *LSG, char *folder) {
    char path[256];
    path[0] = '\0';
    StrConcat(path, folder);
    StrConcat(path, "/comment.csv");
    
    STARTWORDFILE(path);

    if (EOP || EndWord) {
        printf("[LoadComment] File %s tidak dapat dibuka atau kosong\n", path);
        CLOSEWORDFILE();
        return;
    }

    /* Skip header */
    while (!EndWord) {
        ADVWORDFILE();
    }
    ADVLINE();
    
    int commentCnt = 0;
    while (!EOP && !EndWord) {
        int comment_id;
        char post_id[5];
        char author_id[64];
        int parent_comment_id;
        char content[2048];
        int upvotes, downvotes;

        // comment_id
        if (currentWord.Length == 0) break;
        comment_id = WordToInt(currentWord);
        ADVWORDFILE();
        
        // post_id
        if (EndWord) {
            printf("[LoadComment] Error: post_id kosong untuk comment %d\n", comment_id);
            break;
        }
        WordToCString(currentWord, post_id, 5);
        ADVWORDFILE();
        
        // author_id
        if (EndWord) {
            printf("[LoadComment] Error: author_id kosong untuk comment %d\n", comment_id);
            break;
        }
        WordToCString(currentWord, author_id, 64);
        ADVWORDFILE();
        
        // parent_comment_id
        if (EndWord) {
            printf("[LoadComment] Error: parent_comment_id kosong untuk comment %d\n", comment_id);
            break;
        }
        parent_comment_id = WordToInt(currentWord);
        ADVWORDFILE();
        
        // content
        if (EndWord) {
            printf("[LoadComment] Error: content kosong untuk comment %d\n", comment_id);
            break;
        }
        WordToCString(currentWord, content, 2048);
        ADVWORDFILE();
        
        // upvotes
        if (EndWord) {
            printf("[LoadComment] Error: upvotes kosong untuk comment %d\n", comment_id);
            break;
        }
        upvotes = WordToInt(currentWord);
        ADVWORDFILE();
        
        // downvotes
        if (EndWord) {
            printf("[LoadComment] Error: downvotes kosong untuk comment %d\n", comment_id);
            break;
        }
        downvotes = WordToInt(currentWord);
        
        Post *targetPost = NULL;
        SubGrodditNode *currSub = LSG->head;
        
        while (currSub != NULL && targetPost == NULL) {
            targetPost = findPostInSubGroddit(currSub->sub, post_id);
            currSub = currSub->next;
        }
        
        if (targetPost != NULL) {
            // Buat comment node baru
            CommentTree newComment = createTreeNode(comment_id, content);
            // Set upvote/downvote jika ada field di tree_node
            // newComment->upvotes = upvotes;
            // newComment->downvotes = downvotes;
            
            // Tentukan parent
            if (parent_comment_id == -1) {
                // Comment langsung ke post (child dari root)
                insertNode(targetPost->root, newComment);
            } else {
                // Reply ke comment lain
                CommentTree parentComment = searchbyid(targetPost->root, parent_comment_id);
                if (parentComment != NULL) {
                    insertNode(parentComment, newComment);
                } else {
                    printf("[LoadComment] Warning: Parent comment %d tidak ditemukan untuk comment %d\n",
                           parent_comment_id, comment_id);
                    // Sebagai fallback, masukkan ke root
                    insertNode(targetPost->root, newComment);
                }
            }
            commentCnt++;
        } else {
            printf("[LoadComment] Warning: Post %s tidak ditemukan untuk comment %d\n", 
                   post_id, comment_id);
        }
        
        ADVLINE();
    }
    
    printf("[LoadComment] Berhasil memuat %d comment\n", commentCnt);
    CLOSEWORDFILE();
}

// Helper
int IsFolderNotExists(char *folder) {
    struct stat st = {0};
    if (stat(folder, &st) == -1) {
        #ifdef _WIN32
            return mkdir(folder);
        #else
            return mkdir(folder, 0755);
        #endif
    }
    return 0;
}

void DelayMs(int ms) {
    clock_t start = clock();
    clock_t wait = (ms * CLOCKS_PER_SEC) / 1000;
    while ((clock() - start) < wait) {}
}

void PrintWithDots(const char *text, int dotDelayMs) {
    printf("%s", text);
    
    for (int i = 0; i < 3; i++) {
        printf(".");
        fflush(stdout);
        DelayMs(dotDelayMs);
    }
    printf("\n");
}