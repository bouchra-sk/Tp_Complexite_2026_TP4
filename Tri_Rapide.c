#include <stdio.h>

int partitionner(int tab[], int d, int f)
{
    int eltPivot;
    int i, j, x;

    eltPivot = tab[d];
    i = d - 1;
    j = f + 1;

    do
    {
        do {
            j = j - 1;
        } while (tab[j] > eltPivot);

        do {
            i = i + 1;
        } while (tab[i] < eltPivot);

        if (i < j)
        {
            x = tab[j];
            tab[j] = tab[i];
            tab[i] = x;
        }
    } while (i < j);

    return j;
}


void TriRapide(int tab[], int p, int r)
{
    int q;

    if (p < r)
    {
        q = partitionner(tab, p, r);
        TriRapide(tab, p, q);
        TriRapide(tab, q + 1, r);
    }
}
