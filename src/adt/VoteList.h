#ifndef VOTE_TRACKER_H
#define VOTE_TRACKER_H

#include "boolean.h"

// Simple vote record
typedef struct {
    char userId[50];
    int targetId;
    int targetType; // 0 = post, 1 = comment
    int voteType; // 1 = upvote, -1 = downvote
} Vote;

typedef struct {
    Vote *votes;
    int count;
    int capacity;
} VoteList;

// Global vote tracker instance
extern VoteList votelist;


// Initialize global vote tracker
void initVoteList();

// Add or update vote
boolean addVote(char *username, int targetId, int targetType, int voteType);

// Remove user's vote on target
boolean removeVote(char *username, int targetId, int targetType);

// Count total votes for a target
void getVoteCount(int targetId, int targetType, int *upvotes, int *downvotes);


#endif