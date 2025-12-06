#include "CommentTree.h"
#include "../core/user.h"
#include "../utils/string.h"

int globalCommentIdCounter = 1;

void initGlobalCommentId() {
    globalCommentIdCounter = 1;
}

int getNextGlobalCommentId() {
    return globalCommentIdCounter++;
}

CommentTree createTreeNodeWithGlobalId(char content[],char author_id[]) {
    int globalId = getNextGlobalCommentId();
    return createTreeNode(globalId, content, author_id);
}

CommentTree CreateRoot(){
    return createTreeNode(-1,".","-");
}

CommentTree createTreeNode(int id,char content[],char author_id[]){
    CommentTree pohon=(CommentTree) malloc(sizeof(tree_node));
    pohon->id=id;
    pohon->upVote=0;
    pohon->downVote=0;
    pohon->numChildren=0;
    pohon->parent=NULL;
    pohon->children=NULL;
    pohon->content=malloc(str_len(content)+1);
    str_copy(pohon->author_id, author_id,9);
    str_copy(pohon->content, content,9);
    return pohon;
}

void insertNode(CommentTree parent,CommentTree node){
    parent->numChildren++;
    parent->children = realloc(parent->children, parent->numChildren * sizeof(CommentTree));
    if (parent->children == NULL) {
        // Handle allocation failure
        parent->numChildren--;
        return;
    }
    parent->children[parent->numChildren-1]=node;
    node->parent=parent;
}

void showItself(CommentTree me){
    printf("%s\n",me->content);
}

void showChildren(CommentTree parent){
    for (int i = 0; i < parent->numChildren; i++)
    {
        User *author = FindUserById(&userList, parent->children[i]->author_id);
        char *username = (author != NULL) ? author->username : "unknown";
        
        if(i==parent->numChildren-1){
            printf("L-- [%d] %s: %s\n", parent->children[i]->id, username, parent->children[i]->content);
            printf("    ^ %d  v %d\n", parent->children[i]->upVote, parent->children[i]->downVote);
        } else {
            printf("+-- [%d] %s: %s\n", parent->children[i]->id, username, parent->children[i]->content);
            printf("|   ^ %d  v %d\n", parent->children[i]->upVote, parent->children[i]->downVote);
            printf("|\n");
        }
    }
}

void ShowAllChildren(CommentTree parent, char indentation[]){
    for (int i = 0; i < parent->numChildren; i++)
    {
        User *author = FindUserById(&userList, parent->children[i]->author_id);
        char *username = (author != NULL) ? author->username : "unknown";
        
        char temp[strlen(indentation)+10];
        
        if(i==parent->numChildren-1){
            printf("%sL-- [%d] %s: %s\n", indentation, parent->children[i]->id, username, parent->children[i]->content);
            sprintf(temp,"%s    ", indentation);
        } else {
            printf("%s+-- [%d] %s: %s\n", indentation, parent->children[i]->id, username, parent->children[i]->content);
            sprintf(temp,"%s|   ", indentation);
        }
        ShowAllChildren(parent->children[i],temp);
    }
}

CommentTree searchbyid(CommentTree root, int id) {
    if (root == NULL) return NULL;
    if (root->id == id) return root;
    for (int i = 0; i < root->numChildren; i++) {
        CommentTree found = searchbyid(root->children[i], id);
        if (found != NULL) return found;
    }
    return NULL;
}

int countUserCommentInsideRoot(CommentTree root, char authorId[]) {
    int x=0;
    if (root == NULL) return 0;
    if (str_equal(root->author_id,authorId) && root->id!=-1) x++;
    for (int i = 0; i < root->numChildren; i++) {
        x+= countUserCommentInsideRoot(root->children[i], authorId);
    }
    return x;
}

boolean delete1Children(CommentTree parent,CommentTree child){
    if(parent->numChildren==0) return false;
    boolean found=false;
    parent->numChildren--;
    for (int i = 0; i < parent->numChildren; i++) {
        if(parent->children[i]==child) found=true;
        if(found==true) parent->children[i]= parent->children[i + 1];
    }
    parent->children=realloc(parent->children, parent->numChildren * sizeof(CommentTree));
    return true;
}

void deleteAllChild(CommentTree tree){
    if(tree->numChildren==0) return;
    for (int i = 0; i < tree->numChildren; i++)
    {
        deleteAllChild(tree->children[i]);
        free(tree->children[i]->content);
        free(tree->children[i]);
    }
    tree->numChildren=0;
    free(tree->children);
}

boolean deleteTree(CommentTree tree){
    CommentTree parent=tree->parent;
    if(parent!=NULL) {
        if(!delete1Children(parent,tree)) return false;
    }
    deleteAllChild(tree);
    free(tree->content);
    free(tree);
    return true;
}