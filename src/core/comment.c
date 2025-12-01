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

boolean upvoteComment(Post *post, int commentId, char *userId) {
    boolean result = upvote(userId, commentId, COMMENT_TYPE);
    if (result) {
        updateCommentVoteCounts(post->root, commentId);
    }
    return result;
}

boolean downvoteComment(Post *post, int commentId, char *userId) {
    boolean result = downvote(userId, commentId, COMMENT_TYPE);
    if (result) {
        updateCommentVoteCounts(post->root, commentId);
    }
    return result;
}

boolean unvoteComment(Post *post, int commentId, char *userId) {
    boolean result = unvote(userId, commentId, COMMENT_TYPE);
    if (result) {
        updateCommentVoteCounts(post->root, commentId);
    }
    return result;
}

boolean hasUserVotedComment(int commentId, char *userId) {
    return isVoted(userId, commentId, COMMENT_TYPE);
}