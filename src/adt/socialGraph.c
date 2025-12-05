#include "socialGraph.h"

void CreateGraph(Graph *G, int nUser)
{
    G->nUser = nUser;
    for (int i = 0; i < nUser; i++)
    {
        G->adj[i] = NULL;
        G->rev[i] = NULL;
    }
}

int *getFollowers(Graph G, int u, int *count)
{
    *count = 0;
    NodeGraphPtr curr = G.rev[u];
    while (curr != NULL)
    {
        (*count)++;
        curr = curr->next;
    }

    int *result = (int *)malloc((*count) * sizeof(int));
    curr = G.rev[u];
    int idx = 0;
    while (curr != NULL)
    {
        result[idx++] = curr->userIndex;
        curr = curr->next;
    }

    return result;
}

int *getFollowing(Graph G, int u, int *count)
{
    *count = 0;
    NodeGraphPtr curr = G.adj[u];
    while (curr != NULL)
    {
        (*count)++;
        curr = curr->next;
    }

    int *result = (int *)malloc((*count) * sizeof(int));

    curr = G.adj[u];
    int idx = 0;
    while (curr != NULL)
    {
        result[idx++] = curr->userIndex;
        curr = curr->next;
    }

    return result;
}

bool isFollowing(Graph G, int u, int v)
{
    NodeGraphPtr curr = G.adj[u];
    while (curr != NULL)
    {
        if (curr->userIndex == v)
        {
            return true;
        }
        curr = curr->next;
    }
    return false;
}

bool areFriends(Graph G, int u, int v)
{
    return isFollowing(G, u, v) && isFollowing(G, v, u);
}

void addFollow(Graph *G, int u, int v)
{
    // Removed validation checks - let social.c handle them
    // Just add the follow relationship
    
    NodeGraphPtr newNode = (NodeGraphPtr)malloc(sizeof(NodeGraph));
    newNode->userIndex = v;
    newNode->next = G->adj[u];
    G->adj[u] = newNode;

    NodeGraphPtr newRevNode = (NodeGraphPtr)malloc(sizeof(NodeGraph));
    newRevNode->userIndex = u;
    newRevNode->next = G->rev[v];
    G->rev[v] = newRevNode;
    
    // No printf here - let social.c handle user messages
}

void unfollow(Graph *G, int u, int v)
{
    // Removed validation checks - let social.c handle them
    
    // Remove from adj[u]
    NodeGraphPtr curr = G->adj[u];
    NodeGraphPtr prev = NULL;

    while (curr != NULL)
    {
        if (curr->userIndex == v)
        {
            if (prev == NULL)
                G->adj[u] = curr->next;
            else
                prev->next = curr->next;

            free(curr);
            break;
        }

        prev = curr;
        curr = curr->next;
    }

    // Remove from rev[v]
    curr = G->rev[v];
    prev = NULL;

    while (curr != NULL)
    {
        if (curr->userIndex == u)
        {
            if (prev == NULL)
                G->rev[v] = curr->next;
            else
                prev->next = curr->next;

            free(curr);
            break;
        }

        prev = curr;
        curr = curr->next;
    }
    
    // No printf here - let social.c handle user messages
}

void printFollowing(Graph G, int u)
{
    NodeGraphPtr curr = G.adj[u];
    if (curr == NULL)
    {
        printf("User %d is not following anyone\n", u);
        return;
    }
    else
    {
        printf("User %d is following: ", u);
        while (curr != NULL)
        {
            printf("%d ", curr->userIndex);
            curr = curr->next;
        }
        printf("\n");
    }
}

void printFollowers(Graph G, int u)
{
    NodeGraphPtr curr = G.rev[u];
    if (curr == NULL)
    {
        printf("User %d has no followers\n", u);
        return;
    }
    else
    {
        printf("User %d is followed by: ", u);
        while (curr != NULL)
        {
            printf("%d ", curr->userIndex);
            curr = curr->next;
        }
        printf("\n");
    }
}

void BFS(Graph G, int start)
{
    bool visited[MAX_USER] = {false};
    int queue[MAX_USER];
    int head = 0, tail = 0;

    printf("Friends-based BFS from %d: ", start);

    visited[start] = true;
    queue[tail++] = start;

    while (head < tail) {
        int u = queue[head++];
        printf("%d ", u);
        for (int v = 0; v < G.nUser; v++) {
            if (areFriends(G, u, v) && !visited[v]) {
                visited[v] = true;
                queue[tail++] = v;
            }
        }
    }
    printf("\n");
}

//recommmendationnya masih ngaco jadi msih dibenerin