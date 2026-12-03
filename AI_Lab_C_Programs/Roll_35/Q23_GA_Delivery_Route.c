// Roll 35 Q23 — GA Delivery Route

#include <stdio.h>
#include <stdlib.h>
#define N 10
#define P 30
#define G 150

int d[N + 1][N + 1];

int pop[P][N];

int np[P][N];

int best[N];

int bc = 99999;

int cost(int *a)
{
    int s = d[0][a[0]];
    for (int i = 0; i < (N - 1); i++)
        s += d[a[i]][a[i + 1]];

    return s + d[a[N - 1]][0];
}



void init(int *a)
{
    for (int i = 0; i < N; i++)
        a[i] = i + 1;

    for (int i = N - 1; i; i--)
    {
        int j = rand() % (i + 1);
        int t = a[i];
        a[i] = a[j];
        a[j] = t;
    }

}



int sel(void)
{
    int a = rand() % P;
    int b = rand() % P;
    return (cost(pop[a]) < cost(pop[b])) ? (a) : (b);
}



void cross(int *a, int *b, int *c)
{
    int l = rand() % N;
    int r = rand() % N;
    if (l > r)
    {
        int t = l;
        l = r;
        r = t;
    }
    int used[N + 1] = {0};
    for (int i = l; i <= r; i++)
        c[i] = a[i], used[a[i]] = 1;

    int k = (r + 1) % N;
    for (int i = 0; i < N; i++)
    {
        int x = b[((r + 1) + i) % N];
        if (!used[x])
            c[k] = x, k = (k + 1) % N;
    }

}



int main(void)
{
    srand(3);
    for (int i = 0; i <= N; i++)
        for (int j = 0; j <= N; j++)
        d[i][j] = (i == j) ? (0) : (1 + (((i * 13) + (j * 7)) % 25));


    for (int i = 0; i < P; i++)
        init(pop[i]);

    for (int g = 0; g < G; g++)
    {
        for (int i = 0; i < P; i++)
        {
            cross(pop[sel()], pop[sel()], np[i]);
            if ((rand() % 100) < 15)
            {
                int a = rand() % N;
                int b = rand() % N;
                int t = np[i][a];
                np[i][a] = np[i][b];
                np[i][b] = t;
            }
            int c = cost(np[i]);
            if (c < bc)
            {
                bc = c;
                for (int j = 0; j < N; j++)
                    best[j] = np[i][j];

            }
        }

        for (int i = 0; i < P; i++)
            for (int j = 0; j < N; j++)
            pop[i][j] = np[i][j];


        if ((g % 30) == 0)
            printf("Gen %d best %d\n", g, bc);
    }

    printf("Route 0 ");
    for (int i = 0; i < N; i++)
        printf("%d ", best[i]);

    printf("0\nDistance %d\n", bc);
}
