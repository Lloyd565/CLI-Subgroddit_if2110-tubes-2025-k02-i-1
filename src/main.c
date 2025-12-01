#include <stdio.h>
#include "main.h"

int main() {
    UserList userList;
    ListSubGroddit *listSubGroddit;
    
    printf("=== testing load===\n\n");
    
    // 1. Load User
    printf(">>> Loading Users...\n");
    CreateEmptyUserList(&userList);
    LoadUser(&userList, "config");
    PrintListUsers(userList);
    printf("\n");
    
    // 2. Load Subgroddit
    printf(">>> Loading Subgroddits...\n");
    listSubGroddit = createListSubGroddit();
    LoadSubgroddit(listSubGroddit, "config");
    PrintSubGroddits(listSubGroddit);
    printf("\n");
    
    // 3. Load Post
    printf(">>> Loading Posts...\n");
    LoadPost(listSubGroddit, "config");
    printf("Posts loaded successfully!\n\n");
    
    // 4. Load Comment
    printf(">>> Loading Comments...\n");
    LoadComment(listSubGroddit, "config");
    printf("Comments loaded successfully!\n\n");
    
    printf("subgroddit debug\n\n");
    
    SubGrodditNode *currSub = listSubGroddit->head;
    while (currSub != NULL) {
        printf("┌─────────────────────────────────────────┐\n");
        printf("│ Subgroddit: %s (ID: %s)\n", 
               currSub->sub->name, currSub->sub->id);
        printf("└─────────────────────────────────────────┘\n");
        
        PrintPostsInSubGroddit(currSub->sub);
        printf("\n");
        
        currSub = currSub->next;
    }
    
    printf("=== tes post dan commentnya ===\n");
    SubGroddit *testSub = findSubGrodditByName(listSubGroddit, "r/algorithms");
    if (testSub != NULL) {
        Post *testPost = findPostInSubGroddit(testSub, "P001");
        if (testPost != NULL) {
            printf("\n");
            displayPost(*testPost);
            printf("\nComment Tree:\n");
            PrintComments(testPost->root, "");
        } else {
            printf("Post P001 tidak ditemukan\n");
        }
    } else {
        printf("Subgroddit r/algorithms tidak ditemukan\n");
    }
    
    destroyListSubGroddit(listSubGroddit);
   
    return 0;
}

// helper
void PrintListUsers(UserList L) {
    printf("╔════════════════════════════════════════════════════════════╗\n");
    printf("║                      USER LIST                             ║\n");
    printf("╠════════════════════════════════════════════════════════════╣\n");
    
    UserAddress p = L.first;
    int count = 1;
    
    while (p != NULL) {
        printf("║ %d. %-8s | %-20s | Karma: %-5d        ║\n",
               count,
               p->info.id,
               p->info.username,
               p->info.karma);
        p = p->next;
        count++;
    }
    
    printf("╚════════════════════════════════════════════════════════════╝\n");
    printf("Total users: %d\n", count - 1);
}

void PrintSubGroddits(ListSubGroddit *LSG) {
    SubGrodditNode *curr = LSG->head;
    int count = 1;
    
    while (curr != NULL) {
        printf("%d. %s (ID: %s)\n",
               count,
               curr->sub->name,
               curr->sub->id);
        curr = curr->next;
        count++;
    }
    
    printf("Total subgroddits: %d\n", count - 1);
}



void PrintPostsInSubGroddit(SubGroddit *sub) {
    PostNode *curr = sub->posts.head;
    int count = 1;
    
    if (curr == NULL) {
        printf("  (No posts)\n");
        return;
    }
    
    while (curr != NULL) {
        printf("  %d. [%s] %s\n", 
               count,
               curr->post->id,
               curr->post->title);
        printf("     oleh: %s | ↑%d ↓%d\n",
               curr->post->author,
               curr->post->upVote,
               curr->post->downVote);
        printf("     Content: %.60s%s\n",
               curr->post->content,
               strlen(curr->post->content) > 60 ? "..." : "");
        printf("\n");
        
        curr = curr->next;
        count++;
    }
}

void PrintComments(CommentTree root, char *indent) {
    if (root == NULL) return;
    
    for (int i = 0; i < root->numChildren; i++) {
        CommentTree child = root->children[i];
        
        printf("%s", indent);
        if (i == root->numChildren - 1) {
            printf("└── ");
        } else {
            printf("├── ");
        }
        
        printf("[%d] %s\n", child->id, child->content);
        
        // Recursively print children
        char newIndent[256];
        snprintf(newIndent, sizeof(newIndent), "%s%s", 
                 indent, 
                 (i == root->numChildren - 1) ? "    " : "│   ");
        
        PrintComments(child, newIndent);
    }
}
// #include <stdio.h>
// #include "adt/boolean.h"
// #include "core/user.h"
// #include "core/profile.h"
// #include "utils/string.h"  
// #include "adt/mesinkata.h"
// #include "core/save_load.h"


// void handleRegister() {
//     if (isLoggedIn) {
//         printf("Anda tidak dapat melakukan registrasi karena telah login sebagai %s\n",
//                currentUser->username);
//         return;
//     }

//     char uname[256];
//     char pass[64];
//     char err[128];

//     printf("Masukkan username (akhiri dengan ';'):\n");
//     STARTWORD();                        
//     if (EndWord) {
//         printf("Username tidak boleh kosong.\n");
//         return;
//     }
//     WordToCString(currentWord, uname, 256);

//     if (!IsUsernameAvailable(&userList, uname)) {
//         printf("Maaf, username %s sudah terdaftar :(. Harap pilih username yang lain.\n",
//                uname);
//         return;     
//     }

//     printf("Masukkan kata sandi (akhiri dengan ';'):\n");
//     STARTWORD();                         
//     if (EndWord) {
//         printf("Password tidak boleh kosong.\n");
//         return;
//     }
//     WordToCString(currentWord, pass, 64);

//     if (RegisterUser(&userList, uname, pass, err, 128)) {
//         printf("Akun dengan username %s berhasil didaftarkan!\n", uname);
//         printf("Silahkan gunakan perintah LOGIN untuk mengakses fitur-fitur Groddit\n");
//     } else {
//         printf("Registrasi gagal: %s\n", err);
//     }
// }


// void handleLogin() {
//     if (isLoggedIn) {
//         printf("Anda sudah login sebagai %s\n", currentUser->username);
//         return;
//     }

//     char uname[256];
//     char pass[64];
//     char err[128];

//     printf("Masukkan username (akhiri dengan ';'):\n");
//     STARTWORD();
//     if (EndWord) {
//         printf("Username tidak boleh kosong.\n");
//         return;
//     }
//     WordToCString(currentWord, uname, 256);

//     printf("Masukkan kata sandi (akhiri dengan ';'):\n");
//     STARTWORD();
//     if (EndWord) {
//         printf("Password tidak boleh kosong.\n");
//         return;
//     }
//     WordToCString(currentWord, pass, 64);

//     if (LoginUser(&userList, uname, pass, err, 128)) {
//         printf("Login berhasil, selamat datang di Groddit!\n");
//     } else {
//         printf("%s\n", err);
//     }
// }

// void handleLogout() {
//     if (!isLoggedIn) {
//         printf("Anda belum login! Masuk terlebih dahulu untuk dapat mengakses Groddit.\n");
//         return;
//     }

//     LogoutUser();
//     printf("Anda berhasil logout. Sampai jumpa di pertemuan berikutnya!\n");
// }

// void handleProfile() {
//     if (!isLoggedIn) {
//         printf("Anda belum login! Masuk terlebih dahulu untuk dapat mengakses Groddit.\n");
//         return;
//     }

//     char targetUname[256];

//     printf("Masukkan username yang ingin dilihat profilnya (akhiri dengan ';'):\n");
//     STARTWORD();
//     if (EndWord || currentWord.Length == 0) {
//         printf("Username tidak boleh kosong.\n");
//         return;
//     }

//     WordToCString(currentWord, targetUname, 256);

//     /* viewer = user yang sedang login */
//     ShowUserProfile(&userList, currentUser->username, targetUname);
// }

// int main() {
//     UserList userList;
//     EnablePasswordHashing();


//     printf("Perintah yang tersedia:\n");
//     printf("  REGISTER;\n");
//     printf("  LOGIN;\n");
//     printf("  LOGOUT;\n");
//     printf("  PROFILE;\n"); 
//     printf("  QUIT;\n\n");

//     while (1) {
//         printf(">> ");
//         STARTWORD();

//         if (EndWord || currentWord.Length == 0) {
//             continue;
//         }

//         if (isWordEqual(currentWord, StringToWord("REGISTER"))) {
//             handleRegister();
//         } else if (isWordEqual(currentWord, StringToWord("LOGIN"))) {
//             handleLogin();
//         } else if (isWordEqual(currentWord, StringToWord("LOGOUT"))) {
//             handleLogout();
//         } else if (isWordEqual(currentWord, StringToWord("PROFILE"))) {
//             handleProfile();
//         } else if (isWordEqual(currentWord, StringToWord("QUIT"))) {
//             printf("Anda telah keluar dari program Groddit.\n");
//             break;
//         } else {
//             if (!isLoggedIn) {
//                 printf("Anda harus login terlebih dahulu untuk menggunakan perintah ini.\n");
//             } else {
//                 printf("Perintah belum diimplementasikan atau tidak dikenali.\n");
//             }
//         }
//     }

//     return 0;
// }

// // POST

// // int main() {
// // //contoh penggunaan:    
// //     CommentTree post_root = CreateRoot(); //untuk membuat root
// //     //contoh kalo ngepost ke root alias comment langsung ke post
// //     postComment(post_root, -1, "First comment on this post!");
// //     postComment(post_root, -1, "Second comment here.");
// //     postComment(post_root, -1, "This is getting interesting...");
// //     printf("\n");
// //     //contoh kalo ngelihat isi komentar dari post
// //     ShowComment(post_root, -1);
// //     printf("\n");
    
// //     //contoh kalo mau reply ke komentar dengan id tertentu
// //     postComment(post_root, 0, "Reply to first comment");
// //     postComment(post_root, 0, "Another reply to first comment");
// //     postComment(post_root, 1, "Reply to second comment");
// //     postComment(post_root, 4, "Reply to a reply!");
// //     printf("\n");
    
// //     //contoh melihat reply dari komentar dengan id tertentu
// //     ShowComment(post_root, 1);
// //     printf("\n");
// //     ShowComment(post_root, 2);

// //     printf("\n");
    
// //     return 0;
// // }

// // COMMENT

// // int main() {
// // //contoh penggunaan:    
// //     CommentTree post_root = CreateRoot(); //untuk membuat root
// //     //contoh kalo ngepost ke root alias comment langsung ke post
// //     postComment(post_root, -1, "First comment on this post!");
// //     postComment(post_root, -1, "Second comment here.");
// //     postComment(post_root, -1, "This is getting interesting...");
// //     printf("\n");
// //     //contoh kalo ngelihat isi komentar dari post
// //     ShowComment(post_root, -1);
// //     printf("\n");
    
// //     //contoh kalo mau reply ke komentar dengan id tertentu
// //     postComment(post_root, 0, "Reply to first comment");
// //     postComment(post_root, 0, "Another reply to first comment");
// //     postComment(post_root, 1, "Reply to second comment");
// //     postComment(post_root, 4, "Reply to a reply!");
// //     printf("\n");
    
// //     //contoh melihat reply dari komentar dengan id tertentu
// //     ShowAllChildren(post_root, "");

// //     printf("\n");
    
// //     return 0;
// // }
