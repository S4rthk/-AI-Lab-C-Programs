// Roll 47 Q48 — ACO Ambulance Route

#include <stdio.h>
#include <stdlib.h>
#define N 6
#define A 30
#define I 100

int w[N][N] = {
        {0, 3, 2, 0, 0, 0},
        {3, 0, 1, 4, 0, 0},
        {2, 1, 0, 2, 5, 0},
        {0, 4, 2, 0, 1, 3},
        {0, 0, 5, 1, 0, 2},
        {0, 0, 0, 3, 2, 0}
};

double ph[N][N];

int main(void)
{
    srand(2);
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
        ph[i][j] = 1;


    int best[N];
    int bd = 99999;
    for (int it = 0; it < I; it++)
        for (int a = 0; a < A; a++)
    {
        int path[N];
        int seen[N] = {0};
        int u = 0;
        int total = 0;
        int n = 1;
        path[0] = 0;
        seen[0] = 1;
        while ((u != 5) && (n < N))
        {
            double sum = 0;
            for (int v = 0; v < N; v++)
                if (w[u][v] && (!seen[v]))
                sum += ph[u][v] / w[u][v];

            if (!sum)
                break;
            double x = (((double) rand()) / RAND_MAX) * sum;
            int v = 0;
            for (; v < N; v++)
                if ((w[u][v] && (!seen[v])) && ((x -= ph[u][v] / w[u][v]) <= 0))
                break;

            if (v == N)
                break;
            total += w[u][v];
            u = v;
            seen[u] = 1;
            path[n++] = u;
        }

        if (u == 5)
        {
            if (total < bd)
            {
                bd = total;
                for (int k = 0; k < n; k++)
                    best[k] = path[k];

            }
            for (int k = 0; k < (n - 1); k++)
                ph[path[k]][path[k + 1]] += 1.0 / total;

        }
    }


    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
        ph[i][j] *= .8;


    printf("Best route: ");
    for (int i = 0; (i < N) && best[i]; i++)
        printf("%d ", best[i]);

    printf("5\nTime %d\n", bd);
}
