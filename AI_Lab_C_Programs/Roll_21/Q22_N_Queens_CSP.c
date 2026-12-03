// Roll 21 Q22 — N-Queens CSP

#include <stdio.h>
#include <stdlib.h>
#define N 8

int q[N];

int solutions = 0;

int safe(int r, int c)
{
    for (int i = 0; i < r; i++)
        if ((q[i] == c) || (abs(q[i] - c) == abs(i - r)))
        return 0;

    return 1;
}



int solve(int r)
{
    if (r == N)
    {
        solutions++;
        printf("Solution %d\n", solutions);
        for (int i = 0; i < N; i++)
        {
            for (int j = 0; j < N; j++)
                printf("%c ", (q[i] == j) ? ('Q') : ('.'));

            puts("");
        }

        return 1;
    }
    for (int c = 0; c < N; c++)
        if (safe(r, c))
    {
        q[r] = c;
        if (solve(r + 1))
            return 1;
    }

    return 0;
}



int main(void)
{
    if (!solve(0))
        puts("No solution");
}
