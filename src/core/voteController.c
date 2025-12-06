#include "voteController.h"
#include "../adt/VoteList.h"
#include "postController.h"
#include "user.h"
void UPVOTE_POST(char target[]){ 
    Post *post=findPostByIdGlobal(target);
    if(post==NULL){
        printf("post tidak ditemukan");
        return;
    }
    if(str_equal(post->author_id,currentUser->id)){
        printf("Anda tidak dapat memberikan vote pada post Anda sendiri!");
        return;
    }
    int retcode=upvote(currentUser->id,atoi(target+1),POST_TYPE);
    if(retcode==0){
        printf("Anda sudah memberikan upvote pada post [%s].",target);
        return;
    } else if(retcode==-1){
        post->downVote--;
        post->upVote++;
        FindUserById(&userList,post->author_id)->karma++;
        printf("Vote Anda pada post [%s] berhasil diubah menjadi upvote.\n", target);
        return;
    }
    post->upVote++;
    FindUserById(&userList,post->author_id)->karma++;
    printf("Anda berhasil memberikan upvote pada post [%s]\n", target);
}
void DOWNVOTE_POST(char target[]){ //todo: tambahkan kondisi  ketika POST tidak ditemukan
    Post *post=findPostByIdGlobal(target);
    if(post==NULL){
        printf("post tidak ditemukan");
        return;
    }
    if(str_equal(post->author_id,currentUser->id)){
        printf("Anda tidak dapat memberikan vote pada post Anda sendiri!");
        return;
    }
    int retcode=downvote(currentUser->id,atoi(target+1),POST_TYPE);
    if(retcode==0){
        printf("Anda sudah memberikan downvote pada post [%s].\n", target);
        return;
    } else if(retcode==-1){
        post->downVote++;
        post->upVote--;
        FindUserById(&userList,post->author_id)->karma--;
        printf("Vote Anda pada post [%s] berhasil diubah menjadi downvote.\n", target);
        return;
    }
    post->downVote++;
    FindUserById(&userList,post->author_id)->karma--;
    printf("Anda berhasil memberikan downvote pada post [%s]\n", target);
}
void UNDO_VOTE_POST(char target[]){
    Post *post=findPostByIdGlobal(target);
    if(post==NULL){
        printf("post tidak ditemukan");
        return;
    }
    int retcode=unvote(currentUser->id,atoi(target+1),POST_TYPE);
    if(retcode==0){
        printf("Anda belum memberikan vote untuk post ini.");
        return;
    } 
    if(retcode==1){
        post->upVote--;
        FindUserById(&userList,post->author_id)->karma--;
    } else{
        post->downVote--;
        FindUserById(&userList,post->author_id)->karma++;
    }
    printf("Anda berhasil melakukan unvote pada post ini");
}
void UPVOTE_COMMENT(char PostID[],int target){
    Post *post=findPostByIdGlobal(PostID);
    if(post==NULL){
        printf("post tidak ditemukan");
        return;
    }
    CommentTree comment = searchbyid(post->root,target);
    if(comment==NULL){
        printf("Comment tidak ditemukan");
        return;
    }
    if(str_equal(comment->author_id,currentUser->id)){ 
        printf("Anda tidak dapat memberikan vote pada post Anda sendiri!");
        return;
    }
    int retcode=upvote(currentUser->id,target,COMMENT_TYPE);
    if(retcode==0){
        printf("Anda sudah memberikan upvote pada comment [%d].\n", target);
        return;
    }else if(retcode==-1){
        comment->downVote--;
        comment->upVote++;
        FindUserById(&userList,comment->author_id)->karma++;
        printf("Vote Anda pada komentar #%d berhasil diubah menjadi upvote.\n", target);
        return;
    }
    comment->upVote++;
    FindUserById(&userList,comment->author_id)->karma++;
    printf("Anda berhasil memberikan upvote pada comment #%d", target);
}
void DOWNVOTE_COMMENT(char PostID[],int target){
    Post *post=findPostByIdGlobal(PostID);
    if(post==NULL){
        printf("post tidak ditemukan");
        return;
    }
    CommentTree comment = searchbyid(post->root,target);
    if(comment==NULL){
        printf("Comment tidak ditemukan");
        return;
    }
    if(str_equal(comment->author_id,currentUser->id)){ 
        printf("Anda tidak dapat memberikan vote pada post Anda sendiri!");
        return;
    }
    int retcode=downvote(currentUser->id,target,COMMENT_TYPE);
    if(retcode==0){
        printf("Anda sudah memberikan downvote pada comment [%d].\n", target);
        return;
    } else if(retcode==-1){
        comment->upVote--;
        comment->downVote++;
    FindUserById(&userList,comment->author_id)->karma--;
        printf("Vote Anda pada komentar #%d berhasil diubah menjadi downvote.\n", target);
        return;
    }
    comment->downVote++;
    FindUserById(&userList,comment->author_id)->karma--;
    printf("Anda berhasil memberikan downvote pada comment #%d", target);
}
void UNDO_VOTE_COMMENT(char PostID[],int target){
    Post *post=findPostByIdGlobal(PostID);
    if(post==NULL){
        printf("post tidak ditemukan");
        return;
    }
    CommentTree comment = searchbyid(post->root,target);
    if(comment==NULL){
        printf("Comment tidak ditemukan");
        return;
    }
    int retcode=unvote(currentUser->id,target,COMMENT_TYPE);
    if(retcode==0){
        printf("Anda belum memberikan vote pada comment ini.");
        return;
    } 
    if(retcode==1){
        comment->upVote--;
        FindUserById(&userList,comment->author_id)->karma--;
    } else{
        comment->downVote--;
        FindUserById(&userList,comment->author_id)->karma++;
    }
    printf("Anda berhasil melakukan unvote pada comment ini");
}


int upvote(char *userId, int targetId, int targetType) {
    if (userId == NULL || (targetType != POST_TYPE && targetType != COMMENT_TYPE)) return false;
    return addVote(userId, targetId, targetType, 1);
}

int downvote(char *userId, int targetId, int targetType) {
    if (userId == NULL || (targetType != POST_TYPE && targetType != COMMENT_TYPE)) return false;
    return addVote(userId, targetId, targetType, -1);
}

int unvote(char *userId, int targetId, int targetType) {
    if (userId == NULL || (targetType != POST_TYPE && targetType != COMMENT_TYPE)) return false;
    return removeVote(userId, targetId, targetType);
}

// boolean isVoted(char *userId, int targetId, int targetType) {
//     if (userId == NULL || (targetType != POST_TYPE && targetType != COMMENT_TYPE)) return false;
//     int vote = getUserVote(userId, targetId, targetType);
//     return (vote != -1);
// }

void getVoteCounts(int targetId, int targetType, int *upvotes, int *downvotes) {
    if (upvotes == NULL || downvotes == NULL) return;
    getVoteCount(targetId, targetType, upvotes, downvotes);
}