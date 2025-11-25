#include "post.h"
#include "subgroddit.h"
#include "utils/string.h"
#include <string.h>

// Post *createPost(char Postcontent[],char id[],char title[], char author[]){
//     Post *post=malloc(sizeof(Post));
//     post->content=malloc(strlen(Postcontent)+1);
//     strcpy(post->content,Postcontent);
//     post->content=malloc(strlen(title)+1);
//     strcpy(post->title,title);
//     post->content=malloc(strlen(author)+1);
//     strcpy(post->author,author);

//     post->upVote=0;
//     post->downVote=0;
//     strcpy(post->id,id);
//     post->root= CreateRoot();
// }

// ada leak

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
void upVotePost(Post *post){ 
    post->upVote++;
}
void downVotePost(Post *post){
    post->downVote++;
}