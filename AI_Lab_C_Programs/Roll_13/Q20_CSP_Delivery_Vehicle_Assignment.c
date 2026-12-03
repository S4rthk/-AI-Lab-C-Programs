// Roll 13 Q20 — CSP Delivery Vehicle Assignment

#include <stdio.h>
#define L 10
#define V 5

int demand[L] = {2, 3, 1, 2, 4, 2, 1, 3, 2, 1};

int cap[V] = {6, 7, 5, 8, 6};

int slot[L] = {1, 2, 1, 3, 2, 1, 3, 2, 1, 3};

int allowed[V][3] = {
        {1, 1, 0},
        {1, 1, 1},
        {1, 0, 1},
        {1, 1, 1},
        {0, 1, 1}
};

int load[V] = {0};

int assign[L];

int solve(int i)
{
    if (i == L)
        return 1;
    for (int v = 0; v < V; v++)
        if (((load[v] + demand[i]) <= cap[v]) && allowed[v][slot[i] - 1])
    {
        assign[i] = v;
        load[v] += demand[i];
        if (solve(i + 1))
            return 1;
        load[v] -= demand[i];
    }

    return 0;
}



int main(void)
{
    if (!solve(0))
    {
        puts("No feasible assignment");
        return 0;
    }
    for (int i = 0; i < L; i++)
        printf("Location %d -> Vehicle %d, demand %d, slot %d\n", i + 1, assign[i] + 1, demand[i], slot[i]);

    for (int v = 0; v < V; v++)
        printf("Vehicle %d load %d/%d\n", v + 1, load[v], cap[v]);

}
