// Roll 37 Q25 — GA Exam Timetable

#include <stdio.h>
#include <stdlib.h>
#define N 10
#define P 40
#define G 200

int conflict[N][N] = {
        {0, 1, 1, 0, 0, 0, 0, 0, 0, 0},
        {1, 0, 0, 1, 0, 0, 0, 0, 0, 0},
        {1, 0, 0, 0, 1, 0, 0, 0, 0, 0},
        {0, 1, 0, 0, 0, 1, 0, 0, 0, 0},
        {0, 0, 1, 0, 0, 0, 1, 0, 0, 0},
        {0, 0, 0, 1, 0, 0, 0, 1, 0, 0},
        {0, 0, 0, 0, 1, 0, 0, 0, 1, 0},
        {0, 0, 0, 0, 0, 1, 0, 0, 0, 1},
        {0, 0, 0, 0, 0, 0, 1, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 1, 0, 0}
};

int pop[P][N];

int np[P][N];

int best[N];

int bf = -9999;

int fit(int *x)
{
    int f = 0;
    for (int i = 0; i < N; i++)
        for (int j = i + 1; j < N; j++)
        if ((x[i] == x[j]) && conflict[i][j])
        f -= 10;


    return f;
}



int main(void)
{
    srand(12);
    for (int i = 0; i < P; i++)
        for (int j = 0; j < N; j++)
        pop[i][j] = rand() % 15;


    for (int g = 0; g < G; g++)
    {
        for (int i = 0; i < P; i++)
        {
            int a = rand() % P;
            int b = rand() % P;
            for (int j = 0; j < N; j++)
                np[i][j] = pop[(fit(pop[a]) > fit(pop[b])) ? (a) : (b)][j];

            if ((rand() % 100) < 80)
            {
                int k = rand() % N;
                np[i][k] = rand() % 15;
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
        printf("Subject %d -> Day %d Slot %d\n", i + 1, (best[i] / 3) + 1, (best[i] % 3) + 1);

    printf("Conflict penalty score %d\n", bf);
}
