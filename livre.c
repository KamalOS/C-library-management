#include "livre.h"
#include "commun.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

liv* creerLiv() {
    liv *livre = Allouer(liv);

    if (livre == NULL) {
        erreur_memoire;
        exit(EXIT_FAILURE);
    }

    printf("\t\tSaisir les infos de livre:\n");

    printf("\t\t\tSon titre: ");
    gets(livre->info.titre);

    printf("\t\t\tSon auteur: ");
    gets(livre->info.auteur);

    livre->info.emprunteur = 0;

    livre->index = -1;
    livre->suiv = NULL;

    return livre;
}

typedef struct ListeLiv {
    liv *tete;
    int nef;
} liste_liv;
liste_liv* creerListeLiv() {
    liste_liv *lst = Allouer(liste_liv);

    if (lst == NULL) {
        erreur_memoire;
        exit(EXIT_FAILURE);
    }

    lst->tete = NULL;
    lst->nef = 0;

    return lst;
}

void printLiv(liv* lv)
{
    printf("  | %-7d ", lv->index);
    printf("| %-36s ", lv->info.titre);
    printf("| %-42s |\n", lv->info.auteur);
}

void afficherListeLiv(liste_liv *lst)
{
    liv *it = lst->tete;
    while (it != NULL)
    {
        printLiv(it);
        it = it->suiv;
    }
    printf("  +---------+--------------------------------------+--------------------------------------------+\n\n");
}


void ajouterLiv(liste_liv* lst)
{
    int i=0;
    liv *nv, *courant, *pred;

    nv = creerLiv();

    pred = lst->tete;
    if (pred==NULL) {
        nv->index = 0;
        lst->tete = nv;
        nv->suiv = NULL;
    }
    else if (lst->tete->suiv==NULL) {
        if (strcmp(nv->info.titre, lst->tete->info.titre)>0) {
            nv->index = 1;
            lst->tete->suiv = nv;
            nv->suiv = NULL;
        }
        else {
            nv->index = 0;
            nv->suiv = lst->tete;
            lst->tete = nv;
        }
    }
    else {
        courant = lst->tete->suiv;
        while (courant != NULL && strcmp(nv->info.titre, courant->info.titre)>0) {
            pred = courant;
            courant = courant->suiv;
            ++i;
        }
        nv->index = i+1;
        nv->suiv = courant;
        pred->suiv = nv;
    }

    lst->nef++;
}

liv* rechercherLiv(liste_liv* lst, char* nom_liv)
{
    liv *courant;
    courant = lst->tete;
    while (courant != NULL)
    {
        if (strcmp(courant->info.titre, nom_liv) == 0)
            return courant;

        courant = courant->suiv;
    }

    return NULL;
}

void modifierLiv(liste_liv* lst, char* nom_liv)
{
    liv *lv = rechercherAdh(lst, nom_liv);

    if (lv == NULL)
    {
        printf("\n\t\t\t%s n'existe pas!\n\n", nom_liv);
        return;
    }
    printf("\t\tRessaisir les infos de livre:\n");
    printf("\t\t\tSon titre: ");
    gets(lv->info.titre);
    printf("\t\t\tSon auteur: ");
    gets(lv->info.auteur);
}

void supprimerLiv(liste_liv *lst, char *nom_liv)
{
    liv *courant, *pred;
    courant = lst->tete;
    while (courant!=NULL && strcmp(courant->info.titre, nom_liv)!=0) {
        pred = courant;
        courant = courant->suiv;
    }
    if (courant == NULL) {
        printf("\n\t\t\t%s n'existe pas!\n\n", nom_liv);
        return;
    }
    if (courant == lst->tete)
        lst->tete = courant->suiv;
    else
        pred->suiv = courant->suiv;
    free(courant);
}
