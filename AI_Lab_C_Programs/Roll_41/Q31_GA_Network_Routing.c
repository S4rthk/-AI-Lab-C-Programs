// Roll 41 Q31 — GA Network Routing

#include <stdio.h>
#include <stdlib.h>
#define N 10
#define P 40
#define G 200

int w[N][N];

int pop[P][N];

int np[P][N];

int best[N];

int bc = 99999;

int cost(int *x)
{
    int s = 0;
    for (int i = 0; i < (N - 1); i++)
        s += w[x[i]][x[i + 1]];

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



int main(void)
{
    srand(7);
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
        w[i][j] = (i == j) ? (0) : (1 + (((i * 9) + (j * 5)) % 20));


    for (int i = 0; i < P; i++)
        init(pop[i]);

    for (int g = 0; g < G; g++)
    {
        for (int i = 0; i < P; i++)
        {
            int a = rand() % P;
            int b = rand() % P;
            int p = (cost(pop[a]) < cost(pop[b])) ? (a) : (b);
            for (int j = 0; j < N; j++)
                np[i][j] = pop[p][j];

            if ((rand() % 100) < 40)
            {
                int x = rand() % N;
                int y = rand() % N;
                int t = np[i][x];
                np[i][x] = np[i][y];
                np[i][y] = t;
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


    }

    printf("Candidate route: ");
    for (int i = 0; i < N; i++)
        printf("%d ", best[i]);

    printf("\nCost %d\n", bc);
}
