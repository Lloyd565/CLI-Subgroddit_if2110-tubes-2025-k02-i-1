#include "comment.h"

void postComment(CommentTree root,int targetId,char comment[]){
    CommentTree target= searchbyid(root,targetId);
    int id=findCurrentBiggestId(root)+1;
    if(target==NULL) {printf("reply/comment with this id does not found\n"); return;}
    insertNode(target,createTreeNode(id,comment));
    printf("Succesfully post comment/reply with id %d\n", id);
}
void ShowComment(CommentTree root,int targetId){
    CommentTree target= searchbyid(root,targetId);
    if(target==NULL) {printf("reply/comment with this id does not found\n"); return;}
    showItself(target);
    showChildren(target);
}
void deleteComment(CommentTree root,int targetId){
    if(targetId==-1){printf("Can not remove root\n"); return;}
    CommentTree target= searchbyid(root,targetId);
    if(target==NULL) {printf("reply/comment with this id does not found\n"); return;}
    if (!deleteTree(target)) {printf("Error happen while deleting reply/comment\n"); return;}
    printf("comment with id %d succesfully deleted",targetId);
}