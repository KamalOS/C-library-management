#include "adherent.h"
#include "commun.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

adh* creerAdh() {
    adh *membre = Allouer(adh);

    if (membre == NULL) {
        erreur_memoire;
        exit(EXIT_FAILURE);
    }

    printf("\t\tSaisir les infos d'adhérent:\n");

    printf("\t\t\tSon nom: ");
    gets(membre->info.nom);

    printf("\t\t\tSon prénom: ");
    gets(membre->info.prenom);

    printf("\t\t\tSon adresse émail: ");
    gets(membre->info.email);

    membre->info.nb_emprunts = 0;

    membre->index = -1;
    membre->suiv = NULL;

    return membre;
}

typedef struct ListeAdh {
    adh *tete;
    int nef;
} liste_adh;
liste_adh* creerListeAdh() {
    liste_adh *lst = Allouer(liste_adh);

    if (lst == NULL) {
        erreur_memoire;
        exit(EXIT_FAILURE);
    }

    lst->tete = NULL;
    lst->nef = 0;

    return lst;
}

void printAdh(adh* mem)
{
    printf("  | %-3d ", mem->index);
    printf("| %-15s ", mem->info.nom);
    printf("| %-15s ", mem->info.prenom);
    printf("| %-82s |\n", mem->info.email);
}

void afficherListeAdh(liste_adh *lst)
{
    adh *it = lst->tete;
    while (it != NULL)
    {
        printAdh(it);
        it = it->suiv;
    }
    printf("  +-----+-----------------+-----------------+------------------------------------------------------------------------------------+\n\n");
}


void ajouterAdh(liste_adh* lst)
{
    int i=0;
    adh *nv, *courant, *pred;

    nv = creerAdh();

    pred = lst->tete;
    if (pred==NULL) {
        nv->index = 0;
        lst->tete = nv;
        nv->suiv = NULL;
    }
    else if (lst->tete->suiv==NULL) {
        if (strcmp(nv->info.nom, lst->tete->info.nom)>0) {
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
        while (courant != NULL && strcmp(nv->info.nom, courant->info.nom)>0) {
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

adh* rechercherAdh(liste_adh* lst, char* nom_adh)
{
    adh *courant;
    courant = lst->tete;
    while (courant != NULL)
    {
        if (strcmp(courant->info.nom, nom_adh) == 0)
            return courant;

        courant = courant->suiv;
    }

    return NULL;
}

void modifierAdh(liste_adh* lst, char* nom_adh)
{
    adh *mem = rechercherAdh(lst, nom_adh);

    if (mem == NULL)
    {
        printf("\n\t\t\t%s n'existe pas!\n\n", nom_adh);
        return;
    }
    printf("\t\tRessaisir les infos d'adhécrent:\n");
    printf("\t\t\tSon nom: ");
    gets(mem->info.nom);
    printf("\t\t\tSon précnom: ");
    gets(mem->info.prenom);
    printf("\t\t\tSon adresse émail: ");
    gets(mem->info.email);
}

void supprimerAdh(liste_adh *lst, char *nom_adh)
{
    adh *courant, *pred;
    courant = lst->tete;
    while (courant!=NULL && strcmp(courant->info.nom, nom_adh)!=0) {
        pred = courant;
        courant = courant->suiv;
    }
    if (courant == NULL) {
        printf("\n\t\t\t%s n'existe pas!\n\n", nom_adh);
        return;
    }
    if (courant == lst->tete)
        lst->tete = courant->suiv;
    else
        pred->suiv = courant->suiv;
    free(courant);
}
