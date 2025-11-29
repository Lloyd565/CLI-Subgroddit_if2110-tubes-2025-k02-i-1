#include "subgroddit.h"
#include "post.h"

Post *createPost(char Postcontent[],char id[],char title[], char author[]){
    Post *post=malloc(sizeof(Post));
    post->content=malloc(strlen(Postcontent)+1);
    strcpy(post->content,Postcontent);
    post->title=malloc(strlen(title)+1);
    strcpy(post->title,title);
    post->author=malloc(strlen(author)+1);
    strcpy(post->author,author);
    post->subgroddit=NULL;

    post->upVote=0;
    post->downVote=0;
    strcpy(post->id,id);
    post->root= CreateRoot();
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
    printf("[%s] ",post.subgroddit->name);
    printf("%s\n",post.title);
    printf("oleh: %s\n",post.author);
    printf("═══════════════════════════════════════\n");
    printf("%s\n",post.content);
    printf("↑ %d   ↓ %d\n\n",post.upVote,post.downVote);
    printf("komentar: \n");
    showChildren(post.root);
}
void upVotePost(Post *post){ 
    post->upVote++;
}
void downVotePost(Post *post){
    post->downVote++;
}