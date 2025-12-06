#include "VoteList.h"
#include <stdlib.h>
#include "../utils/string.h"
#include <stdio.h>

VoteList votelist;

void initVoteList(){
    votelist.capacity = 10;
    votelist.count = 0;
    votelist.votes = malloc(votelist.capacity * sizeof(Vote));
}

int findVoteIndex(char *userId, int targetId, int targetType) {
    for (int i = 0; i < votelist.count; i++) {
        if (votelist.votes[i].targetId == targetId && 
            votelist.votes[i].targetType == targetType && 
            str_equal(votelist.votes[i].userId, userId)) {
            return i;
        }
    }
    //return -1 if theres no vote from this user to this target id with this target type
    return -1;
}

boolean addVote(char *userId, int targetId, int targetType, int voteType) {
    if (userId == NULL || (voteType != -1 && voteType != 1) || (targetType != 0 && targetType != 1)) {
        return false;
    }    
    int existingIndex = findVoteIndex(userId, targetId, targetType);
    if (existingIndex != -1) {
        if(votelist.votes[existingIndex].voteType!=voteType){
            votelist.votes[existingIndex].voteType=voteType;
            return -1; //return -1 kalau pilihannya berubah
        }
        return false;
    }    
    if (votelist.count >= votelist.capacity) {
        votelist.capacity = votelist.capacity * 2;
        votelist.votes = realloc(votelist.votes, votelist.capacity * sizeof(Vote));
        if (votelist.votes == NULL) return 0;
    }    
    str_copy(votelist.votes[votelist.count].userId, userId,9);
    votelist.votes[votelist.count].targetId = targetId;
    votelist.votes[votelist.count].targetType = targetType;
    votelist.votes[votelist.count].voteType = voteType;
    votelist.count++;
    
    return true;
}

int removeVote(char *userId, int targetId, int targetType) {
    int index = findVoteIndex(userId, targetId, targetType);
    if (index == -1) return 0;    
    int voteType = votelist.votes[index].voteType;
    for (int i = index; i < votelist.count - 1; i++) {
        votelist.votes[i] = votelist.votes[i + 1];
    }
    
    votelist.count--;
    return voteType;
}

void getVoteCount(int targetId, int targetType, int *upvotes, int *downvotes) {
    *upvotes = 0;
    *downvotes = 0;
    
    for (int i = 0; i < votelist.count; i++) {
        if (votelist.votes[i].targetId == targetId && votelist.votes[i].targetType == targetType) {
            if (votelist.votes[i].voteType == 1) {
                (*upvotes)++;
            } else if (votelist.votes[i].voteType == -1) {
                (*downvotes)++;
            }
        }
    }
}