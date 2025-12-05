#ifndef CORE_SOCIAL_H
#define CORE_SOCIAL_H

#include "adt/socialGraph.h"
#include "core/user.h"

extern Graph socialGraph;

// Inisialisasi social graph dengan kapasitas maxUsers
void InitSocialGraph(int maxUsers);

int getUserIndexByUsername(const char *username);

int getUserIndexById(const char *userId);

const char *getUsernameByIndex(int index);


// Operasi follow, return true jika berhasil, false jika tidak
boolean FollowUser(const char *followerUsername, const char *targetUsername, char *errorMsg, int errorSize);

// Operasi unfollow, return true jika berhasil, false jika tidak
boolean UnfollowUser(const char *followerUsername, const char *targetUsername, char *errorMsg, int errorSize);

// Menampilkan daftar followers dari user dengan username tertentu
void ShowFollowers(const char *username);

// Menampilkan daftar following dari user dengan username tertentu
void ShowFollowing(const char *username);

// Getter jumlah followers dari user dengan username tertentu
// Dipanggil saat menampilkan jumlah follower di profile
int GetFollowersCount(const char *username);

// Getter jumlah following dari user dengan username tertentu
// Dipanggil saat menampilkan jumlah following di profile
int GetFollowingCount(const char *username);

// Cek apakah follower mengikuti target
boolean IsUserFollowing (const char * follower, const char *target);

// Handler untuk command "FOLLOW <username>"
void HandleFollowCommand(const char *targetUsername);

// Handler untuk command "UNFOLLOW <username>"
void HandleUnfollowCommand(const char *targetUsername);


// Handler untuk command "FOLLOWERS <username>"
void HandleFollowersCommand(const char *targetUsername);


// Handler untuk command "FOLLOWING <username>"
void HandleFollowingCommand(const char *targetUsername);

#endif