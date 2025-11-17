#ifndef SOCIAL_GRAPH_H
#define SOCIAL_GRAPH_H

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_USER 1000

/* Node linked list untuk adjacency list */
typedef struct NodeGraph *NodeGraphPtr;
typedef struct NodeGraph {
    int userIndex;
    NodeGraphPtr next;
} NodeGraph;

/* Graph dengan representasi adjacency list */
typedef struct {
    NodeGraphPtr adj[MAX_USER];
    NodeGraphPtr rev[MAX_USER];
    int nUser;
} Graph;

/* Rekomendasi user*/
typedef struct {
    int userIndex;
    int mutualCount;
} Recommendation;

/* Primitif */
/*

*/
void CreateGraph(Graph *G, int nUser);

/*

*/
int* getFollowers(Graph G, int u, int *count);

/*

*/
int* getFollowing(Graph G, int u, int *count);

/*

*/
bool isFollowing(Graph G, int u, int v);

/*

*/
bool areFriends(Graph G, int u, int v);

/*

*/
void addFollow(Graph *G, int u, int v);

/*

*/
void unfollow(Graph *G, int u, int v);

/*

*/
void printFollowing(Graph G, int u);

/*

*/
void printFollowers(Graph G, int u);

/* BFS & Friend Recommendation*/
/*

*/
void BFS(Graph G, int start);

/*

*/
int countMutualConnections(Graph G, int u, int v);

/*

*/
void friendRecommendation(Graph G, int current);

#endif