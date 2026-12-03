// Roll 16 Q21 — CSP Student Project Groups

#include <stdio.h>
#define P 3
#define S 8

int size[P] = {3, 3, 2};

int skill[S] = {1, 2, 3, 1, 2, 3, 1, 2};

int need[P] = {1, 2, 3};

int group[P][S];

int used[S] = {0};

int has(int p, int n)
{
    for (int i = 0; i < n; i++)
        if (skill[group[p][i]] == need[p])
        return 1;

    return 0;
}



int solve(int p, int k)
{
    if (p == P)
        return 1;
    if (k == size[p])
        return has(p, k) && solve(p + 1, 0);
    for (int s = 0; s < S; s++)
        if (!used[s])
    {
        used[s] = 1;
        group[p][k] = s;
        if (solve(p, k + 1))
            return 1;
        used[s] = 0;
    }

    return 0;
}



int main(void)
{
    if (!solve(0, 0))
    {
        puts("No solution");
        return 0;
    }
    for (int p = 0; p < P; p++)
    {
        printf("Project %d (skill %d): ", p + 1, need[p]);
        for (int k = 0; k < size[p]; k++)
            printf("Student%d ", group[p][k] + 1);

        puts("");
    }

}
