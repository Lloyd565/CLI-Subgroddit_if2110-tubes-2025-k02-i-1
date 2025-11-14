#include "core/comment.h"
#include <string.h>

int main() {
//contoh penggunaan:    
    CommentTree post_root = CreateRoot(); //untuk membuat root
    //contoh kalo ngepost ke root alias comment langsung ke post
    postComment(post_root, -1, "First comment on this post!");
    postComment(post_root, -1, "Second comment here.");
    postComment(post_root, -1, "This is getting interesting...");
    printf("\n");
    //contoh kalo ngelihat isi komentar dari post
    ShowComment(post_root, -1);
    printf("\n");
    
    //contoh kalo mau reply ke komentar dengan id tertentu
    postComment(post_root, 0, "Reply to first comment");
    postComment(post_root, 0, "Another reply to first comment");
    postComment(post_root, 1, "Reply to second comment");
    postComment(post_root, 4, "Reply to a reply!");
    printf("\n");
    
    //contoh melihat reply dari komentar dengan id tertentu
    ShowComment(post_root, 1);
    printf("\n");
    ShowComment(post_root, 2);

    printf("\n");
    
    return 0;
}