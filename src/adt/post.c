#include "post.h"
#include "../core/vote.h"
#include <time.h>

Post *createPost(char Postcontent[],char id[],char title[], char author[]){
    Post *post=malloc(sizeof(Post));
    if (post == NULL) return NULL;
    post->content=malloc(str_len(Postcontent)+1);
    if (post->content == NULL) {
        free(post);
        return NULL;
    }
    str_copy(post->content, Postcontent, str_len(Postcontent)+1);
    post->title=malloc(str_len(title)+1);
    if (post->title == NULL) {
        free(post->content);
        free(post);
        return NULL;
    }
    str_copy(post->title, title, str_len(title)+1);
    post->author=malloc(str_len(author)+1);
    if (post->author == NULL) {
        free(post->content);
        free(post->title);
        free(post);
        return NULL;
    }
    str_copy(post->author, author, str_len(author)+1);

    time_t now = time(NULL);
    struct tm *tm_info = localtime(&now);
    strftime(post->created_at, sizeof(post->created_at), "%Y-%m-%d %H:%M:%S", tm_info);
    
    post->upVote=0;
    post->downVote=0;
    strcpy(post->id, id);
    post->root = CreateRoot();
    post->subgroddit = NULL;
    
    return post;
}

void deletePost(Post *target){
    free(target->content);
    free(target->title);
    free(target->author);
    deleteTree(target->root);
    free(target);
}
void editPost(char newContent[],Post *post){
    free(post->content);
    post->content=malloc(strlen(newContent)+1);
    strcpy(post->content, newContent);
}
void displayPost(Post post){
    printf("═══════════════════════════════════════\n");
    // printf("[%s] ",post.subgroddit->name)
    printf("%s\n",post.title);
    printf("oleh: %s\n",post.author);
    printf("═══════════════════════════════════════\n");
    printf("%s\n",post.content);
    printf("↑ %d   ↓ %d\n\n",post.upVote,post.downVote);
    printf("komentar: \n");
    showChildren(post.root);
}
void upVotePost(Post *post, char *userId){ 
    if (upvote(userId, atoi(post->id), POST_TYPE)) {
        post->upVote++;
    }
}
void downVotePost(Post *post, char *userId){
    if (downvote(userId, atoi(post->id), POST_TYPE)) {
        post->downVote++;
    }
}
void unvotePost(Post *post, char *userId,int voteType){
    if (unvote(userId, atoi(post->id), POST_TYPE)) {
       if(voteType==1){
        post->upVote--;
       } else{
        post->downVote--;
       }
    }
}