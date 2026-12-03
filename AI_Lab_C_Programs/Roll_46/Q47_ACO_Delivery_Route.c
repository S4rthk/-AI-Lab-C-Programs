// Roll 46 Q47 — ACO Delivery Route

#include <stdio.h>
#include <stdlib.h>
#define N 11
#define A 30
#define I 100

int d[N][N];

int best[N];

int bd = 99999;

double ph[N][N];

int main(void)
{
    srand(1);
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
        d[i][j] = (i == j) ? (0) : (1 + (((i * 7) + (j * 11)) % 30)), ph[i][j] = 1;


    for (int it = 0; it < I; it++)
    {
        for (int ant = 0; ant < A; ant++)
        {
            int path[N];
            int used[N] = {0};
            int u = 0;
            int total = 0;
            path[0] = 0;
            used[0] = 1;
            for (int k = 1; k < N; k++)
            {
                double sum = 0;
                for (int v = 1; v < N; v++)
                    if (!used[v])
                    sum += ph[u][v] / d[u][v];

                double x = (((double) rand()) / RAND_MAX) * sum;
                int v = 1;
                for (; v < N; v++)
                    if ((!used[v]) && ((x -= ph[u][v] / d[u][v]) <= 0))
                    break;

                if (v == N)
                    for (v = 1; v < N; v++)
                    if (!used[v])
                    break;

                path[k] = v;
                used[v] = 1;
                total += d[u][v];
                u = v;
            }

            total += d[u][0];
            if (total < bd)
            {
                bd = total;
                for (int k = 0; k < N; k++)
                    best[k] = path[k];

            }
        }

        for (int i = 0; i < N; i++)
            for (int j = 0; j < N; j++)
            ph[i][j] *= .8;


        for (int i = 0; i < (N - 1); i++)
            ph[best[i]][best[i + 1]] += 1.0 / bd;

        ph[best[N - 1]][0] += 1.0 / bd;
    }

    printf("Route: ");
    for (int i = 0; i < N; i++)
        printf("%d ", best[i]);

    printf("0\nDistance %d\n", bd);
}
