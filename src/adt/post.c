#include "post.h"
#include <time.h>

Post *createPost(char Postcontent[],char id[],char title[], char author[]){
    Post *post=malloc(sizeof(Post));
    if (post == NULL) return NULL;
    post->content=malloc(str_len(Postcontent)+1);
    if (post->content == NULL) {
        free(post);
        return NULL;
    }
    str_copy(post->content, Postcontent,str_len(Postcontent)+1);
    post->title=malloc(str_len(title)+1);
    if (post->title == NULL) {
        free(post->content);
        free(post);
        return NULL;
    }
    str_copy(post->title, title,str_len(title)+1);
    str_copy(post->author_id, author,9);

    time_t now = time(NULL);
    struct tm *tm_info = localtime(&now);
    strftime(post->created_at, sizeof(post->created_at), "%Y-%m-%d %H:%M:%S", tm_info);
    
    post->upVote=0;
    post->downVote=0;
    str_copy(post->id, id,5);
    post->root = CreateRoot();
    post->subgroddit = NULL;
    
    return post;
}

void deletePost(Post *target){
    free(target->content);
    free(target->title);
    deleteTree(target->root);
    free(target);
}
void editPost(char newContent[],Post *post){
    free(post->content);
    post->content=malloc(str_len(newContent)+1);
    str_copy(post->content, newContent,str_len(newContent)+1);
}
void displayPost(Post post) {
    printf("=========================================\n");
    printf("[%s] %s\n", post.subgroddit->name, post.title);
    printf("oleh: %s\n", FindUserById(&userList, post.author_id)->username);
    printf("=========================================\n");
    printf("%s\n", post.content);
    printf("^ %d   v %d\n", post.upVote, post.downVote);
    printf("komentar:\n");
    
    ShowAllChildren(post.root, "");
    
    printf("=========================================\n");
}

void upVotePost(Post *post) {
    if (post != NULL) post->upVote++;
}

void downVotePost(Post *post) {
    if (post != NULL) post->downVote++;
}