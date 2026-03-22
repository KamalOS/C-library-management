#ifndef ADHERENT_H_INCLUDED
#define ADHERENT_H_INCLUDED

typedef struct {
    char nom[100];
    char prenom[100];
    char email[100];
    int nb_emprunts;
} adherent_info;

typedef struct Adh {
    int index;
    adherent_info info;
    struct Adh *suiv;
} adh;
adh* creerAdh();

typedef struct ListeAdh liste_adh;
liste_adh* creerListeAdh();

void printAdh(adh* mem);
void afficherListeAdh(liste_adh *lst);

void ajouterAdh(liste_adh* lst);
adh* rechercherAdh(liste_adh* lst, char* nom_adh);
void modifierAdh(liste_adh* lst, char* nom_adh);
void supprimerAdh(liste_adh *lst, char *nom_adh);

#endif // ADHERENT_H_INCLUDED
