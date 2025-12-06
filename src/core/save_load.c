#include <stdio.h>
#include <stdlib.h>
#include "save_load.h"
#include "sys/stat.h"
#include "sys/time.h"
#include <time.h>
#include "social.h"
#include "postController.h"
#include "subgrodditController.h"
#include "../adt/VoteList.h"
#include "../adt/CommentTree.h"
#include "../utils/string.h"

void SAVE(UserList *L, ListSubGroddit *LSG, User *currentUser, char *folderName) {
    char folder[256];
    printf("Masukkan nama folder penyimpanan: ");
    STARTWORD();
    WordToCString(currentWord, folder, 256);
    
    if (folderName != NULL) {
        str_copy(folderName, folder, 256);
    }
    
    if (!FolderExists(folder)) {
        printf("Belum terdapat %s. Akan dilakukan pembuatan %s terlebih dahulu.\n", folder, folder);
        printf("Mohon tunggu...\n");
        PrintWithDots("1", 300);
        PrintWithDots("2", 300);
        CreateFolder(folder);
        PrintWithDots("3", 300);
        printf("%s sudah berhasil dibuat.\n", folder);
    }

    printf("Anda akan melakukan penyimpanan di %s.\n", folder);
    if (currentUser != NULL) {
        printf("Pengguna saat ini: %s\n", currentUser->username);
    } else {
        printf("Pengguna saat ini: -\n");
    }
    
    printf("Mohon tunggu...\n");
    PrintWithDots("1", 300);
    SaveSecurityConfig(folder);
    SaveUser(*L, folder);
    SaveSubgroddit(LSG, folder);
    SavePost(LSG, folder);
    SaveComment(LSG, folder);    
    SaveSocial(folder);
    SaveVoting(folder);
    PrintWithDots("2", 300);
    PrintWithDots("3", 300);
    printf("Penyimpanan telah berhasil dilakukan!\n");
}

void LOAD(UserList *L, ListSubGroddit *LSG, User *currentUser) {
    if (currentUser != NULL) {
        printf("Anda harus keluar terlebih dahulu untuk melakukan perintah ini.\n");
        printf(">>\n");
        printf("Pengguna saat ini: %s\n", currentUser->username);
        return;
    }

    char folder[256];
    printf("Masukkan nama folder yang hendak dimuat: ");
    STARTWORD();
    WordToCString(currentWord, folder, 256);

    if (!FolderExists(folder)) {
        printf("Tidak ada folder yang dimaksud!\n");
        return;
    }
    
    printf("Anda akan melakukan pemuatan dari %s.\n", folder);
    printf("Mohon tunggu...\n");
    PrintWithDots("1", 300);
    PrintWithDots("2", 300);

    LoadSecurityConfig(folder);
    printf("Security config berhasil dimuat.\n");
    LoadUser(L, folder);
    printf("User berhasil dimuat.\n");
    LoadSubgroddit(LSG, folder);
    printf("subgro berhasil\n");
    LoadPost(LSG, folder);
    printf("post berhasil\n");
    LoadComment(LSG, folder);
    printf("com berhasil\n");
    LoadSocial(folder);
    printf("soc berhasil\n");
    LoadVoting(folder);
    printf("vote berhasil\n");
    
    PrintWithDots("3", 300);
    printf("Pemuatan selesai!\n");
}


void LoadUser(UserList *L, char *folder) {
    char path[256];
    path[0] = '\0';
    StrConcat(path, folder);
    StrConcat(path, "/user.csv");
    
    FILE *file = fopen(path, "r");
    if (file == NULL) {
        printf("[LoadUser] File %s tidak dapat dibuka\n", path);
        CreateEmptyUserList(L);
        return;
    }
    
    CreateEmptyUserList(L);
    
    // Skip header line
    STARWORD_FILE(file, ',');
    while (!EndWord && currentChar != '\n') {
        ADVWORD_FILE(',');
    }
    if (currentChar == '\n') ADV();
    
    int userCnt = 0;
    while (!EOP) {
        User u;
        
        // user_id - GUNAKAN ADVWORD_FILE, BUKAN STARWORD_FILE
        ADVWORD_FILE(',');
        if (EndWord || currentWord.Length == 0) break;
        WordToCString(currentWord, u.id, 64);
        
        // username
        ADVWORD_FILE(',');
        if (EndWord) break;
        WordToCString(currentWord, u.username, MAX_USERNAME_LEN);
        
        // password
        ADVWORD_FILE(',');
        if (EndWord) break;
        WordToCString(currentWord, u.password, MAX_PASSWORD_STORED_LEN);
        
        // karma
        ADVWORD_FILE(',');
        if (EndWord) break;
        u.karma = WordToInt(currentWord);
        
        // created_at
        ADVWORD_FILE(',');
        WordToCString(currentWord, u.created_at, 256);
        
        // Skip to next line
        while (currentChar != '\n' && !EOP) {
            ADV();
        }
        if (currentChar == '\n') ADV();
        
        InsertUserLast(L, u);
        userCnt++;
    }
    
    fclose(file);
    printf("[LoadUser] Berhasil memuat %d user\n", userCnt);
}

void LoadSubgroddit(ListSubGroddit *LSG, char *folder) {
    char path[256];
    path[0] = '\0';
    StrConcat(path, folder);
    StrConcat(path, "/subgroddit.csv");
    
    FILE *file = fopen(path, "r");
    if (file == NULL) {
        printf("[LoadSubGroddit] File %s tidak dapat dibuka\n", path);
        return;
    }
    
    // Skip header
    STARWORD_FILE(file, ',');
    while (!EndWord && currentChar != '\n') {
        ADVWORD_FILE(',');
    }
    if (currentChar == '\n') ADV();
    
    int subCnt = 0;
    while (!EOP) {
        char subgroddit_id[5] = {0};
        char name[MAX_SUB_NAME] = {0};
        
        // subgroddit_id - GUNAKAN ADVWORD_FILE
        ADVWORD_FILE(',');
        if (EndWord || currentWord.Length == 0) break;
        WordToCString(currentWord, subgroddit_id, 5);
        
        // name
        ADVWORD_FILE(',');
        WordToCString(currentWord, name, MAX_SUB_NAME);
        
        int len = str_len(name);
        while (len > 0 && (name[len-1] == '\r' || name[len-1] == '\n' || name[len-1] == ' ')) {
            name[len-1] = '\0';
            len--;
        }
        
        // Skip to next line
        while (currentChar != '\n' && !EOP) {
            ADV();
        }
        if (currentChar == '\n') ADV();
        
        SubGroddit *sg = createSubGroddit(subgroddit_id, name);
        if (sg != NULL) {
            insertSubGroddit(LSG, sg);
            subCnt++;
            
            int subNum = str_atoi(subgroddit_id + 1);
            if (subNum >= SubGrodditBiggestID) {
                SubGrodditBiggestID = subNum + 1;
            }
        }
    }
    
    fclose(file);
    printf("[LoadSubGroddit] Berhasil memuat %d subgroddit\n", subCnt);
}

void LoadPost(ListSubGroddit *LSG, char *folder) {
    char path[256];
    path[0] = '\0';
    StrConcat(path, folder);
    StrConcat(path, "/post.csv");
    
    FILE *file = fopen(path, "r");
    if (file == NULL) {
        printf("[LoadPost] File %s tidak dapat dibuka\n", path);
        return;
    }
    
    // Skip header
    STARWORD_FILE(file, ',');
    while (!EndWord && currentChar != '\n') {
        ADVWORD_FILE(',');
    }
    if (currentChar == '\n') ADV();
    
    int postCnt = 0;
    while (!EOP) {
        char post_id[5];
        char subgroddit_id[5];
        char author_id[64];
        char title[256];
        char content[2048];
        char created_at[256];
        int upvotes, downvotes;
        
        // post_id - GUNAKAN ADVWORD_FILE
        ADVWORD_FILE(',');
        if (EndWord || currentWord.Length == 0) break;
        WordToCString(currentWord, post_id, 5);
        
        // subgroddit_id
        ADVWORD_FILE(',');
        if (EndWord) break;
        WordToCString(currentWord, subgroddit_id, 5);
        
        // author_id
        ADVWORD_FILE(',');
        if (EndWord) break;
        WordToCString(currentWord, author_id, 64);
        
        // title
        ADVWORD_FILE(',');
        if (EndWord) break;
        WordToCString(currentWord, title, 256);
        
        // content
        ADVWORD_FILE(',');
        if (EndWord) break;
        WordToCString(currentWord, content, 2048);
        
        // created_at
        ADVWORD_FILE(',');
        if (EndWord) break;
        WordToCString(currentWord, created_at, 256);
        
        // upvotes
        ADVWORD_FILE(',');
        if (EndWord) break;
        upvotes = WordToInt(currentWord);
        
        // downvotes
        ADVWORD_FILE(',');
        downvotes = WordToInt(currentWord);
        
        // Skip to next line
        while (currentChar != '\n' && !EOP) {
            ADV();
        }
        if (currentChar == '\n') ADV();
        
        SubGroddit *sub = findSubGrodditByID(LSG, subgroddit_id);
        if (sub != NULL) {
            Post *p = createPost(content, post_id, title, author_id);
            if (p != NULL) {
                str_copy(p->created_at, created_at, sizeof(p->created_at));
                p->upVote = upvotes;
                p->downVote = downvotes;
                
                addPostToSubGroddit(sub, p);
                postCnt++;
                
                int postNum = str_atoi(post_id + 1);
                if (postNum >= PostBiggestID) {
                    PostBiggestID = postNum + 1;
                }
            }
        } else {
            printf("[LoadPost] Warning: Subgroddit %s tidak ditemukan untuk post %s\n", 
                   subgroddit_id, post_id);
        }
    }
    
    fclose(file);
    printf("[LoadPost] Berhasil memuat %d post\n", postCnt);
}

void LoadComment(ListSubGroddit *LSG, char *folder) {
    char path[256];
    path[0] = '\0';
    StrConcat(path, folder);
    StrConcat(path, "/comment.csv");
    
    FILE *file = fopen(path, "r");
    if (file == NULL) {
        printf("[LoadComment] File %s tidak dapat dibuka\n", path);
        return;
    }
    
    // Skip header
    STARWORD_FILE(file, ',');
    while (!EndWord && currentChar != '\n') {
        ADVWORD_FILE(',');
    }
    if (currentChar == '\n') ADV();
    
    int commentCnt = 0;
    while (!EOP) {
        int comment_id;
        char post_id[5];
        char author_id[64];
        int parent_comment_id;
        char content[2048];
        int upvotes, downvotes;
        
        // comment_id - GUNAKAN ADVWORD_FILE
        ADVWORD_FILE(',');
        if (EndWord || currentWord.Length == 0) break;
        comment_id = WordToInt(currentWord);
        
        // post_id
        ADVWORD_FILE(',');
        if (EndWord) break;
        WordToCString(currentWord, post_id, 5);
        
        // author_id
        ADVWORD_FILE(',');
        if (EndWord) break;
        WordToCString(currentWord, author_id, 64);
        
        // parent_comment_id
        ADVWORD_FILE(',');
        if (EndWord) break;
        parent_comment_id = WordToInt(currentWord);
        
        // content
        ADVWORD_FILE(',');
        if (EndWord) break;
        WordToCString(currentWord, content, 2048);
        
        // upvotes
        ADVWORD_FILE(',');
        if (EndWord) break;
        upvotes = WordToInt(currentWord);
        
        // downvotes
        ADVWORD_FILE(',');
        downvotes = WordToInt(currentWord);
        
        // Skip to next line
        while (currentChar != '\n' && !EOP) {
            ADV();
        }
        if (currentChar == '\n') ADV();
        
        Post *targetPost = NULL;
        SubGrodditNode *currSub = LSG->head;
        
        while (currSub != NULL && targetPost == NULL) {
            targetPost = findPostInSubGroddit(currSub->sub, post_id);
            currSub = currSub->next;
        }
        
        if (targetPost != NULL) {
            CommentTree newComment = createTreeNode(comment_id, content, author_id);
            if (newComment != NULL) {
                newComment->upVote = upvotes;
                newComment->downVote = downvotes;
                
                if (parent_comment_id == -1) {
                    insertNode(targetPost->root, newComment);
                } else {
                    CommentTree parentComment = searchbyid(targetPost->root, parent_comment_id);
                    if (parentComment != NULL) {
                        insertNode(parentComment, newComment);
                    } else {
                        printf("[LoadComment] Warning: Parent comment %d tidak ditemukan, insert ke root\n", 
                               parent_comment_id);
                        insertNode(targetPost->root, newComment);
                    }
                }
                commentCnt++;
                
                if (comment_id >= globalCommentIdCounter) {
                    globalCommentIdCounter = comment_id + 1;
                }
            }
        } else {
            printf("[LoadComment] Warning: Post %s tidak ditemukan untuk comment %d\n", 
                   post_id, comment_id);
        }
    }
    
    fclose(file);
    printf("[LoadComment] Berhasil memuat %d comment\n", commentCnt);
}

void LoadSocial(char *folder) {
    char path[256];
    snprintf(path, sizeof(path), "%s/social.csv", folder);
    
    FILE *file = fopen(path, "r");
    if (file == NULL) {
        printf("[LoadSocial] File %s tidak dapat dibuka\n", path);
        return;
    }
    
    // Skip header
    STARWORD_FILE(file, ',');
    while (!EndWord && currentChar != '\n') {
        ADVWORD_FILE(',');
    }
    if (currentChar == '\n') ADV();
    
    int relCnt = 0;
    while (!EOP) {
        char userId[64];
        char followingId[64];
        
        // user_id - GUNAKAN ADVWORD_FILE
        ADVWORD_FILE(',');
        if (EndWord || currentWord.Length == 0) break;
        WordToCString(currentWord, userId, 64);

        int len = str_len(userId);
        while (len > 0 && (userId[len-1] == '\r' || userId[len-1] == '\n')) {
            userId[len-1] = '\0';
            len--;
        }
        
        // following_id
        ADVWORD_FILE(',');
        WordToCString(currentWord, followingId, 64);

        len = str_len(followingId);
        while (len > 0 && (followingId[len-1] == '\r' || followingId[len-1] == '\n')) {
            followingId[len-1] = '\0';
            len--;
        }

        // Skip to next line
        while (currentChar != '\n' && !EOP) {
            ADV();
        }
        if (currentChar == '\n') ADV();
        
        int userIdx = getUserIndexById(userId);
        int followingIdx = getUserIndexById(followingId);
        
        if (userIdx != -1 && followingIdx != -1) {
            if (!isFollowing(socialGraph, userIdx, followingIdx)) {
                addFollow(&socialGraph, userIdx, followingIdx);
                relCnt++;
            }
        } else {
            printf("[LoadSocial] Warning: User tidak ditemukan - userId:%s (idx:%d), followingId:%s (idx:%d)\n",
                   userId, userIdx, followingId, followingIdx);
        }
    }
    
    fclose(file);
    printf("[LoadSocial] Berhasil memuat %d relasi follow\n", relCnt);
}

void LoadVoting(char *folder) {
    char path[256];
    snprintf(path, sizeof(path), "%s/voting.csv", folder);
    
    FILE *file = fopen(path, "r");
    if (file == NULL) {
        printf("[LoadVoting] File %s tidak dapat dibuka\n", path);
        return;
    }
    
    // Skip header
    STARWORD_FILE(file, ',');
    while (!EndWord && currentChar != '\n') {
        ADVWORD_FILE(',');
    }
    if (currentChar == '\n') ADV();
    
    int voteCnt = 0;
    while (!EOP) {
        char userId[64];
        char targetTypeStr[16];
        int targetId;
        char voteTypeStr[16];
        
        // user_id - GUNAKAN ADVWORD_FILE
        ADVWORD_FILE(',');
        if (EndWord || currentWord.Length == 0) break;
        WordToCString(currentWord, userId, 64);
        
        // target_type
        ADVWORD_FILE(',');
        if (EndWord) break;
        WordToCString(currentWord, targetTypeStr, 16);
        
        // target_id
        ADVWORD_FILE(',');
        if (EndWord) break;
        char targetIdStr[16];
        WordToCString(currentWord, targetIdStr, 16);
        if (targetIdStr[0] == 'P') {
            targetId = atoi(targetIdStr + 1);
        } else {
            targetId = atoi(targetIdStr);
        }
        
        // vote_type
        ADVWORD_FILE(',');
        WordToCString(currentWord, voteTypeStr, 16);
        
        // Skip to next line
        while (currentChar != '\n' && !EOP) {
            ADV();
        }
        if (currentChar == '\n') ADV();
        
        int targetType = (str_cmp(targetTypeStr, "POST") == 0) ? 0 : 1;
        int voteType = (str_cmp(voteTypeStr, "UPVOTE") == 0) ? 1 : -1;
        
        addVote(userId, targetId, targetType, voteType);
        voteCnt++;
    }
    
    fclose(file);
    printf("[LoadVoting] Berhasil memuat %d vote\n", voteCnt);
}


void SaveUser (UserList L, char *folder) {
    char path[256];
    snprintf(path, sizeof(path), "%s/user.csv", folder);

    FILE *f = fopen(path, "w");

    if (f == NULL) {
        perror("[SaveUser] fopen failed\n");
        printf("[SaveUser] Error: Tidak dapat membuka file %s\n", path);
        return;
    }

    fprintf(f, "user_id,username,password,karma,created_at\n");
    
    UserAddress p = L.first;
    int userCnt = 0;
    while (p != NULL) {
        fprintf(f, 
                "%s,%s,%s,%d,%s\n",
                p->info.id,
                p->info.username,
                p->info.password,
                p->info.karma,
                p->info.created_at);
        userCnt++;
        p = p->next;
    }
    fclose(f);
    printf("[SaveUser] Berhasil menyimpan %d user ke %s\n", userCnt, path);
}

void SaveSubgroddit(ListSubGroddit *LSG, char *folder) {
    char path[256];
    snprintf(path, sizeof(path), "%s/subgroddit.csv", folder);

    FILE *f = fopen(path, "w");
    if (f == NULL) {
        printf("[SaveSubgroddit] Error: Tidak dapat membuka file %s\n", path);
        return;
    }

    fprintf(f, "subgroddit_id,name\n");

    SubGrodditNode *curr = LSG->head;
    int subCnt = 0;
    while (curr != NULL) {
        fprintf(f, "%s,%s\n",
                curr->sub->id,
                curr->sub->name);
        subCnt++;
        curr = curr->next;
    }
    fclose(f);
    printf("[SaveSubgroddit] Berhasil menyimpan %d subgroddit\n", subCnt);
}

void SavePost(ListSubGroddit *LSG, char *folder) {
    char path[256];
    snprintf(path, sizeof(path), "%s/post.csv", folder);

    FILE *f = fopen(path, "w");
    if (f == NULL) {
        printf("[SavePost] Error: Tidak dapat membuka file %s\n", path);
        return;
    }

    fprintf(f, "post_id,subgroddit_id,author_id,title,content,created_at,upvotes,downvotes\n");

    SubGrodditNode *currSub = LSG->head;
    int postCnt = 0;
    
    while (currSub != NULL) {
        PostNode *currPost = currSub->sub->posts.head;
        
        while (currPost != NULL) {
            Post *p = currPost->post;
            
            boolean needQuotes = false;
            for (int i = 0; p->content[i] != '\0'; i++) {
                if (p->content[i] == ',' || p->content[i] == '\n' || p->content[i] == '"') {
                    needQuotes = true;
                    break;
                }
            }

            boolean titleNeedQuotes = false;
            for (int i = 0; p->title[i] != '\0'; i++) {
                if (p->title[i] == ',' || p->title[i] == '\n' || p->title[i] == '"') {
                    titleNeedQuotes = true;
                    break;
                }
            }
            
            fprintf(f, "%s,%s,%s,",
                    p->id,
                    currSub->sub->id,
                    p->author_id);
            
            if (titleNeedQuotes) {
                fprintf(f, "\"");
                for (int i = 0; p->title[i] != '\0'; i++) {
                    if (p->title[i] == '"') fprintf(f, "\"\""); // Escape quotes
                    else fprintf(f, "%c", p->title[i]);
                }
                fprintf(f, "\",");
            } else {
                fprintf(f, "%s,", p->title);
            }
            if (needQuotes) {
                fprintf(f, "\"");
                for (int i = 0; p->content[i] != '\0'; i++) {
                    if (p->content[i] == '"') fprintf(f, "\"\""); // Escape quotes
                    else fprintf(f, "%c", p->content[i]);
                }
                fprintf(f, "\"");
            } else {
                fprintf(f, "%s", p->content);
            }

            fprintf(f, ",%s", p->created_at);
            
            fprintf(f, ",%d,%d\n",
                    p->upVote,
                    p->downVote);
            
            postCnt++;
            currPost = currPost->next;
        }
        currSub = currSub->next;
    }
    fclose(f);
    printf("[SavePost] Berhasil menyimpan %d post\n", postCnt);
}

void SaveComment(ListSubGroddit *LSG, char *folder) {
    char path[256];
    snprintf(path, sizeof(path), "%s/comment.csv", folder);

    FILE *f = fopen(path, "w");
    if (f == NULL) {
        printf("[SaveComment] Error: Tidak dapat membuka file %s\n", path);
        return;
    }

    fprintf(f, "comment_id,post_id,author_id,parent_comment_id,content,upvotes,downvotes\n");

    SubGrodditNode *currSub = LSG->head;
    int commentCnt = 0;
    
    while (currSub != NULL) {
        PostNode *currPost = currSub->sub->posts.head;
        
        while (currPost != NULL) {
            Post *p = currPost->post;
            if (p->root != NULL) {
                for (int i = 0; i < p->root->numChildren; i++) {
                    SaveCommentRecursive(f, p->root->children[i], p->id, -1, &commentCnt);
                }
            }
            
            currPost = currPost->next;
        }
        currSub = currSub->next;
    }
    fclose(f);
    printf("[SaveComment] Berhasil menyimpan %d comment\n", commentCnt);
}

void SaveSocial(char *folder) {
    char path[256];
    snprintf(path, sizeof(path), "%s/social.csv", folder);
    
    FILE *f = fopen(path, "w");
    if (f == NULL) {
        printf("[SaveSocial] Gagal membuka file %s\n", path);
        return;
    }

    fprintf(f, "user_id,following_id\n");

    UserAddress p = userList.first;
    int userIdx = 0;
    int relCnt = 0;

    while (p != NULL) {
        int count = 0;
        int *following = getFollowing(socialGraph, userIdx, &count);

        for (int i = 0; i < count; i++) {
            const char *followingName = getUsernameByIndex(following[i]);
            if (followingName != NULL) {
                User *followingUser = FindUserByUsername(&userList, followingName);
                if (followingUser != NULL) {
                    fprintf(f, "%s,%s\n", p->info.id, followingUser->id);
                    relCnt++;
                }
            }
        }

        if (following != NULL) {
            free(following);
        }

        p = p->next;
        userIdx++;
    }

    fclose(f);
    printf("[SaveSocial] Berhasil menyimpan %d relasi follow ke %s\n", relCnt, path);
}


void SaveVoting(char *folder) {
    char path[256];
    snprintf(path, sizeof(path), "%s/voting.csv", folder);
    
    FILE *f = fopen(path, "w");
    if (f == NULL) {
        printf("[SaveVoting] Error: Tidak dapat membuka file %s\n", path);
        return;
    }
    
    fprintf(f, "user_id,target_type,target_id,vote_type\n");
    
    int voteCnt = 0;
    for (int i = 0; i < votelist.count; i++) {
        char *targetTypeStr = (votelist.votes[i].targetType == 0) ? "POST" : "COMMENT";
        char *voteTypeStr = (votelist.votes[i].voteType == 1) ? "UPVOTE" : "DOWNVOTE";
        
        fprintf(f, "%s,%s,%d,%s\n", 
                votelist.votes[i].userId,
                targetTypeStr,
                votelist.votes[i].targetId,
                voteTypeStr);
        voteCnt++;
    }
    
    fclose(f);
    printf("[SaveVoting] Berhasil menyimpan %d vote ke %s\n", voteCnt, path);
}

// Helper

int FolderExists(const char *folder) {
    struct stat st = {0};
    return stat(folder, &st) == 0;
}

int CreateFolder(char *folder) {
    struct stat st = {0};

    if (stat(folder, &st) == 0) {
        return 0;
    }
    
    #ifdef _WIN32
        int result = mkdir(folder);
    #else
        int result = mkdir(folder, 0755);
    #endif
    
    if (result != 0) {
        perror("[CreateFolder] mkdir failed");
        return -1;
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

void SaveCommentRecursive(FILE *f, CommentTree node, char *post_id, int parent_id, int *count) {
    if (node == NULL || node->id == -1) return;
    
    if (node->content == NULL) {
        fprintf(stderr, "[Warning] Comment %d has NULL content, skipping\n", node->id);
        return;
    }

    boolean needQuotes = false;
    for (int i = 0; node->content[i] != '\0'; i++) {
        if (node->content[i] == ',' || node->content[i] == '\n' || node->content[i] == '"') {
            needQuotes = true;
            break;
        }
    }

    fprintf(f, "%d,%s,%s,%d,",
            node->id,
            post_id,
            node->author_id,
            parent_id);
    
    if (needQuotes) {
        fprintf(f, "\"");
        for (int i = 0; node->content[i] != '\0'; i++) {
            if (node->content[i] == '"') {
                fprintf(f, "\"\"");
            } else {
                fprintf(f, "%c", node->content[i]);
            }
        }
        fprintf(f, "\"");
    } else {
        fprintf(f, "%s", node->content);
    }

    fprintf(f, ",%d,%d\n", node->upVote, node->downVote);
    (*count)++;

    for (int i = 0; i < node->numChildren; i++) {
        SaveCommentRecursive(f, node->children[i], post_id, node->id, count);
    }
}

void SaveSecurityConfig(char *folder) {
    char path[256];
    snprintf(path, sizeof(path), "%s/config.csv", folder);
    
    FILE *f = fopen(path, "w");
    if (f == NULL) {
        printf("[SaveSecurityConfig] Error: Tidak dapat membuka file %s\n", path);
        return;
    }
    
    fprintf(f, "setting,value\n");
    fprintf(f, "password_hashing,%s\n", IsPasswordHashingEnabled() ? "enabled" : "disabled");
    fprintf(f, "file_encryption,%s\n", IsFileEncryptionEnabled() ? "enabled" : "disabled");
    
    fclose(f);
    printf("[SaveSecurityConfig] Berhasil menyimpan konfigurasi keamanan ke %s\n", path);
}

void LoadSecurityConfig(char *folder) {
    char path[256];
    snprintf(path, sizeof(path), "%s/config.csv", folder);
    
    FILE *file = fopen(path, "r");
    if (file == NULL) {
        /* File konfigurasi tidak ada, gunakan default */
        printf("[LoadSecurityConfig] File config.csv tidak ditemukan, menggunakan default\n");
        return;
    }
    
    /* Skip header */
    STARWORD_FILE(file, ',');
    while (!EndWord && currentChar != '\n') {
        ADVWORD_FILE(',');
    }
    if (currentChar == '\n') ADV();
    
    while (!EOP) {
        char setting[64];
        char value[64];
        
        /* setting name */
        ADVWORD_FILE(',');
        if (EndWord || currentWord.Length == 0) break;
        WordToCString(currentWord, setting, 64);
        
        /* value */
        ADVWORD_FILE(',');
        WordToCString(currentWord, value, 64);
        
        /* Strip newline/carriage return */
        int len = str_len(value);
        while (len > 0 && (value[len-1] == '\r' || value[len-1] == '\n')) {
            value[len-1] = '\0';
            len--;
        }
        
        /* Skip to next line */
        while (currentChar != '\n' && !EOP) {
            ADV();
        }
        if (currentChar == '\n') ADV();
        
        /* Process settings */
        if (str_cmp(setting, "password_hashing") == 0) {
            if (str_cmp(value, "enabled") == 0) {
                EnablePasswordHashing();
                printf("[LoadSecurityConfig] Password hashing: ENABLED (locked)\n");
            } else {
                printf("[LoadSecurityConfig] Password hashing: disabled\n");
            }
        } else if (str_cmp(setting, "file_encryption") == 0) {
            if (str_cmp(value, "enabled") == 0) {
                EnableFileEncryption();
                printf("[LoadSecurityConfig] File encryption: enabled\n");
            } else {
                DisableFileEncryption();
                printf("[LoadSecurityConfig] File encryption: disabled\n");
            }
        }
    }
    
    fclose(file);
}