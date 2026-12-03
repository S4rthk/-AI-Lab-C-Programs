// Roll 8 Q3 — Campus Evacuation BFS and DFS

#include <stdio.h>
#define N 6

int g[N][N] = {
        {0, 1, 1, 0, 0, 0},
        {1, 0, 0, 1, 1, 0},
        {1, 0, 0, 0, 1, 0},
        {0, 1, 0, 0, 0, 1},
        {0, 1, 1, 0, 0, 1},
        {0, 0, 0, 1, 1, 0}
};

void bfs(int s, int t)
{
    int q[20];
    int p[N];
    int seen[N] = {0};
    int f = 0;
    int r = 0;
    int i;
    int u;
    for (i = 0; i < N; i++)
        p[i] = -1;

    q[r++] = s;
    seen[s] = 1;
    printf("BFS visit: ");
    while (f < r)
    {
        u = q[f++];
        printf("%d ", u);
        if (u == t)
            break;
        for (i = 0; i < N; i++)
            if (g[u][i] && (!seen[i]))
            seen[i] = 1, p[i] = u, q[r++] = i;

    }

    printf("\nBFS route: ");
    int a[N];
    int n = 0;
    if (!seen[t])
    {
        puts("none");
        return;
    }
    for (u = t; u != (-1); u = p[u])
        a[n++] = u;

    while (n)
        printf("%d ", a[--n]);

    puts("");
}



int dfs(int u, int t, int seen[], int p[])
{
    int i;
    seen[u] = 1;
    if (u == t)
        return 1;
    for (i = 0; i < N; i++)
        if (g[u][i] && (!seen[i]))
    {
        p[i] = u;
        if (dfs(i, t, seen, p))
            return 1;
    }

    return 0;
}



int main(void)
{
    int seen[N] = {0};
    int p[N];
    int i;
    for (i = 0; i < N; i++)
        p[i] = -1;

    bfs(0, 5);
    dfs(0, 5, seen, p);
    printf("DFS visited: ");
    for (i = 0; i < N; i++)
        if (seen[i])
        printf("%d ", i);

    printf("\nDFS route: ");
    if (seen[5])
    {
        int a[N];
        int n = 0;
        for (i = 5; i != (-1); i = p[i])
            a[n++] = i;

        while (n)
            printf("%d ", a[--n]);

    }
    puts("");
}
