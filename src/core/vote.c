#include "vote.h"
#include "../adt/VoteList.h"

boolean upvote(char *userId, int targetId, int targetType) {
    if (userId == NULL || (targetType != POST_TYPE && targetType != COMMENT_TYPE)) return false;
    return addVote(userId, targetId, targetType, 1);
}

boolean downvote(char *userId, int targetId, int targetType) {
    if (userId == NULL || (targetType != POST_TYPE && targetType != COMMENT_TYPE)) return false;
    return addVote(userId, targetId, targetType, -1);
}

boolean unvote(char *userId, int targetId, int targetType) {
    if (userId == NULL || (targetType != POST_TYPE && targetType != COMMENT_TYPE)) return false;
    return removeVote(userId, targetId, targetType);
}

boolean isVoted(char *userId, int targetId, int targetType) {
    if (userId == NULL || (targetType != POST_TYPE && targetType != COMMENT_TYPE)) return false;
    int vote = getUserVote(userId, targetId, targetType);
    return (vote != -1);
}

void getVoteCounts(int targetId, int targetType, int *upvotes, int *downvotes) {
    if (upvotes == NULL || downvotes == NULL) return;
    getVoteCount(targetId, targetType, upvotes, downvotes);
}