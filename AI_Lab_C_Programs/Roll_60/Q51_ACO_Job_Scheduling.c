// Roll 60 Q51 — ACO Job Scheduling

#include <stdio.h>
#include <stdlib.h>
#define N 10
#define A 30
#define I 100

int time[N] = {7, 3, 8, 4, 6, 2, 9, 5, 1, 4};

int best[N];

int bt = 99999;

double ph[N][N];

int main(void)
{
    srand(5);
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
        ph[i][j] = 1;


    for (int it = 0; it < I; it++)
        for (int a = 0; a < A; a++)
    {
        int p[N];
        int used[N] = {0};
        int u = -1;
        int total = 0;
        for (int k = 0; k < N; k++)
        {
            double sum = 0;
            for (int j = 0; j < N; j++)
                if (!used[j])
                sum += ph[k][j] / time[j];

            double x = (((double) rand()) / RAND_MAX) * sum;
            int v = 0;
            for (; v < N; v++)
                if ((!used[v]) && ((x -= ph[k][v] / time[v]) <= 0))
                break;

            if (v == N)
                for (v = 0; v < N; v++)
                if (!used[v])
                break;

            p[k] = v;
            used[v] = 1;
            total += time[v] * (N - k);
            u = v;
        }

        if (total < bt)
        {
            bt = total;
            for (int k = 0; k < N; k++)
                best[k] = p[k];

        }
        for (int k = 0; k < (N - 1); k++)
            ph[p[k]][p[k + 1]] += 1.0 / total;

        for (int i = 0; i < N; i++)
            for (int j = 0; j < N; j++)
            ph[i][j] *= .8;


    }


    printf("Job order: ");
    for (int i = 0; i < N; i++)
        printf("%d ", best[i] + 1);

    printf("\nWeighted completion-time objective %d\n", bt);
}
