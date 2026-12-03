// Roll 59 Q50 — ACO Tourist Route

#include <stdio.h>
#include <stdlib.h>
#define N 9
#define A 30
#define I 100

int d[N][N];

int best[N];

int bd = 99999;

double ph[N][N];

int main(void)
{
    srand(4);
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
        d[i][j] = (i == j) ? (0) : (1 + (((i * 5) + (j * 9)) % 25)), ph[i][j] = 1;


    for (int it = 0; it < I; it++)
        for (int a = 0; a < A; a++)
    {
        int p[N];
        int used[N] = {0};
        int u = 0;
        int c = 0;
        p[0] = 0;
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

            p[k] = v;
            used[v] = 1;
            c += d[u][v];
            u = v;
        }

        c += d[u][0];
        if (c < bd)
        {
            bd = c;
            for (int k = 0; k < N; k++)
                best[k] = p[k];

        }
        for (int k = 0; k < (N - 1); k++)
            ph[p[k]][p[k + 1]] += 1.0 / c;

        ph[p[N - 1]][0] += 1.0 / c;
        for (int i = 0; i < N; i++)
            for (int j = 0; j < N; j++)
            ph[i][j] *= .99;


    }


    printf("Hotel ");
    for (int i = 0; i < N; i++)
        printf("%d ", best[i]);

    printf("Hotel\nDistance %d\n", bd);
}
