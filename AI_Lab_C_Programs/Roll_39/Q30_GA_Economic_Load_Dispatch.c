// Roll 39 Q30 — GA Economic Load Dispatch

#include <stdio.h>
#include <stdlib.h>
#define N 5
#define P 40
#define G 200

int lo[N] = {10, 20, 15, 10, 10};

int hi[N] = {80, 70, 60, 50, 40};

int cost[N] = {5, 4, 6, 3, 7};

int pop[P][N];

int np[P][N];

int best[N];

int bc = 999999;

int fit(int *x)
{
    int sum = 0;
    int c = 0;
    for (int i = 0; i < N; i++)
        sum += x[i], c += x[i] * cost[i];

    return c + (abs(150 - sum) * 1000);
}



int main(void)
{
    srand(6);
    for (int i = 0; i < P; i++)
        for (int j = 0; j < N; j++)
        pop[i][j] = lo[j] + (rand() % ((hi[j] - lo[j]) + 1));


    for (int g = 0; g < G; g++)
    {
        for (int i = 0; i < P; i++)
        {
            int a = rand() % P;
            int b = rand() % P;
            int p = (fit(pop[a]) < fit(pop[b])) ? (a) : (b);
            for (int j = 0; j < N; j++)
                np[i][j] = pop[p][j];

            if ((rand() % 100) < 60)
            {
                int k = rand() % N;
                np[i][k] = lo[k] + (rand() % ((hi[k] - lo[k]) + 1));
            }
            int f = fit(np[i]);
            if (f < bc)
            {
                bc = f;
                for (int j = 0; j < N; j++)
                    best[j] = np[i][j];

            }
        }

        for (int i = 0; i < P; i++)
            for (int j = 0; j < N; j++)
            pop[i][j] = np[i][j];


    }

    int total = 0;
    for (int i = 0; i < N; i++)
        printf("Generator %d output %d\n", i + 1, best[i]), total += best[i];

    printf("Total generation %d, cost+penalty %d\n", total, bc);
}
