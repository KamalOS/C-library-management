#ifndef LIVRE_H_INCLUDED
#define LIVRE_H_INCLUDED

typedef struct {
    char titre[100];
    char auteur[100];
    int emprunteur;
} livre_info;

typedef struct Liv {
    int index;
    livre_info info;
    struct Liv *suiv;
} liv;
liv* creerLiv();

typedef struct ListeLiv liste_liv;
liv* creerLiv();

typedef struct ListeLiv liste_liv;
liste_liv* creerListeLiv();

void printLiv(liv* mem);
void afficherListeLiv(liste_liv *lst);

void ajouterLiv(liste_liv* lst);
liv* rechercherLiv(liste_liv* lst, char* nom_liv);
void modifierLiv(liste_liv* lst, char* nom_liv);
void supprimerLiv(liste_liv *lst, char *nom_liv);

#endif // LIVRE_H_INCLUDED
