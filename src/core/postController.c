#include "postController.h"
#include "user.h"

int PostBiggestID=0;

void POST(){
    printf("Masukkan nama Subgroddit: ");
    char namasubgroddit[1000];
    char judul[1000];
    char konten[1000];
    
    ReadStringUntil(';');
    str_copy(namasubgroddit, currentWord.TabWord, sizeof(namasubgroddit));
    
    SubGroddit *subgroddit=findSubGrodditByName(subgroddits,namasubgroddit);
    if(subgroddit==NULL){
        printf("Subgroddit %s tidak ditemukan!\n", namasubgroddit);
        printf("Gunakan perintah CREATE_SUBGRODDIT terlebih dahulu untuk membuatnya.\n");
        return;
    }
    
    printf("Masukkan judul post: ");
    ReadStringUntil(';');
    str_copy(judul, currentWord.TabWord, sizeof(judul));
    
    printf("Masukkan konten post: ");
    ReadStringUntil(';');
    str_copy(konten, currentWord.TabWord, sizeof(konten));
    
    char ini[100];
    sprintf(ini,"P%03d",PostBiggestID);
    Post *post=createPost(konten,ini,judul,currentUser->id);
    insertPost(&subgroddit->posts,post);
    PostBiggestID++;
    post->subgroddit=subgroddit;
    printf("Post berhasil dibuat dengan ID: %s di Subgroddit %s\n",ini,namasubgroddit);
}

void VIEW_POST(char postID[]){
    Post *post=findPostByIdGlobal(postID);
    if(post==NULL){
        printf("Post dengan ID %s tidak ditemukan.\n", postID);
    } else{
        displayPost(*post);
    }
}

void DELETE_POST(char postID[]){
    SubGrodditNode *currentNode = subgroddits->head;    
    while (currentNode != NULL) {
        if (currentNode->sub != NULL) {
            Post *foundPost = findPostByID(&(currentNode->sub->posts), postID);
            if (foundPost != NULL) {
                // Cek apakah user adalah pembuat post
                if(strcmp(foundPost->author_id,currentUser->id) != 0) { 
                    printf("Anda bukan pembuat post %s! Hanya pembuat post yang dapat menghapus postingan ini.\n",postID);
                    return;
                }
                
                // Konfirmasi penghapusan
                printf("Apakah Anda yakin ingin menghapus post [%s] \"%s\"? (Y/N) ", postID, foundPost->title);
                char confirm[10];
                ReadStringUntil(';');
                str_copy(confirm, currentWord.TabWord, sizeof(confirm));
                
                if(strcmp(confirm,"Y") == 0 || strcmp(confirm,"y") == 0){
                    // Simpan info post sebelum dihapus untuk pesan konfirmasi
                    char postTitle[256];
                    str_copy(postTitle, foundPost->title, sizeof(postTitle));
                    
                    // Hapus post
                    if(deletePostByID(&currentNode->sub->posts,postID)) {
                        printf("\nPost [%s] \"%s\" berhasil dihapus.\n", postID, postTitle);
                    } else {
                        printf("\nGagal menghapus post. Terjadi kesalahan sistem.\n");
                    }
                } else {
                    printf("\nPenghapusan post dibatalkan.\n");
                }
                
                return; 
            }
        }
        currentNode = currentNode->next; 
    }
    printf("Post dengan ID %s tidak ditemukan.\n", postID);
}

//helper
Post *findPostByIdGlobal(char postID[]){
    SubGrodditNode *currentNode = subgroddits->head;    
    while (currentNode != NULL) {
        if (currentNode->sub != NULL) {
            Post *foundPost = findPostByID(&(currentNode->sub->posts), postID);
            if (foundPost != NULL) {
                return foundPost; 
            }
        }
        currentNode = currentNode->next; 
    }
    return NULL;
}

ListPost findPostsByIdUserId(char UserID[]){
    ListPost lp;
    createListPost(&lp);
    SubGrodditNode *currentNode = subgroddits->head;    
    while (currentNode != NULL) {
        if (currentNode->sub != NULL) {
            PostNode *p=currentNode->sub->posts.head;
            while (p!=NULL)
            {
                if(str_equal(p->post->author_id,UserID)){
                    insertPost(&lp,p->post);
                }
                p=p->next;
            }
        }
        currentNode = currentNode->next; 
    }
    return lp;
}

int CountUserPost(char userId[]){
    SubGrodditNode *currentNode = subgroddits->head;  
    int x=0;  
    while (currentNode != NULL) {
        if (currentNode->sub != NULL) {
            PostNode *p=currentNode->sub->posts.head;
            while (p!=NULL)
            {
                if(str_equal(p->post->author_id,userId)){
                    x++;
                }
                p=p->next;
            }
        }
        currentNode = currentNode->next; 
    }
    return x;
}