// Roll 38 Q29 — GA Traffic Signal Timing

#include <stdio.h>
#include <stdlib.h>
#define N 4
#define P 30
#define G 100

int traffic[N] = {80, 55, 95, 65};

int pop[P][N];

int np[P][N];

int best[N];

int bf = -999999;

int fit(int *x)
{
    int wait = 0;
    for (int i = 0; i < N; i++)
        wait += traffic[i] * (100 - x[i]);

    return -wait;
}



int main(void)
{
    srand(5);
    for (int i = 0; i < P; i++)
        for (int j = 0; j < N; j++)
        pop[i][j] = 20 + (rand() % 61);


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
                np[i][k] = 20 + (rand() % 61);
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

    for (int i = 0; i < N; i++)
        printf("Signal %d green duration %d sec\n", i + 1, best[i]);

    printf("Estimated waiting objective %d\n", bf);
}
