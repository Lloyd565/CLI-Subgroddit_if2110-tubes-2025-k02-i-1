#ifndef COMMENTTREE_H
#define COMMENTTREE_H
#include "boolean.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Global comment ID management
extern int globalCommentIdCounter;

typedef struct tree_node* CommentTree;

typedef struct tree_node {
    char author_id[9];
    char *content;
    int id;
    int upVote;
    int downVote;
    int numChildren;          
    CommentTree parent;
    CommentTree *children;
} tree_node;

/**
 * @brief Creates the root node for a comment tree.
 * 
 * @return CommentTree Pointer to the newly created root node, or NULL if allocation fails
 * 
 * @post A new root node is created with:
 *       - id set to -1
 *       - content set to "."
 *       - numChildren initialized to 0
 *       - children initialized to NULL
 *       - parent initialized to NULL
 * @note Root nodes have a special ID of -1 to distinguish them from regular nodes
 */
CommentTree CreateRoot();

/**
 * @brief Creates a new comment tree node with the specified ID and content.
 * 
 * @param id Unique identifier for the new node
 * @param content Text content to be stored in the node.
 * @return CommentTree Pointer to the newly created node, or NULL if allocation fails
 * 
 * @pre content must be a valid null-terminated string
 * @post A new tree node is created with:
 *       - id set to the provided value
 *       - content copied from the input string
 *       - numChildren initialized to 0
 *       - children initialized to NULL
 *       - parent initialized to NULL
 */
CommentTree createTreeNode(int id, char content[],char author_id[]);

/**
 * @brief Creates a new comment tree node with globally unique ID and specified content.
 * 
 * @param content Text content to be stored in the node.
 * @return CommentTree Pointer to the newly created node, or NULL if allocation fails
 * 
 * @pre content must be a valid null-terminated string
 * @post A new tree node is created with:
 *       - id set to next global unique ID
 *       - content copied from the input string
 *       - numChildren initialized to 0
 *       - children initialized to NULL
 *       - parent initialized to NULL
 */
CommentTree createTreeNodeWithGlobalId(char content[],char author_id[]);

/**
 * @brief Initialize the global comment ID counter system.
 */
void initGlobalCommentId();

/**
 * @brief Get the next global comment ID.
 * @return int Next unique global comment ID
 */
int getNextGlobalCommentId();

/**
 * @brief Inserts a child node under the specified parent node.
 * 
 * @param parent The parent node to add the child to
 * @param node The child node to be inserted
 * 
 * @pre parent and node must be valid CommentTree nodes
 * @post parent->numChildren is incremented by 1
 * @post node is added as the last child of parent
 */
void insertNode(CommentTree parent,CommentTree node);

/**
 * @brief Prints the content of the specified node to stdout.
 * 
 * @param me The node whose content should be displayed
 */
void showItself(CommentTree me);

/**
 * @brief Displays all direct children of the specified node in tree format.
 * 
 * @param parent The parent node whose children should be displayed
 * 
 */
void showChildren(CommentTree parent);

/**
 * @brief Searches for a node with the specified ID.
 * 
 * @param root The root node to start searching from
 * @param id The ID to search for
 * @return CommentTree Pointer to the first node found with matching ID, or NULL if not found
 * 
 */
CommentTree searchbyid(CommentTree root, int id);

/**
 * @brief Finds the largest ID value in the entire tree.
 * 
 * @param root The root node to start searching from
 * @return int The largest ID found in the tree, or -1 if tree is empty (NULL)
 * 
 * @pre root can be NULL (empty tree) or a valid CommentTree node
 */
int findCurrentBiggestId(CommentTree root);

/**
 * @brief Removes a specific child node from its parent's children array.
 * 
 * @param parent The parent node to remove the child from
 * @param child The specific child node to remove
 * @return true if successfully remove the child, return false if parent->child is zero
 * 
 * @pre parent must be a valid CommentTree 
 * @pre child must have to be exist in parent->children
 * @post parent->numChildren is decremented by 1
 * @post parent->children array is compacted to remove the child reference
 * @note Does NOT free the child node's memory - only removes the reference
 */
boolean delete1Children(CommentTree parent,CommentTree child);

/**
 * @brief deletes all child nodes and their subtrees.
 * 
 * @param tree The node whose children should be deleted
 * 
 * @pre tree can be NULL or a valid CommentTree node
 * @post All child nodes and their descendants are freed from memory
 * @post The tree node itself remains valid but becomes a leaf node
 */
void deleteAllChild(CommentTree tree);

/**
 * @brief Deletes a tree node and removing it from its parent.
 * 
 * @param tree The tree node to delete
 * @return boolean True if deletion successful, false if tree has no parent
 * 
 * @pre tree must be a valid CommentTree
 * @post tree is removed from its parent's children array
 * @post tree and all its descendants are freed from memory
 * @post Parent's children array is updated and reallocated
 * @note Cannot delete root nodes (nodes without parents) - returns false
 */
boolean deleteTree(CommentTree tree);


void ShowAllChildren(CommentTree parent, char indentation[]);
int countUserCommentInsideRoot(CommentTree root, char authorId[]);
#endif