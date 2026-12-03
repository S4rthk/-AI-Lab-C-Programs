// Roll 9 Q4 — Hospital Robot BFS and DFS

#include <stdio.h>
#define N 7

int g[N][N] = {
        {0, 1, 1, 0, 0, 0, 0},
        {1, 0, 0, 1, 1, 0, 0},
        {1, 0, 0, 1, 0, 0, 0},
        {0, 1, 1, 0, 0, 1, 0},
        {0, 1, 0, 0, 0, 1, 1},
        {0, 0, 0, 1, 1, 0, 1},
        {0, 0, 0, 0, 1, 1, 0}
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
    int n = 0;
    int a[N];
    for (i = 0; i < N; i++)
        p[i] = -1;

    q[r++] = s;
    v[s] = 1;
    while (f < r)
    {
        u = q[f++];
        printf("%d ", u);
        if (u == t)
            break;
        for (i = 0; i < N; i++)
            if (g[u][i] && (!v[i]))
            v[i] = 1, p[i] = u, q[r++] = i;

    }

    printf("\nBFS route: ");
    if (!v[t])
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



int dfs(int u, int t, int v[], int p[], int *count)
{
    int i;
    v[u] = 1;
    (*count)++;
    if (u == t)
        return 1;
    for (i = 0; i < N; i++)
        if (g[u][i] && (!v[i]))
    {
        p[i] = u;
        if (dfs(i, t, v, p, count))
            return 1;
    }

    return 0;
}



int main(void)
{
    int v[N] = {0};
    int p[N];
    int count = 0;
    int i;
    for (i = 0; i < N; i++)
        p[i] = -1;

    printf("BFS visited: ");
    bfs(0, 6);
    dfs(0, 6, v, p, &count);
    printf("DFS visited count: %d\nDFS route: ", count);
    if (v[6])
    {
        int a[N];
        int n = 0;
        for (i = 6; i != (-1); i = p[i])
            a[n++] = i;

        while (n)
            printf("%d ", a[--n]);

    }
    puts("");
}
