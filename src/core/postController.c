#include "postController.h"
#include "user.h"
int PostBiggestID=0;
void POST(){
    printf("Masukkan nama Subgroddit: ");
    char namasubgroddit[1000];
    char judul[1000];
    char konten[1000];
    scanf("%s",namasubgroddit); //nanti ganti pake mesin kata
    SubGroddit *subgroddit=findSubGrodditByName(subgroddits,namasubgroddit);
    if(subgroddit==NULL){
        printf("subgroddit ini tidak ada");
        return;
    }
    printf("Masukkan judul post: ");
    scanf("%s",judul); //nanti ganti pake mesin kata
    printf("Masukkan konten post: ");
    scanf("%s",konten); //nanti ganti pake mesin kata
    char ini[100];
    sprintf(ini,"P%03d",PostBiggestID); //todo: ganti dengan string.h buatan richard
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
                if(strcmp(foundPost->author_id,currentUser->id)) { 
                    printf("Anda bukan pembuat post %s! Hanya pembuat post yang dapat menghapus postingan ini",postID);
                    return;
                }
                printf("Apakah Anda yakin ingin menghapus post [%s] \"%s\"? (Y/N)", postID,foundPost->title);
                char confirm[1];
                scanf("%s",confirm); //nanti ganti dengan mesin kata
                if(!strcmp(confirm,"Y")){
                    deletePostByID(&currentNode->sub->posts,postID);
                } else {
                    return;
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