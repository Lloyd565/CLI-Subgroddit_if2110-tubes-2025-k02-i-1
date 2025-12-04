#include <stdio.h>
#include "main.h"

void printWelcome()
{
    printf("═══════════════════════════════════════\n");
    printf("         Welcome to Groddit!\n");
    printf("═══════════════════════════════════════\n");
}

void printPrompt()
{
    if (isLoggedIn && currentUser != NULL)
    {
        printf("\n>> [%s] ", currentUser->username);
    }
    else
    {
        printf("\n>> ");
    }
}

void printHelp()
{
    printf("\n═══════════════════════════════════════\n");
    printf("Daftar Perintah:\n");
    printf("═══════════════════════════════════════\n");
    if (!isLoggedIn)
    {
        printf("REGISTER : Daftar akun baru\n");
        printf("LOGIN    : Masuk ke akun\n");
        printf("LOAD     : Muat konfigurasi\n");
    }
    else
    {
        printf("LOGOUT               : Keluar dari akun\n");
        printf("PROFILE [username]   : Lihat profil pengguna\n");

        printf("\nPost:\n");
        printf("POST                  : Buat post baru\n");
        printf("VIEW_POST [id]        : Lihat detail post\n");
        printf("DELETE_POST [id]      : Hapus post\n");

        printf("\nSubgroddit:\n");
        printf("CREATE_SUBGRODDIT [name] : Buat subgroddit baru\n");
        printf("VIEW_SUBGRODDIT [name] [mode] [order] : Lihat subgroddit\n");

        printf("\nComment:\n");
        printf("COMMENT [post_id] [comment_id] : Buat komentar\n");
        printf("DELETE_COMMENT [post_id] [comment_id] : Hapus komentar\n");

        printf("\nVoting:\n");
        printf("UPVOTE_POST [id]      : Upvote post\n");
        printf("DOWNVOTE_POST [id]    : Downvote post\n");
        printf("UNDO_VOTE_POST [id]   : Batalkan vote post\n");
        printf("UPVOTE_COMMENT [post_id] [comment_id] : Upvote komentar\n");
        printf("DOWNVOTE_COMMENT [post_id] [comment_id] : Downvote komentar\n");
        printf("UNDO_VOTE_COMMENT [post_id] [comment_id] : Batalkan vote komentar\n");

        printf("\nSocial:\n");
        printf("FOLLOW [username]     : Ikuti pengguna\n");
        printf("UNFOLLOW [username]   : Berhenti mengikuti\n");
        printf("FOLLOWERS [username]  : Lihat pengikut\n");
        printf("FOLLOWING [username]  : Lihat yang diikuti\n");

        printf("\nSave:\n");
        printf("SAVE                  : Simpan data\n");
    }
    printf("\nQUIT : Keluar dari program\n");
    printf("HELP : Tampilkan bantuan\n");
    printf("═══════════════════════════════════════\n");
}

void wordToCString(Word w, char *str, int maxLen) {
    int len = (w.Length < maxLen - 1) ? w.Length : maxLen - 1;
    int i;
    for (i = 0; i < len; i++) {
        str[i] = w.TabWord[i];
    }
    str[len] = '\0';
}
void updateCounters(ListSubGroddit *l){
    SubGrodditNode *currSub = l->head;
    int maxPostNum = 0;
    int maxSubNum = 0;

    while (currSub != NULL){
        if (currSub->sub->id[0] == 'S'){
            int subNum = atoi(currSub->sub->id + 1);
            if (subNum > maxSubNum){
                maxSubNum = subNum;
            }
        }

        PostNode *currPost = currSub->sub->posts.head;
        while (currPost != NULL){
            if (currPost->post->id[0] == 'P'){
                int postNum = atoi(currPost->post->id + 1);
                if (postNum > maxPostNum){
                    maxPostNum = postNum;
                }
                currPost = currPost->next;
            }

            currSub = currSub->next;
        }

        globalPostCounter = maxPostNum + 1;
        globalSubCounter = maxSubNum + 1;
    }
}

void handleRegister(){
    char username[MAX_USERNAME_LEN + 1];
    char password[MAX_PASSWORD_INPUT_LEN + 1];
    char errorMsg[512];

    printf("Masukkan username: ");
    STARTWORD();
    WordToString(currentWord, username);

    printf("Masukkan kata sandi: ");
    STARTWORD();
    WordToString(currentWord, password);

    if (RegisterUser(&userList, username, password, errorMsg, sizeof(errorMsg))){
        printf("Akun dengan username %s berhasil didaftarkan!\n", username, "Silahkan gunakan perintah LOGIN untuk mengakses fitur-fitur Groddit\n");
    } else{
        printf("%s\n", errorMsg);
    }
}

void handleLogin(){
    if (isLoggedIn){
        printf("Anda sudah login sebagai %s\n", currentUser->username);
        return;
    }

    char username[MAX_USERNAME_LEN + 1];
    char password[MAX_PASSWORD_INPUT_LEN + 1];
    char errorMsg[512];

    printf("Masukkan username: ");
    STARTWORD();
    WordToString(currentWord, username);
    printf("Masukkan kata sandi: ");
    STARTWORD();
    WordToString(currentWord, password);

    if (LoginUser(&userList, username, password, errorMsg, sizeof(errorMsg))){
        printf("Login berhasil, selamat datang di Groddit!\n");
        printf("Ketik HELP untuk melihat daftar perintah.\n");
    } else{
        printf("%s\n", errorMsg);
    }
}

void handleLogout(){
    if (!isLoggedIn){
        printf("Anda belum login! Masuk terlebih dahulu untuk dapat mengakses Groddit.\n");
        return;
    }

    LogoutUser();
    printf("Anda berhasil lgoout. Sampai jumpa di pertemuan berikutnya!\n");
}

void handlePost(){
    if(!isLoggedIn){
        printf("Anda harus login terlebih dahulu!\n");
        return;
    }

    char subName[256];
    char title[256];
    char content[2048];

    printf("Masukkan nama Subgroddit: ");
    STARTWORD();
    WordToString(currentWord, subName);

    SubGroddit *sub = findSubGrodditByName(listSubGroddit, subName);
    if(sub == NULL){
        printf("Subgroddit %s belum ditemukan!\n", subName);
        printf("Gunakan perintah CREATE_SUBGRODDIT terlebih dahulu untuk membuat subgroddit baru.\n");
        return;
    }

    printf("Masukkan judul post: ");
    STARTWORD();
    WordToString(currentWord, content);

    char postId[5];
    sprintf(postId, "P%03d", globalPostCounter++);

    Post *newPost = createPost(content, postId, title, currentUser->id);
    if(newPost != NULL){
        addPostToSubGroddit(sub, newPost);
        printf("Post berhasil dibuat dengan ID: %s di Subgroddit %s!\n", postId, subName);
    } else{
        printf("Gagal membuat post!\n");
    }
}

void handleViewPost(char *postId){
    if(!isLoggedIn){
        printf("Anda harus login terlebih dahulu untuk melihat post!\n");
        return;
    }

    Post *post = NULL;
    SubGrodditNode *curr = listSubGroddit->head;

    while(curr != NULL && post == NULL){
        post = findPostInSubGroddit(curr->sub, postId);
        curr = curr->next;
    }

    if(post == NULL){
        printf("Post dengan ID %s tidak ditemukan!\n", postId);
        return;
    }
    displayPost(*post);
}

void handleDeletePost(char *postId){
    if (!isLoggedIn){
        printf("Anda harus login terlebh dahulu untuk menghapus post!\n");
        return;
    }
    Post *post = NULL;
    SubGroddit *parentSub = NULL;
    SubGrodditNode *curr = listSubGroddit->head;

    while(curr != NULL && post == NULL){
        post = findPostInSubGroddit(curr->sub, postId);
        if(post != NULL){
            parentSub = curr->sub;
        }
        curr = curr->next;
    }
    if(post == NULL){
        printf("Post [%s] tidak ditemukan!\n", postId);
        return;
    }
    if(!str_equal(post->author, currentUser->id)){
        printf("Anda bukan pembuat post [%s]!\n", postId);
        printf("Hanya pembuat post yang dapat menghapus postingan ini.\n");
        return;
    }

    printf("Apakah Anda yakin ingin menghapus post [%s] \"%s\"? (Y/N)", postId, post->title);
    STARTWORD();
    char confirm[10];
    WordToString(currentWord, confirm);

    if(str_equal(confirm, "Y") || str_equal(confirm, "N")){
        if(deletePostByID(&parentSub->posts, postId)){
            printf("Post [%s] dan seluruh komentar terkait berhasil dihapus.\n", postId);
        } else{
            printf("Gagal menghapus post!\n");
        }
    } else{
        printf("Penghapusan dibatalkan.\n");
    }
}

void handleCreateSubgroddit(char *name){
    if(!isLoggedIn){
        printf("Anda harus login terlebih dahulu untuk membuat subgroddit baru!\n");
        return;
    }
    if(findSubGrodditByName(listSubGroddit, name) != NULL){
        printf("Subgroddit %s sudah ada!\n", name);
        printf("Gunakan nama lain untuk Subgroddit baru.\n");
        return;
    }

    char subId[5];
    sprintf(subId, "S%03d", globalSubCounter++);

    SubGroddit *newSub = createSubGroddit(subId, name);
    if(newSub != NULL){
        insertSubGroddit(listSubGroddit, newSub);
        printf("Subgroddit %s berhasil dibuat!\n", name);
        printf("Kamu dapat mulai membuat post di dalamnya dengan perintah POST.\n");
    } else{
        printf("Gagal membuat subgroddit!\n");
    }
}

void handleViewSubgroddit(char *name, char *mode, char *order){
    if(!isLoggedIn){
        printf("Anda harus login terlebih dahulu untuk melihat Subgroddit!\n");
        return;
    }

    SubGroddit *sub = findSubGrodditByName(listSubGroddit, name);
    if(sub == NULL){
        printf("Subgroddit %s belum ditemukan!\n", name);
        printf("Gunakan perintah CREATE_SUBGRODDIT untuk membuat Subgroddit terlebih dahulu.\n");
        return;
    }

    boolean incr = str_equal(order, "INCR");
    if(str_equal(mode, "HOT")){
        sortSubGrodditHot(sub, incr);
        printf("═════════════════════════════════════════\n");
        printf("🔥 Subgroddit: %s (sorted by HOT %s)\n", name, incr ? "↑" : "↓");
        printf("═════════════════════════════════════════\n");
    } else if(str_equal(mode, "NEW")){
        sortSubGrodditNew(sub, incr);
        printf("═════════════════════════════════════════\n");
        printf("🕓 Subgroddit: %s (sorted by NEW %s)\n", name, incr ? "↑" : "↓");
        printf("═════════════════════════════════════════\n");
    } else{
        printf("Mode %s tidak dikenali!\n", mode);
        printf("Gunakan HOT atau NEW sebagai mode yang valid.\n");
        return;
    }

    int count = 1;
    PostNode *curr = sub->posts.head;
    while(curr != NULL){
        Post *p = curr->post;
        if(str_equal(mode, "HOT")){
            printf("%d. [%s] %s (%d↑ / %d↓) - oleh %s\n", count++, p->id, p->title, p->upVote, p->downVote, p->author);
        } else{
            printf("%d. [%s] %s (%s) - oleh %s\n", count++, p->id, p->title, p->created_at, p->author);
        }
        curr = curr->next;
    }

    printf("═════════════════════════════════════════\n");
    printf("Gunakan VIEW_POST <ID> untuk melihat detail postingan.\n");
}

void handleComment(char *postId, int commentId){
    if (!isLoggedIn) {
        printf("Anda harus login terlebih dahulu untuk memberi komentar!\n");
        return;
    }
    
    Post *post = NULL;
    SubGrodditNode *curr = listSubGroddit->head;
    
    while (curr != NULL && post == NULL) {
        post = findPostInSubGroddit(curr->sub, postId);
        curr = curr->next;
    }
    
    if (post == NULL) {
        printf("Post dengan ID %s tidak ditemukan!\n", postId);
        return;
    }
    
    printf("Masukkan isi komentar: ");
    STARTWORD();
    char content[2048];
    WordToString(currentWord, content);
    
    postComment(post->root, commentId, content);
}

void handleDeleteComment(char *postId, int commentId){
    if (!isLoggedIn) {
        printf("Anda harus login terlebih dahulu untuk menghapus komentar!\n");
        return;
    }
    
    Post *post = NULL;
    SubGrodditNode *curr = listSubGroddit->head;
    
    while (curr != NULL && post == NULL) {
        post = findPostInSubGroddit(curr->sub, postId);
        curr = curr->next;
    }
    
    if (post == NULL) {
        printf("Post dengan ID %s tidak ditemukan!\n", postId);
        return;
    }
    
    deleteComment(post->root, commentId);
}

void handleUpvotePost(char *postId){
    if (!isLoggedIn) {
        printf("Anda harus login terlebih dahulu untuk membarikan upvote!\n");
        return;
    }
    
    Post *post = NULL;
    SubGrodditNode *curr = listSubGroddit->head;
    
    while (curr != NULL && post == NULL) {
        post = findPostInSubGroddit(curr->sub, postId);
        curr = curr->next;
    }
    
    if (post == NULL) {
        printf("Post dengan ID %s tidak ditemukan!\n", postId);
        return;
    }
    
    if (str_equal(post->author, currentUser->id)) {
        printf("Anda tidak dapat memberikan vote pada post Anda sendiri!\n");
        return;
    }
    
    upVotePost(post, currentUser->id);
    printf("Anda berhasil memberikan upvote pada post [%s].\n", postId);
}

void handleDownvotePost(char *postId) {
    if (!isLoggedIn) {
        printf("Anda harus login terlebih dahulu untuk memberikan downvote!\n");
        return;
    }
    
    Post *post = NULL;
    SubGrodditNode *curr = listSubGroddit->head;
    
    while (curr != NULL && post == NULL) {
        post = findPostInSubGroddit(curr->sub, postId);
        curr = curr->next;
    }
    
    if (post == NULL) {
        printf("Post dengan ID %s tidak ditemukan!\n", postId);
        return;
    }
    
    if (str_equal(post->author, currentUser->id)) {
        printf("Anda tidak dapat memberikan vote pada post Anda sendiri!\n");
        return;
    }
    
    downVotePost(post, currentUser->id);
    printf("Anda berhasil memberikan downvote pada post [%s].\n", postId);
}

void handleUndoVotePost(char *postId) {
    if (!isLoggedIn) {
        printf("Anda harus login terlebih dahulu untuk undo vote!\n");
        return;
    }
    
    Post *post = NULL;
    SubGrodditNode *curr = listSubGroddit->head;
    
    while (curr != NULL && post == NULL) {
        post = findPostInSubGroddit(curr->sub, postId);
        curr = curr->next;
    }
    
    if (post == NULL) {
        printf("Post dengan ID %s tidak ditemukan!\n", postId);
        return;
    }
    
    int voteType = getUserVote(currentUser->id, atoi(postId + 1), POST_TYPE);
    unvotePost(post, currentUser->id, voteType);
    printf("Vote Anda pada post [%s] berhasil dibatalkan.\n", postId);
}

int main()
{
    CreateEmptyUserList(&userList);
    listSubGroddit = createListSubGroddit();
    initVoteList();
    initGlobalCommentId();
    InitSocialGraph(100);

    printWelcome();
    printf("Masukkan folder konfigurasi untuk dimuat: ");
    STARTWORD();
    char configFolder[256];
    wordToCString(currentWord, configFolder, 256);

    LoadUser(&userList, configFolder);
    LoadSubgroddit(listSubGroddit, configFolder);
    LoadPost(listSubGroddit, configFolder);
    LoadComment(listSubGroddit, configFolder);

    char socialPath[512];
    sprintf(socialPath, "%s/social.csv", configFolder);
    LoadSocialData(socialPath);

    updateCounters(listSubGroddit);

    printf("File konfigurasi berhasil dimuat!\n");
    printf("Ketik HELP untuk melihat daftar perintah.\n");

    boolean running = true;
    while(running){
        printPrompt();
        STARTWORD();
        if(EndWord){
            continue;
        }
        char command[256];
        WordToString(currentWord, command);
        if(str_equal(command, "QUIT")){
            printf("Anda telah keluar dari program Groddit.\n");
            running = false;
        } else if(str_equal(command, "HELP")){
            printHelp();
        } else if(str_equal(command, "REGISTER")){
            if (isLoggedIn){
                printf("Anda tidak dapat melakukan registrasi akun karena telah login sebagai %s\n", currentUser->username);
            } else{
                handleRegister();
            }
        } else if(str_equal(command, "LOGIN")){
            handleLogin();
        } else if(str_equal(command, "LOGOUT")){
            handleLogout();
        } else if(str_equal(command, "PROFILE")){
            ADVWORD();
            char username[256];
            WordToString(currentWord, username);
            HandleProfileCommand(username);
        } else if(str_equal(command, "POST")){
            handlePost();
        } else if(str_equal(command, "VIEW_POST")){
            ADVWORD();
            char postId[10];
            WordToString(currentWord, postId);
            handleViewPost(postId);
        } else if(str_equal(command, "DELETE_POST")){
            ADVWORD();
            char postId[10];
            WordToString(currentWord, postId);
            handleDeletePost(postId);
        } else if(str_equal(command, "CREATE_SUBGRODDIT")){
            ADVWORD();
            char name[256];
            WordToString(currentWord, name);
            handleCreateSubgroddit(name);
        } else if(str_equal(command, "VIEW_SUBGRODDIT")){
            ADVWORD();
            char name[256], mode[10], order[10];
            WordToString(currentWord, name);
            ADVWORD();
            WordToString(currentWord, mode);
            ADVWORD();
            WordToString(currentWord, order);
            handleViewSubgroddit(name, mode, order);
        } else if(str_equal(command, "COMMENT")){
            ADVWORD();
            char postId[10];
            WordToString(currentWord, postId);
            ADVWORD();
            int commentId = WordToInt(currentWord);
            handleComment(postId, commentId);
        } else if(str_equal(command,"DELETE_COMMENT")){
            ADVWORD();
            char postId[10];
            WordToString(currentWord, postId);
            ADVWORD();
            int commentId = WordToInt(currentWord);
            handleDeleteComment(postId, commentId);
        } else if(str_equal(command, "UPVOTE_POST")){
            ADVWORD();
            char postId[10];
            WordToString(currentWord, postId);
            handleUpvotePost(postId);
        } else if(str_equal(command, "DOWNVOTE_POST")){
            ADVWORD();
            char postId[10];
            WordToString(currentWord, postId);
            handleDownvotePost(postId);
        } else if(str_equal(command, "UNDO_VOTE_POST")){
            ADVWORD();
            char postId[10];
            WordToString(currentWord, postId);
            handleUndoVotePost(postId);
        } else if(str_equal(command, "UPVOTE_COMMENT")){
            ADVWORD();
            char postId[10];
            WordToString(currentWord, postId);
            ADVWORD();
            int commentId = WordToInt(currentWord);
            
            Post *post = NULL;
            SubGrodditNode *curr = listSubGroddit->head;
            while (curr != NULL && post == NULL) {
                post = findPostInSubGroddit(curr->sub, postId);
                curr = curr->next;
            }
            
            if (post != NULL) {
                if (upvoteComment(post, commentId, currentUser->id)) {
                    printf("Anda berhasil memberikan upvote pada komentar #%d di post [%s].\n", 
                           commentId, postId);
                }
            } else {
                printf("Post dengan ID %s tidak ditemukan!\n", postId);
            }
        } else if(str_equal(command, "DOWNVOTE_COMMENT")){
            ADVWORD();
            char postId[10];
            WordToString(currentWord, postId);
            ADVWORD();
            int commentId = WordToInt(currentWord);
            
            Post *post = NULL;
            SubGrodditNode *curr = listSubGroddit->head;
            while (curr != NULL && post == NULL) {
                post = findPostInSubGroddit(curr->sub, postId);
                curr = curr->next;
            }
            
            if (post != NULL) {
                if (downvoteComment(post, commentId, currentUser->id)) {
                    printf("Anda berhasil memberikan downvote pada komentar #%d di post [%s].\n", 
                           commentId, postId);
                }
            } else {
                printf("Post dengan ID %s tidak ditemukan!\n", postId);
            }
        } else if(str_equal(command, "UNDO_VOTE_COMMENT")){
            ADVWORD();
            char postId[10];
            WordToString(currentWord, postId);
            ADVWORD();
            int commentId = WordToInt(currentWord);
            
            Post *post = NULL;
            SubGrodditNode *curr = listSubGroddit->head;
            while (curr != NULL && post == NULL) {
                post = findPostInSubGroddit(curr->sub, postId);
                curr = curr->next;
            }
            
            if (post != NULL) {
                if (unvoteComment(post, commentId, currentUser->id)) {
                    printf("Vote Anda pada komentar #%d di post [%s] berhasil dibatalkan.\n", 
                           commentId, postId);
                }
            } else {
                printf("Post dengan ID %s tidak ditemukan!\n", postId);
            }
        } else if(str_equal(command, "FOLLOW")){
            ADVWORD();
            char username[256];
            WordToString(currentWord, username);
            HandleFollowCommand(username);
        } else if(str_equal(command, "UNFOLLOW")){
            ADVWORD();
            char username[256];
            WordToString(currentWord, username);
            HandleUnfollowCommand(username);
        } else if(str_equal(command, "FOLLOWERS")){
            ADVWORD();
            char username[256];
            WordToString(currentWord, username);
            HandleFollowersCommand(username);
        } else if(str_equal(command, "FOLLOWING")){
            ADVWORD();
            char username[256];
            WordToString(currentWord, username);
            HandleFollowingCommand(username);
        }
    }
}