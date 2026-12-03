#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define permuter permuter_tas
#include "Tri_Tas.c"
#undef permuter

#include "Tri_Rapide.c"
#include "Tri_Par_Distribution.c"

#define permuter permuter_gnome
#include "Tri_Gnome.c"
#undef permuter

#define permuter permuter_bulle
#include "Tri_Bulle.c"
#undef permuter

#define NB_ESSAIS 10
#define NB_CHIFFRES 5
#define VAL_MAX 100000

void remplir_alea(int *tab, int n) {
    int i;
    for (i = 0; i < n; i++) {
        tab[i] = rand() % VAL_MAX;
    }
}

void remplir_croissant(int *tab, int n) {
    int i;
    for (i = 0; i < n; i++) {
        tab[i] = i;
    }
}

void remplir_decroissant(int *tab, int n) {
    int i;
    for (i = 0; i < n; i++) {
        tab[i] = n - i;
    }
}

/* Meilleur cas du tri rapide (pivot = premier element) :
   la mediane doit etre en tete de chaque sous-tableau */
void remplir_meilleur_rapide(int *tab, int n) {
    int i, m, x;
    for (i = 0; i < n; i++) tab[i] = i;
    for (i = 0; i < n; i++) {
        m = i + (n - i - 1) / 2;
        x = tab[i]; tab[i] = tab[m]; tab[m] = x;
    }
}

void copier_tab(int *src, int *dest, int n) {
    int i;
    for (i = 0; i < n; i++) {
        dest[i] = src[i];
    }
}

int est_trie(int *tab, int n) {
    int i;
    for (i = 0; i < n - 1; i++)
        if (tab[i] > tab[i + 1]) return 0;
    return 1;
}

void lancer_tri(int num_tri, int *tab, int n) {
    switch (num_tri) {
        case 0: TriBulle(tab, n); break;
        case 1: TriBulleOpt(tab, n); break;
        case 2: TriGnome(tab, n); break;
        case 3: TriBase(tab, n, NB_CHIFFRES); break;
        case 4: TriRapide(tab, 0, n - 1); break;
        case 5: TriTas(tab, n); break;
    }
}

double calcul_temps_moyen(int num_tri, int *tab_init, int n) {
    int *copie = (int *)malloc(n * sizeof(int));
    int k;
    double somme = 0.0;
    clock_t t1, t2;

    if (copie == NULL) {
        printf("Erreur memoire\n");
        exit(1);
    }

    for (k = 0; k < NB_ESSAIS; k++) {
        copier_tab(tab_init, copie, n);
        t1 = clock();
        lancer_tri(num_tri, copie, n);
        t2 = clock();
        somme += ((double)(t2 - t1) * 1000.0) / CLOCKS_PER_SEC;

        /* verification : le tableau doit etre trie */
        if (!est_trie(copie, n))
            printf("ERREUR: algorithme %d ne trie pas correctement (n=%d)\n", num_tri, n);
    }

    free(copie);
    return somme / NB_ESSAIS;
}

void enregistrer_donnees(int *tab, int n, char *nom_fic) {
    FILE *f = fopen(nom_fic, "w");
    int i;
    if (f == NULL) return;
    for (i = 0; i < n; i++) {
        fprintf(f, "%d\n", tab[i]);
    }
    fclose(f);
}

int main() {
    int tailles[] = {100, 500, 1000, 2500, 5000, 10000};
    int nb_t = 6;
    char *algos[6] = {"TriBulle", "TriBulleOpt", "TriGnome", "TriBase", "TriRapide", "TriTas"};
    int i, j, n;
    int *tab;
    double tmoy;
    char nom_fic[50];
    FILE *res;

    srand(42);   /* graine fixe : resultats reproductibles */

    res = fopen("resultats_tache2.csv", "w");
    if (res == NULL) {
        printf("Erreur ouverture fichier\n");
        return 1;
    }
    fprintf(res, "Cas,N,Algorithme,Temps_ms\n");

    for (i = 0; i < nb_t; i++) {
        n = tailles[i];
        tab = (int *)malloc(n * sizeof(int));
        if (tab == NULL) {
            printf("Erreur allocation\n");
            return 1;
        }

        /* Cas aleatoire */
        remplir_alea(tab, n);
        if (n == 100 || n == 1000) {
            sprintf(nom_fic, "donnees_%d.txt", n);
            enregistrer_donnees(tab, n, nom_fic);
        }

        printf("Taille N = %d :\n", n);
        for (j = 0; j < 6; j++) {
            tmoy = calcul_temps_moyen(j, tab, n);
            printf("  %s : %.3f ms\n", algos[j], tmoy);
            fprintf(res, "Aleatoire,%d,%s,%.4f\n", n, algos[j], tmoy);
        }

        /* Meilleur cas */
        for (j = 0; j < 6; j++) {
            if (j == 4)
                remplir_meilleur_rapide(tab, n);   /* cas special TriRapide */
            else
                remplir_croissant(tab, n);         /* tableau trie */
            tmoy = calcul_temps_moyen(j, tab, n);
            fprintf(res, "Meilleur,%d,%s,%.4f\n", n, algos[j], tmoy);
        }

        /* Pire cas */
        remplir_decroissant(tab, n);
        for (j = 0; j < 6; j++) {
            tmoy = calcul_temps_moyen(j, tab, n);
            fprintf(res, "Pire,%d,%s,%.4f\n", n, algos[j], tmoy);
        }

        free(tab);
        printf("\n");
    }

    fclose(res);
    printf("Termine. Resultats dans resultats_tache2.csv\n");
    return 0;
}