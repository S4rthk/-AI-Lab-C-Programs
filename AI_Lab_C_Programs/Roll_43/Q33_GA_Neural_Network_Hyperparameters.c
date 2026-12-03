// Roll 43 Q33 — GA Neural Network Hyperparameters

#include <stdio.h>
#include <stdlib.h>
#define P 30
#define G 100

int pop[P][4];

int np[P][4];

int best[4];

int bf = -99999;

int fit(int *x)
{
    return (((1000 - (abs(x[0] - 3) * 30)) - (abs(x[1] - 64) * 2)) - abs(x[2] - 32)) - (abs(x[3] - 2) * 40);
}



int main(void)
{
    srand(10);
    for (int i = 0; i < P; i++)
    {
        pop[i][0] = 1 + (rand() % 5);
        pop[i][1] = 16 + (rand() % 113);
        pop[i][2] = 16 + (rand() % 113);
        pop[i][3] = 1 + (rand() % 4);
    }

    for (int g = 0; g < G; g++)
    {
        for (int i = 0; i < P; i++)
        {
            int a = rand() % P;
            int b = rand() % P;
            int p = (fit(pop[a]) > fit(pop[b])) ? (a) : (b);
            for (int j = 0; j < 4; j++)
                np[i][j] = pop[p][j];

            if ((rand() % 100) < 60)
            {
                int k = rand() % 4;
                if (k == 0)
                    np[i][k] = 1 + (rand() % 5);
                else
                    if (k == 3)
                    np[i][k] = 1 + (rand() % 4);
                else
                    np[i][k] = 16 + (rand() % 113);
            }
            int f = fit(np[i]);
            if (f > bf)
            {
                bf = f;
                for (int j = 0; j < 4; j++)
                    best[j] = np[i][j];

            }
        }

        for (int i = 0; i < P; i++)
            for (int j = 0; j < 4; j++)
            pop[i][j] = np[i][j];


    }

    printf("Learning rate index %d, hidden layers %d, neurons %d, batch size %d\n", best[0], best[3], best[1], best[2]);
    printf("Demonstration fitness %d\n", bf);
}
