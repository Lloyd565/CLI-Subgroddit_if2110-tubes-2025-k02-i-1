#include "../adt/CommentTree.h"

/**
 * @brief Posts a new comment as a reply to the specified target comment or post.
 * 
 * @param root The root node of the comment tree
 * @param targetId The ID of the target comment to reply to, or -1 to comment on the post itself
 * @param comment The text content of the new comment to be posted
 * 
 * @pre root must be a valid CommentTree root node
 * @pre targetId must exist in the tree or use -1 for posting to the root
 * @post new comment is created as a child of the target node
 * @note id started from 0 and -1 is used to post comments directly to the post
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
