// Roll 45 Q46 — PSO Image Segmentation (Otsu)

#include <stdio.h>
#include <stdlib.h>
#define W 5
#define H 5
#define P 20
#define I 100

int img[H][W] = {
        {20, 30, 40, 200, 220},
        {25, 35, 50, 210, 230},
        {30, 40, 60, 220, 240},
        {10, 20, 30, 190, 210},
        {15, 25, 35, 200, 225}
};

int hist[256];

int pos[P];

int vel[P];

int pb[P];

int gb;

double fit(int t)
{
    double n = H * W;
    double wb = 0;
    double wf = 0;
    double mb = 0;
    double mf = 0;
    for (int i = 0; i <= t; i++)
        wb += hist[i], mb += i * hist[i];

    for (int i = t + 1; i < 256; i++)
        wf += hist[i], mf += i * hist[i];

    if ((wb == 0) || (wf == 0))
        return 0;
    mb /= wb;
    mf /= wf;
    return (((wb * wf) / (n * n)) * (mb - mf)) * (mb - mf);
}



int main(void)
{
    srand(2);
    for (int r = 0; r < H; r++)
        for (int c = 0; c < W; c++)
        hist[img[r][c]]++;


    double pf[P];
    double gf = -1;
    for (int i = 0; i < P; i++)
    {
        pos[i] = rand() % 255;
        vel[i] = 0;
        pb[i] = pos[i];
        pf[i] = fit(pos[i]);
        if (pf[i] > gf)
            gf = pf[i], gb = pos[i];
    }

    for (int it = 0; it < I; it++)
        for (int i = 0; i < P; i++)
    {
        vel[i] = (vel[i] + (((rand() % 3) - 1) * (gb - pos[i]))) / 2;
        pos[i] += vel[i];
        if (pos[i] < 0)
            pos[i] = 0;
        if (pos[i] > 254)
            pos[i] = 254;
        double f = fit(pos[i]);
        if (f > pf[i])
            pf[i] = f, pb[i] = pos[i];
        if (f > gf)
            gf = f, gb = pos[i];
    }


    printf("Optimal threshold: %d\nOriginal and segmented image:\n", gb);
    for (int r = 0; r < H; r++)
    {
        for (int c = 0; c < W; c++)
            printf("%d ", img[r][c]);

        printf(" | ");
        for (int c = 0; c < W; c++)
            printf("%d ", (img[r][c] > gb) ? (255) : (0));

        puts("");
    }

}
