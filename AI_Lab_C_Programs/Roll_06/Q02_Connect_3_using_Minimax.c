// Roll 6 Q2 — Connect-3 using Minimax

#include <stdio.h>
#define N 4

char b[N][N] = {
        {'X', 'O', 'X', ' '},
        {'O', 'X', ' ', ' '},
        {' ', 'O', ' ', ' '},
        {' ', ' ', ' ', ' '}
};

int win(char p)
{
    int d[4][2] = {
        {0, 1},
        {1, 0},
        {1, 1},
        {1, -1}
};
    for (int r = 0; r < N; r++)
        for (int c = 0; c < N; c++)
        for (int k = 0; k < 4; k++)
    {
        int r2 = r + (2 * d[k][0]);
        int c2 = c + (2 * d[k][1]);
        if ((((r2 < 0) || (r2 >= N)) || (c2 < 0)) || (c2 >= N))
            continue;
        if (((b[r][c] == p) && (b[r + d[k][0]][c + d[k][1]] == p)) && (b[r2][c2] == p))
            return 1;
    }



    return 0;
}



int full(void)
{
    for (int c = 0; c < N; c++)
        if (b[0][c] == ' ')
        return 0;

    return 1;
}



int score(int depth)
{
    if (win('X'))
        return 100 + depth;
    if (win('O'))
        return (-100) - depth;
    return 0;
}



int mm(int depth, int maxp)
{
    if (((win('X') || win('O')) || full()) || (depth == 5))
        return score(depth);
    int best = (maxp) ? (-10000) : (10000);
    int played = 0;
    for (int c = 0; c < N; c++)
        if (b[0][c] == ' ')
    {
        int r = N - 1;
        while (b[r][c] != ' ')
            r--;

        b[r][c] = (maxp) ? ('X') : ('O');
        played = 1;
        int val = mm(depth + 1, !maxp);
        b[r][c] = ' ';
        if (maxp && (val > best))
            best = val;
        if ((!maxp) && (val < best))
            best = val;
    }

    return (played) ? (best) : (0);
}



int main(void)
{
    int c;
    int r;
    int best = -10000;
    int move = -1;
    for (c = 0; c < N; c++)
        if (b[0][c] == ' ')
    {
        r = N - 1;
        while (b[r][c] != ' ')
            r--;

        b[r][c] = 'X';
        int v = mm(1, 0);
        b[r][c] = ' ';
        if (v > best)
            best = v, move = c;
    }

    if (move >= 0)
    {
        r = N - 1;
        while (b[r][move] != ' ')
            r--;

        b[r][move] = 'X';
    }
    for (r = 0; r < N; r++)
    {
        for (c = 0; c < N; c++)
            printf("%c ", b[r][c]);

        puts("");
    }

    printf("AI chooses column %d\n", move + 1);
}
