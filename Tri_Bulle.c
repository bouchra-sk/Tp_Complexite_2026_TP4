#include <stdio.h>

void permuter(int *a, int *b)
{
    int x = *a;
    *a = *b;
    *b = x;
}

void TriBulle(int T[], int n)
{
    int i, changement = 1;

    while (changement == 1)
    {
        changement = 0;
        for (i = 0; i < n - 1; i++)
        {
            if (T[i] > T[i + 1])
            {
                permuter(&T[i], &T[i + 1]);
                changement = 1;
            }
        }
    }
}

void TriBulleOpt(int T[], int n)
{
    int i, m = n - 1, changement = 1;

    while (changement == 1)
    {
        changement = 0;
        for (i = 0; i < m; i++)
        {
            if (T[i] > T[i + 1])
            {
                permuter(&T[i], &T[i + 1]);
                changement = 1;
            }
        }
        m = m - 1;
    }
}
