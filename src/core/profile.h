#ifndef CORE_PROFILE_H
#define CORE_PROFILE_H

#include "user.h"

/*
 * Menampilkan profil pengguna targetUsername
 * viewerUsername = username user yang sedang login (currentUser)
 * Data lain (post, comment, followers, following) untuk sementara masih 0 / TODO.
 */
void ShowUserProfile(UserList *users,
                     const char *viewerUsername,
                     const char *targetUsername);

// Handle profile command                     
void HandleProfileCommand(const char *targetUsername);

#endif
