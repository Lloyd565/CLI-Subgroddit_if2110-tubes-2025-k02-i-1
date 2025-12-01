#include "comment.h"

void postComment(CommentTree root,int targetId,char comment[]){
    CommentTree target= searchbyid(root,targetId);
    if(target==NULL) {printf("reply/comment with this id does not found\n"); return;}    
    CommentTree newComment = createTreeNodeWithGlobalId(comment);
    insertNode(target, newComment);
    printf("Successfully post comment/reply with global id %d\n", newComment->id);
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
    printf("comment with id %d successfully deleted\n",targetId);
}

boolean upvoteComment(int commentId, char *userId) {
    return upvote(userId, commentId, COMMENT_TYPE);
}

boolean downvoteComment(int commentId, char *userId) {
    return downvote(userId, commentId, COMMENT_TYPE);
}

boolean unvoteComment(int commentId, char *userId) {
    return unvote(userId, commentId, COMMENT_TYPE);
}

boolean hasUserVotedComment(int commentId, char *userId) {
    return isVoted(userId, commentId, COMMENT_TYPE);
}