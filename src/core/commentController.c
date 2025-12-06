#include "commentController.h"
#include "postController.h"
#include "user.h"
#include "ContentModeration.h"
#include "../utils/string.h"
void COMMENT(char postID[],int commentID){
    Post *post=findPostByIdGlobal(postID);
    printf("Masukkan isi komentar: ");
    char konten[100];
    ReadStringUntil(';');
    str_copy(konten, currentWord.TabWord, sizeof(konten));
    char *bad=CheckBanWord(konten);
    if(bad!=NULL) {
        printf("Komentar gagal dibuat karena mengandung kata terlarang: %s\n",bad);
        return;
    }
    postComment(post->root,commentID,konten);
}
void DELETE_COMMENT(char postID[], int commentID){
    Post *post=findPostByIdGlobal(postID);
    deleteComment(post->root,commentID,currentUser->id);
}

//helper
void postComment(CommentTree root,int targetId,char comment[]){
    CommentTree target= searchbyid(root,targetId);
    if(target==NULL) {printf("reply/comment with this id does not found\n"); return;}    
    CommentTree newComment = createTreeNodeWithGlobalId(comment,currentUser->id);
    insertNode(target, newComment);
    printf("Successfully post comment/reply with global id %d\n", newComment->id);
}
void ShowComment(CommentTree root,int targetId){
    CommentTree target= searchbyid(root,targetId);
    if(target==NULL) {printf("reply/comment with this id does not found\n"); return;}
    showItself(target);
    showChildren(target);
}
void deleteComment(CommentTree root,int targetId,char userid[]){
    if(targetId==-1){printf("Can not remove root\n"); return;}
    CommentTree target= searchbyid(root,targetId);
    if(!str_equal(target->author_id,userid)){ printf("Anda bukan pembuat komentar ini\n"); return;}
    if(target==NULL) {printf("reply/comment with this id does not found\n"); return;}
    if (!deleteTree(target)) {printf("Error happen while deleting reply/comment\n"); return;}
    printf("comment with id %d successfully deleted\n",targetId);
}
int CountUserComment(char userId[]){
    SubGrodditNode *currentNode = subgroddits->head;  
    int x=0;  
    while (currentNode != NULL) {
        if (currentNode->sub != NULL) {
            PostNode *p=currentNode->sub->posts.head;
            while (p!=NULL)
            {
                x+=countUserCommentInsideRoot(p->post->root,userId);
                p=p->next;
            }
        }
        currentNode = currentNode->next; 
    }
    return x;
}