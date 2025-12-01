#ifndef COMMENT_H
#define COMMENT_H

#include "../adt/CommentTree.h"
#include "../adt/boolean.h"
#include "../adt/post.h"
#include "vote.h"


void COMMENT(char postID[],int commentID){
    Post *post=findPostByIdGlobal(postID);
    printf("Masukkan isi komentar: ");
    char konten[100];
    scanf("%s",konten); //nanti ganti dengan string.h punya richard
    postComment(post->root,commentID,konten);
}
void DELETE_COMMENT(char postID[], int commentID);

//helpers
/**
 * @brief Posts a new comment as a reply to the specified target comment or post.
 * 
 * @param root The root node of the comment tree
 * @param targetId The ID of the target comment to reply to, or -1 to comment on the post itself
 * @param comment The text content of the new comment to be posted
 * 
 * @pre root must be a valid CommentTree root node
 * @pre targetId must exist in the tree or use -1 for posting to the root
 * @post new comment is created as a child of the target node with globally unique ID
 * @note Uses global comment ID system. Root ID is -1 for posting directly to the post
 */
void postComment(CommentTree root,int targetId,char comment[]);


/**
 * @brief Displays a specific comment and all its replies.
 * 
 * @param root The root node of the comment tree to search in
 * @param targetId The ID of the comment to display
 * @note This will only show it's direct reply, so it's reply's replies wont be shown
 */
void ShowComment(CommentTree root,int targetId);

/**
 * @brief Deletes a specific comment and all its replies from the comment tree.
 * 
 * @param root The root node of the comment tree
 * @param targetId The ID of the comment to delete
 * 
 * @pre targetId must exist in the comment tree and not be -1
 * @post The target comment and all its replies are permanently removed
 */

void deleteComment(CommentTree root,int targetId);
//to upvote
boolean upvoteComment(Post *post, int commentId, char *userId);
//to downvote
boolean downvoteComment(Post *post, int commentId, char *userId);
//to unvote
boolean unvoteComment(Post *post, int commentId, char *userId);
//to check
boolean hasUserVotedComment(int commentId, char *userId);
#endif
