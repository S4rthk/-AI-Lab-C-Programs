// Roll 36 Q24 — GA Employee-Task Assignment

#include <stdio.h>
#include <stdlib.h>
#define N 8
#define P 30
#define G 150

int a[N][N] = {
        {9, 6, 7, 5, 8, 6, 7, 5},
        {6, 9, 5, 8, 6, 7, 5, 8},
        {7, 5, 9, 6, 7, 8, 6, 5},
        {5, 8, 6, 9, 5, 7, 8, 6},
        {8, 6, 7, 5, 9, 6, 5, 7},
        {6, 7, 8, 7, 6, 9, 5, 8},
        {7, 5, 6, 8, 5, 6, 9, 7},
        {5, 8, 5, 6, 7, 8, 6, 9}
};

int pop[P][N];

int np[P][N];

int best[N];

int bs = 0;

int fit(int *x)
{
    int s = 0;
    for (int i = 0; i < N; i++)
        s += a[x[i]][i];

    return s;
}



void init(int *x)
{
    for (int i = 0; i < N; i++)
        x[i] = i;

    for (int i = N - 1; i; i--)
    {
        int j = rand() % (i + 1);
        int t = x[i];
        x[i] = x[j];
        x[j] = t;
    }

}



int sel(void)
{
    int x = rand() % P;
    int y = rand() % P;
    return (fit(pop[x]) > fit(pop[y])) ? (x) : (y);
}



void cross(int *x, int *y, int *z)
{
    int l = rand() % N;
    int r = rand() % N;
    if (l > r)
    {
        int t = l;
        l = r;
        r = t;
    }
    int u[N] = {0};
    for (int i = l; i <= r; i++)
        z[i] = x[i], u[x[i]] = 1;

    int k = (r + 1) % N;
    for (int i = 0; i < N; i++)
    {
        int v = y[((r + 1) + i) % N];
        if (!u[v])
            z[k] = v, k = (k + 1) % N;
    }

}



int main(void)
{
    srand(9);
    for (int i = 0; i < P; i++)
        init(pop[i]);

    for (int g = 0; g < G; g++)
    {
        for (int i = 0; i < P; i++)
        {
            cross(pop[sel()], pop[sel()], np[i]);
            if ((rand() % 100) < 15)
            {
                int x = rand() % N;
                int y = rand() % N;
                int t = np[i][x];
                np[i][x] = np[i][y];
                np[i][y] = t;
            }
            int f = fit(np[i]);
            if (f > bs)
            {
                bs = f;
                for (int j = 0; j < N; j++)
                    best[j] = np[i][j];

            }
        }

        for (int i = 0; i < P; i++)
            for (int j = 0; j < N; j++)
            pop[i][j] = np[i][j];


    }

    for (int t = 0; t < N; t++)
        printf("Task %d -> Employee %d, score %d\n", t + 1, best[t] + 1, a[best[t]][t]);

    printf("Maximum productivity %d\n", bs);
}
