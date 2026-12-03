// Roll 10 Q5 — Water Network BFS and DFS

#include <stdio.h>
#define N 7

int g[N][N] = {
        {0, 1, 1, 0, 0, 0, 0},
        {1, 0, 0, 1, 0, 0, 0},
        {1, 0, 0, 1, 1, 0, 0},
        {0, 1, 1, 0, 0, 1, 0},
        {0, 0, 1, 0, 0, 0, 0},
        {0, 0, 0, 1, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0}
};

void bfs(int s, int t)
{
    int q[20];
    int p[N];
    int v[N] = {0};
    int f = 0;
    int r = 0;
    int u;
    int i;
    int a[N];
    int n = 0;
    for (i = 0; i < N; i++)
        p[i] = -1;

    q[r++] = s;
    v[s] = 1;
    while (f < r)
    {
        u = q[f++];
        printf("%d ", u);
        for (i = 0; i < N; i++)
            if (g[u][i] && (!v[i]))
            v[i] = 1, p[i] = u, q[r++] = i;

    }

    printf("\nReachable target %d: %s\nPath: ", t, (v[t]) ? ("Yes") : ("No"));
    if (v[t])
    {
        for (u = t; u != (-1); u = p[u])
            a[n++] = u;

        while (n)
            printf("%d ", a[--n]);

    }
    puts("");
}



void dfs(int u, int v[])
{
    int i;
    v[u] = 1;
    for (i = 0; i < N; i++)
        if (g[u][i] && (!v[i]))
        dfs(i, v);

}



int main(void)
{
    int v[N] = {0};
    int i;
    printf("BFS visit: ");
    bfs(0, 5);
    dfs(0, v);
    printf("DFS reachable: ");
    for (i = 0; i < N; i++)
        if (v[i])
        printf("%d ", i);

    printf("\nUnreachable junctions: ");
    for (i = 0; i < N; i++)
        if (!v[i])
        printf("%d ", i);

    puts("");
}
