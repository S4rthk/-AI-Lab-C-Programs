// Roll 42 Q32 — GA Feature Selection

#include <stdio.h>
#include <stdlib.h>
#define N 20
#define P 30
#define G 150

int pop[P][N];

int np[P][N];

int best[N];

int bf = -9999;

int fit(int *x)
{
    int count = 0;
    for (int i = 0; i < N; i++)
        count += x[i];

    return (100 - (count * 2)) + ((count >= 5) ? (20) : (0));
}



int main(void)
{
    srand(8);
    for (int i = 0; i < P; i++)
        for (int j = 0; j < N; j++)
        pop[i][j] = rand() % 2;


    for (int g = 0; g < G; g++)
    {
        for (int i = 0; i < P; i++)
        {
            int a = rand() % P;
            int b = rand() % P;
            int p = (fit(pop[a]) > fit(pop[b])) ? (a) : (b);
            for (int j = 0; j < N; j++)
                np[i][j] = pop[p][j];

            if ((rand() % 100) < 70)
            {
                int k = rand() % N;
                np[i][k] = 1 - np[i][k];
            }
            int f = fit(np[i]);
            if (f > bf)
            {
                bf = f;
                for (int j = 0; j < N; j++)
                    best[j] = np[i][j];

            }
        }

        for (int i = 0; i < P; i++)
            for (int j = 0; j < N; j++)
            pop[i][j] = np[i][j];


    }

    printf("Selected features: ");
    int n = 0;
    for (int i = 0; i < N; i++)
        if (best[i])
        printf("%d ", i + 1), n++;

    printf("\nSelected count %d, demonstration fitness %d\n", n, bf);
}
