#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "main.h"

int main() {
    // Initialize system
    initializeSystem();
    
    // Show welcome message
    showWelcomeMessage();
    
    // Main command loop
    char input[1000];
    char command[100];
    char args[900];
    
    while (1) {
        printf("\n> ");
        readInputLine(input, sizeof(input));
        
        // Parse command and arguments
        parseCommandLine(input, command, args);
        
        // Process commands
        if (str_equal(command, "QUIT")) {
            printf("Anda telah keluar dari program Groddit.\n");
            break;
        }
        else if (str_equal(command, "REGISTER")) {
            if (isLoggedIn) {
                printf("Anda tidak dapat melakukan registrasi karena telah login sebagai %s\n", currentUser->username);
            } else {
                char username[MAX_USERNAME_LEN + 1];
                char password[MAX_PASSWORD_INPUT_LEN + 1];
                char errorMsg[500];
                
                printf("Masukkan username: ");
                readInputLine(username, sizeof(username));
                
                printf("Masukkan kata sandi: ");
                readInputLine(password, sizeof(password));
                
                if (RegisterUser(&userList, username, password, errorMsg, sizeof(errorMsg))) {
                    printf("Akun dengan username %s berhasil didaftarkan! Silahkan gunakan perintah LOGIN untuk mengakses fitur-fitur Groddit\n", username);
                } else {
                    printf("%s\n", errorMsg);
                }
            }
        }
        else if (str_equal(command, "LOGIN")) {
            if (isLoggedIn) {
                printf("Anda sudah login sebagai %s\n", currentUser->username);
            } else {
                char username[MAX_USERNAME_LEN + 1];
                char password[MAX_PASSWORD_INPUT_LEN + 1];
                char errorMsg[500];
                
                printf("Masukkan username: ");
                readInputLine(username, sizeof(username));
                
                printf("Masukkan kata sandi: ");
                readInputLine(password, sizeof(password));
                
                if (LoginUser(&userList, username, password, errorMsg, sizeof(errorMsg))) {
                    printf("Login berhasil, selamat datang di Groddit!\n");
                    showMainMenu();
                } else {
                    printf("%s\n", errorMsg);
                }
            }
        }
        else if (str_equal(command, "LOGOUT")) {
            if (!isLoggedIn) {
                printf("Anda belum login! Masuk terlebih dahulu untuk dapat mengakses Groddit.\n");
            } else {
                LogoutUser();
                printf("Anda berhasil logout. Sampai jumpa di pertemuan berikutnya!\n");
            }
        }
        else if (str_equal(command, "PROFILE")) {
            if (!isLoggedIn) {
                printf("Anda belum login! Masuk terlebih dahulu untuk dapat mengakses Groddit.\n");
            } else {
                HandleProfileCommand(args[0] ? args : currentUser->username);
            }
        }
        else if (str_equal(command, "POST")) {
            if (!isLoggedIn) {
                printf("Anda belum login! Masuk terlebih dahulu untuk dapat mengakses Groddit.\n");
            } else {
                POST();
            }
        }
        else if (str_equal(command, "VIEW_POST")) {
            if (!isLoggedIn) {
                printf("Anda belum login! Masuk terlebih dahulu untuk dapat mengakses Groddit.\n");
            } else if (args[0] == '\0') {
                printf("Gunakan: VIEW_POST <post_id>\n");
            } else {
                VIEW_POST(args);
            }
        }
        else if (str_equal(command, "DELETE_POST")) {
            if (!isLoggedIn) {
                printf("Anda belum login! Masuk terlebih dahulu untuk dapat mengakses Groddit.\n");
            } else if (args[0] == '\0') {
                printf("Gunakan: DELETE_POST <post_id>\n");
            } else {
                DELETE_POST(args);
            }
        }
        else if (str_equal(command, "CREATE_SUBGRODDIT")) {
            if (!isLoggedIn) {
                printf("Anda belum login! Masuk terlebih dahulu untuk dapat mengakses Groddit.\n");
            } else if (args[0] == '\0') {
                printf("Gunakan: CREATE_SUBGRODDIT <name>\n");
            } else {
                CREATE_SUBGRODDIT(args);
            }
        }
        else if (str_equal(command, "VIEW_SUBGRODDIT")) {
            if (!isLoggedIn) {
                printf("Anda belum login! Masuk terlebih dahulu untuk dapat mengakses Groddit.\n");
            } else {
                char name[100], mode[10], order[10];
                int parsed = sscanf(args, "%s %s %s", name, mode, order);
                
                if (parsed < 3) {
                    printf("Gunakan: VIEW_SUBGRODDIT <name> <mode> <order>\n");
                    printf("Mode: HOT atau NEW\n");
                    printf("Order: INCR atau DECR\n");
                } else {
                    VIEW_SUBGRODDIT(name, mode, order);
                }
            }
        }
        else if (str_equal(command, "COMMENT")) {
            if (!isLoggedIn) {
                printf("Anda belum login! Masuk terlebih dahulu untuk dapat mengakses Groddit.\n");
            } else {
                char postId[10];
                int commentId;
                int parsed = sscanf(args, "%s %d", postId, &commentId);
                
                if (parsed < 2) {
                    printf("Gunakan: COMMENT <post_id> <comment_id>\n");
                    printf("Gunakan -1 untuk komentar baru pada post\n");
                } else {
                    COMMENT(postId, commentId);
                }
            }
        }
        else if (str_equal(command, "DELETE_COMMENT")) {
            if (!isLoggedIn) {
                printf("Anda belum login! Masuk terlebih dahulu untuk dapat mengakses Groddit.\n");
            } else {
                char postId[10];
                int commentId;
                int parsed = sscanf(args, "%s %d", postId, &commentId);
                
                if (parsed < 2) {
                    printf("Gunakan: DELETE_COMMENT <post_id> <comment_id>\n");
                } else {
                    DELETE_COMMENT(postId, commentId);
                }
            }
        }
        else if (str_equal(command, "UPVOTE_POST")) {
            if (!isLoggedIn) {
                printf("Anda belum login! Masuk terlebih dahulu untuk dapat mengakses Groddit.\n");
            } else if (args[0] == '\0') {
                printf("Gunakan: UPVOTE_POST <post_id>\n");
            } else {
                UPVOTE_POST(args);
            }
        }
        else if (str_equal(command, "DOWNVOTE_POST")) {
            if (!isLoggedIn) {
                printf("Anda belum login! Masuk terlebih dahulu untuk dapat mengakses Groddit.\n");
            } else if (args[0] == '\0') {
                printf("Gunakan: DOWNVOTE_POST <post_id>\n");
            } else {
                DOWNVOTE_POST(args);
            }
        }
        else if (str_equal(command, "UNDO_VOTE_POST")) {
            if (!isLoggedIn) {
                printf("Anda belum login! Masuk terlebih dahulu untuk dapat mengakses Groddit.\n");
            } else if (args[0] == '\0') {
                printf("Gunakan: UNDO_VOTE_POST <post_id>\n");
            } else {
                UNDO_VOTE_POST(args);
            }
        }
        else if (str_equal(command, "UPVOTE_COMMENT")) {
            if (!isLoggedIn) {
                printf("Anda belum login! Masuk terlebih dahulu untuk dapat mengakses Groddit.\n");
            } else {
                char postId[10];
                int commentId;
                int parsed = sscanf(args, "%s %d", postId, &commentId);
                
                if (parsed < 2) {
                    printf("Gunakan: UPVOTE_COMMENT <post_id> <comment_id>\n");
                } else {
                    UPVOTE_COMMENT(postId, commentId);
                }
            }
        }
        else if (str_equal(command, "DOWNVOTE_COMMENT")) {
            if (!isLoggedIn) {
                printf("Anda belum login! Masuk terlebih dahulu untuk dapat mengakses Groddit.\n");
            } else {
                char postId[10];
                int commentId;
                int parsed = sscanf(args, "%s %d", postId, &commentId);
                
                if (parsed < 2) {
                    printf("Gunakan: DOWNVOTE_COMMENT <post_id> <comment_id>\n");
                } else {
                    DOWNVOTE_COMMENT(postId, commentId);
                }
            }
        }
        else if (str_equal(command, "UNDO_VOTE_COMMENT")) {
            if (!isLoggedIn) {
                printf("Anda belum login! Masuk terlebih dahulu untuk dapat mengakses Groddit.\n");
            } else {
                char postId[10];
                int commentId;
                int parsed = sscanf(args, "%s %d", postId, &commentId);
                
                if (parsed < 2) {
                    printf("Gunakan: UNDO_VOTE_COMMENT <post_id> <comment_id>\n");
                } else {
                    UNDO_VOTE_COMMENT(postId, commentId);
                }
            }
        }
        else if (str_equal(command, "FOLLOW")) {
            if (!isLoggedIn) {
                printf("Anda belum login! Masuk terlebih dahulu untuk dapat mengakses Groddit.\n");
            } else if (args[0] == '\0') {
                printf("Gunakan: FOLLOW <username>\n");
            } else {
                char errorMsg[500];
                if (FollowUser(currentUser->username, args, errorMsg, sizeof(errorMsg))) {
                    printf("Anda berhasil mengikuti %s.\n", args);
                } else {
                    printf("%s\n", errorMsg);
                }
            }
        }
        else if (str_equal(command, "UNFOLLOW")) {
            if (!isLoggedIn) {
                printf("Anda belum login! Masuk terlebih dahulu untuk dapat mengakses Groddit.\n");
            } else if (args[0] == '\0') {
                printf("Gunakan: UNFOLLOW <username>\n");
            } else {
                char errorMsg[500];
                if (UnfollowUser(currentUser->username, args, errorMsg, sizeof(errorMsg))) {
                    printf("Anda berhasil berhenti mengikuti %s.\n", args);
                } else {
                    printf("%s\n", errorMsg);
                }
            }
        }
        else if (str_equal(command, "FOLLOWERS")) {
            if (!isLoggedIn) {
                printf("Anda belum login! Masuk terlebih dahulu untuk dapat mengakses Groddit.\n");
            } else {
                char username[MAX_USERNAME_LEN + 1];
                if (args[0] == '\0') {
                    str_copy(username, currentUser->username, sizeof(username));
                } else {
                    str_copy(username, args, sizeof(username));
                }
                ShowFollowers(username);
            }
        }
        else if (str_equal(command, "FOLLOWING")) {
            if (!isLoggedIn) {
                printf("Anda belum login! Masuk terlebih dahulu untuk dapat mengakses Groddit.\n");
            } else {
                char username[MAX_USERNAME_LEN + 1];
                if (args[0] == '\0') {
                    str_copy(username, currentUser->username, sizeof(username));
                } else {
                    str_copy(username, args, sizeof(username));
                }
                ShowFollowing(username);
            }
        }
        else if (command[0] == '\0') {
            // Empty command, continue
            continue;
        }
        else {
            printf("Perintah '%s' tidak dikenal. Silakan coba lagi.\n", command);
        }
    }
    
    return 0;
}

void initializeSystem() {
    // Initialize user list
    CreateEmptyUserList(&userList);
    
    // Initialize login state
    isLoggedIn = 0;
    currentUser = NULL;
    
    // Initialize password hashing (default disabled)
    DisablePasswordHashing();
    
    // Initialize social graph (assuming max 1000 users)
    InitSocialGraph(1000);
    
    // Initialize subgroddit list
    subgroddits = createListSubGroddit();
    
    // Initialize vote list
    initVoteList();
    
    // Initialize global comment ID counter
    initGlobalCommentId();
    
    // Initialize global ID counters
    PostBiggestID = 0;
    SubGrodditBiggestID = 0;
}
void showWelcomeMessage() {
    printf("=================================\n");
    printf("    Selamat datang di Groddit!   \n");
    printf("=================================\n");
    printf("Silakan gunakan perintah berikut:\n");
    printf("- REGISTER: Daftar akun baru\n");
    printf("- LOGIN: Masuk ke akun\n");
    printf("- QUIT: Keluar dari program\n");
    printf("=================================\n");
}


//this is placeholder, nanti ganti pake mesin kata
void parseCommandLine(char *input, char *command, char *args) {
    // Initialize
    command[0] = '\0';
    args[0] = '\0';
    
    // Skip leading whitespace
    while (*input == ' ' || *input == '\t') {
        input++;
    }
    
    // Extract command
    int i = 0;
    while (*input && *input != ' ' && *input != '\t' && *input != '\n') {
        command[i++] = *input++;
    }
    command[i] = '\0';
    
    // Skip whitespace between command and args
    while (*input == ' ' || *input == '\t') {
        input++;
    }
    
    // Extract arguments
    i = 0;
    while (*input && *input != '\n' && i < 899) {
        args[i++] = *input++;
    }
    args[i] = '\0';
    
    // Remove trailing newline from args if present
    if (i > 0 && args[i-1] == '\n') {
        args[i-1] = '\0';
    }
}

void readInputLine(char *buffer, int maxLen) {
    if (fgets(buffer, maxLen, stdin) != NULL) {
        // Remove trailing newline
        int len = strlen(buffer);
        if (len > 0 && buffer[len-1] == '\n') {
            buffer[len-1] = '\0';
        }
    }
}

void showMainMenu() {
    printf("\n=== TAMPILAN UTAMA ===\n");
    printf("Selamat datang, %s!\n", currentUser->username);
    printf("\nPerintah yang tersedia:\n");
    printf("Profile: PROFILE [username]\n");
    printf("Post: POST, VIEW_POST <id>, DELETE_POST <id>\n");
    printf("Subgroddit: CREATE_SUBGRODDIT <name>, VIEW_SUBGRODDIT <name> <mode> <order>\n");
    printf("Komentar: COMMENT <post_id> <comment_id>, DELETE_COMMENT <post_id> <comment_id>\n");
    printf("Vote: UPVOTE_POST <id>, DOWNVOTE_POST <id>, UNDO_VOTE_POST <id>\n");
    printf("      UPVOTE_COMMENT <post_id> <comment_id>, DOWNVOTE_COMMENT <post_id> <comment_id>, UNDO_VOTE_COMMENT <post_id> <comment_id>\n");
    printf("Sosial: FOLLOW <username>, UNFOLLOW <username>, FOLLOWERS <username>, FOLLOWING <username>\n");
    printf("Sistem: SAVE, LOAD, LOGOUT, QUIT\n");
    printf("=====================\n");
}