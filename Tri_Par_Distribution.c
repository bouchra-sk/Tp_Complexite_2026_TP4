#include <stdio.h>
#include <stdlib.h>


int cle(int x, int i)
{
    int j;
    for (j = 0; j < i; j++)
        x = x / 10;
    return x % 10;
}

void TriAux(int T[], int n, int i)
{
    int compteur[10];
    int *B;
    int j, c;

    B = (int *) malloc(n * sizeof(int));
    if (B == NULL)
    {
        printf("Erreur d'allocation memoire\n");
        exit(1);
    }

    for (j = 0; j < 10; j++)
        compteur[j] = 0;

    for (j = 0; j < n; j++)
        compteur[cle(T[j], i)]++;

    for (c = 1; c < 10; c++)
        compteur[c] = compteur[c] + compteur[c - 1];

    for (j = n - 1; j >= 0; j--)      
    {
        c = cle(T[j], i);
        compteur[c]--;
        B[compteur[c]] = T[j];
    }

    for (j = 0; j < n; j++)
        T[j] = B[j];

    free(B);
}

void TriBase(int T[], int n, int k)
{
    int i;
    for (i = 0; i < k; i++)
        TriAux(T, n, i);
}
