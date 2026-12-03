// Roll 44 Q45 — PSO Network Routing

#include <stdio.h>
#include <stdlib.h>
#define P 20
#define N 6
#define I 100

int w[N][N] = {
        {0, 2, 5, 0, 0, 0},
        {2, 0, 1, 4, 0, 0},
        {5, 1, 0, 2, 3, 0},
        {0, 4, 2, 0, 1, 5},
        {0, 0, 3, 1, 0, 2},
        {0, 0, 0, 5, 2, 0}
};

int pos[P];

int vel[P];

int pb[P];

int gb = 0;

int fit(int x)
{
    int node = (x % 4) + 1;
    return w[0][node] + w[node][5];
}



int main(void)
{
    srand(4);
    int pfit[P];
    int gbf = 9999;
    for (int i = 0; i < P; i++)
    {
        pos[i] = rand() % 4;
        vel[i] = 0;
        pb[i] = pos[i];
        pfit[i] = fit(pos[i]);
        if (pfit[i] < gbf)
            gbf = pfit[i], gb = pos[i];
    }

    for (int it = 0; it < I; it++)
        for (int i = 0; i < P; i++)
    {
        vel[i] = (vel[i] + (((rand() % 3) - 1) * (gb - pos[i]))) / 2;
        pos[i] = ((pos[i] + vel[i]) + 4) % 4;
        int f = fit(pos[i]);
        if (f < pfit[i])
            pfit[i] = f, pb[i] = pos[i];
        if (f < gbf)
            gbf = f, gb = pos[i];
    }


    int mid = (gb % 4) + 1;
    printf("Best route: 0 -> %d -> 5\nCost: %d\n", mid, gbf);
}
