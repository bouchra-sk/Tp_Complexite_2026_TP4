#include <stdio.h>

void permuter(int *a, int *b)
{
    int x = *a;
    *a = *b;
    *b = x;
}

void TriGnome(int T[], int n)
{
    int i = 0;

    while (i < n - 1)
    {
        if (T[i] <= T[i + 1])
        {
            i++;                      
        }
        else
        {
            permuter(&T[i], &T[i + 1]); 
            if (i > 0)
                i--;                    
            else
                i++;                     
        }
    }
}
