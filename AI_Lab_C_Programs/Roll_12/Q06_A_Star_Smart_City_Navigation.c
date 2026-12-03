// Roll 12 Q6 — A* Smart City Navigation

#include <stdio.h>
#include <limits.h>
#define N 6

int w[N][N] = {
        {0, 4, 3, 0, 0, 0},
        {4, 0, 2, 5, 0, 0},
        {3, 2, 0, 3, 6, 0},
        {0, 5, 3, 0, 2, 4},
        {0, 0, 6, 2, 0, 3},
        {0, 0, 0, 4, 3, 0}
};

int h[N] = {7, 5, 6, 3, 2, 0};

int main(void)
{
    int g[N];
    int p[N];
    int o[N] = {0};
    int c[N] = {0};
    int i;
    int u;
    int v;
    for (i = 0; i < N; i++)
        g[i] = INT_MAX, p[i] = -1;

    g[0] = 0;
    o[0] = 1;
    while (1)
    {
        u = -1;
        for (i = 0; i < N; i++)
            if (o[i] && ((u < 0) || ((g[i] + h[i]) < (g[u] + h[u]))))
            u = i;

        if (u < 0)
            break;
        o[u] = 0;
        c[u] = 1;
        printf("\nSelected %d Open:", u);
        for (i = 0; i < N; i++)
            if (o[i])
            printf(" %d(%d)", i, g[i] + h[i]);

        printf(" Closed:");
        for (i = 0; i < N; i++)
            if (c[i])
            printf(" %d", i);

        if (u == 5)
            break;
        for (v = 0; v < N; v++)
            if ((w[u][v] && (!c[v])) && ((g[u] + w[u][v]) < g[v]))
            g[v] = g[u] + w[u][v], p[v] = u, o[v] = 1;

    }

    if (g[5] == INT_MAX)
    {
        puts("\nNo route");
        return 0;
    }
    int a[N];
    int n = 0;
    for (u = 5; u != (-1); u = p[u])
        a[n++] = u;

    printf("\nRoute: ");
    while (n)
        printf("%d ", a[--n]);

    printf("\nDistance: %d\n", g[5]);
}
