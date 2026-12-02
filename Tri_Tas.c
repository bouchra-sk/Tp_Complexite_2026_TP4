#include <stdio.h>
#include <stdlib.h>

void permuter(int *a, int *b)
{
    int x = *a;
    *a = *b;
    *b = x;
}

void inserer(int tas[], int *taille, int x)
{
    int i;

    (*taille)++;
    i = *taille;
    tas[i] = x;

    while (i > 1 && tas[i / 2] > tas[i])    
    {
        permuter(&tas[i / 2], &tas[i]);
        i = i / 2;
    }
}

int supprimer_min(int tas[], int *taille)
{
    int min = tas[1];
    int i = 1, fils;

    tas[1] = tas[*taille];
    (*taille)--;

    while (2 * i <= *taille)                  
    {
        fils = 2 * i;
        if (fils + 1 <= *taille && tas[fils + 1] < tas[fils])
            fils = fils + 1;

        if (tas[i] > tas[fils])
        {
            permuter(&tas[i], &tas[fils]);
            i = fils;
        }
        else
            break;
    }
    return min;
}

void TriTas(int T[], int n)
{
    int *tas;
    int taille = 0;
    int i;

    tas = (int *) malloc((n + 1) * sizeof(int));
    if (tas == NULL)
    {
        printf("Erreur d'allocation memoire\n");
        exit(1);
    }

    for (i = 0; i < n; i++)                   
        inserer(tas, &taille, T[i]);

    for (i = 0; i < n; i++)                 
        T[i] = supprimer_min(tas, &taille);

    free(tas);
}
