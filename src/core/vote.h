#ifndef VOTE_H
#define VOTE_H

#include "../adt/boolean.h"
#include "stdio.h"
// Target types
#define POST_TYPE 0
#define COMMENT_TYPE 1

// Simple voting functions

// Upvote a target (post or comment)
boolean upvote(char *userId, int targetId, int targetType);

// Downvote a target (post or comment)
boolean downvote(char *userId, int targetId, int targetType);

// Remove vote from a target
boolean unvote(char *userId, int targetId, int targetType);

// Check if user has voted on a target
boolean isVoted(char *userId, int targetId, int targetType);

// Get vote counts for a target
void getVoteCounts(int targetId, int targetType, int *upvotes, int *downvotes);

#endif
