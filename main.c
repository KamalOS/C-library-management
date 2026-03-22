#include "adherent.h"
#include "livre.h"

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <windows.h> // pour les fonctions utulisées pour changer l'encodage

/** variables globales **/
char reponse;    // Variable pour naviguer entre les fonctions du programme
bool fermer = false;
bool retour = false;
// liste d'adhérents
liste_adh *liAdh;
// liste des livres
liste_adh *liLiv;

/** Menus **/
void menu();
void getionAdh();
void gestionLiv();

int main()
{
    /* pour les accents en console windows */
    UINT default_codepage = GetConsoleOutputCP();
    SetConsoleOutputCP(1252); // changement de l'encodage

    liAdh = creerListeAdh();
    liLiv = creerListeLiv();
    while (!fermer) {
        menu();
    }

    return 0;

    /* Restaure l'encodage initial */
    SetConsoleOutputCP(default_codepage);
}

void menu()
{
    /** style de commande prompt (dans Windows uniquement) **/
    system("TITLE Gestion de prets de livres");
    system("mode con lines=21");
    system("mode con cols=85");
    system("color DF");
    system("cls");
    printf("\n\t\t+---------------------------------------------+\n");
    printf("\t\t|                                             |\n");
    printf("\t\t|          GESTION DE PRET DE LIVRES          |\n");
    printf("\t\t|                                             |\n");
    printf("\t\t+---------------------------------------------+\n\n");
    printf("\n\t\t+---------------Menu Principal----------------+\n");
    printf("\t\t|                                             |\n");
    printf("\t\t|         1. Gestion des adhérents            |\n");
    printf("\t\t|         2. Gestion des livres               |\n");
    printf("\t\t|         3. Gestion des emprunts             |\n");
    printf("\t\t|         4. Quitter l'application            |\n");
    printf("\t\t|                                             |\n");
    printf("\t\t+---------------------------------------------+\n");
    reponse = getch();
    switch (reponse)
    {
    case '1':
        gestionAdh();
        break;
    case '2':
        gestionLiv();
        break;
    case '3':
        //gestionEmp();
        break;
    case '4':
        quitter();
        break;
    default:
        break;
    }
}

void gestionAdh()
{
    system("color 1F");
    char nom_adh[15];
    retour = false;
    while (!retour)
    {
        system("cls");
        printf("\n\t\t+---------------------------------------------+\n");
        printf("\t\t|                                             |\n");
        printf("\t\t|            GESTION DES ADHERENTS            |\n");
        printf("\t\t|                                             |\n");
        printf("\t\t+---------------------------------------------+\n\n");
        printf("\n\t\t+------------Gestion des adhérents------------+\n");
        printf("\t\t|                                             |\n");
        printf("\t\t|         1. Afficher les adhérents           |\n");
        printf("\t\t|         2. Ajouter un adhérent              |\n");
        printf("\t\t|         3. Modifier un adhérent             |\n");
        printf("\t\t|         4. Supprimer un adhérent            |\n");
        printf("\t\t|         5. Rechercher sur un adhérent       |\n");
        printf("\t\t|         6. Retour Menu Principal            |\n");
        printf("\t\t|                                             |\n");
        printf("\t\t+---------------------------------------------+\n");
        reponse = getch();
        switch (reponse)
        {
        case '1':
            /****** Afficher les adhérents ******/
            system("cls");
            system("mode con liAdhnes=33");
            system("mode con cols=133");
            printf("\n  +-------------------------------------------------------------------------------------------------------------------------------+\n");
            printf("  |                                                                                                                               |\n");
            printf("  |                                                     Liste des adhérents                                                       |\n");
            printf("  |                                                                                                                               |\n");
            printf("  +-------------------------------------------------------------------------------------------------------------------------------+\n\n");
            printf("  +-----+-----------------+-----------------+------------------------------------------------------------------------------------+\n");
            printf("  |Index| Nom             | Prénom          | E-mail                                                                             |\n");
            printf("  +-----+-----------------+-----------------+------------------------------------------------------------------------------------+\n");
            afficherListeAdh(liAdh);
            printf("  ");
            system("pause");
            system("mode con liAdhnes=21");
            system("mode con cols=85");
            break;
        case '2':
            /****** Ajouter un adhérent ******/
            system("cls");
            printf("\n\t\t+---------------------------------------------+\n");
            printf("\t\t|                                             |\n");
            printf("\t\t|            GESTION DES ADHERENTS            |\n");
            printf("\t\t|                                             |\n");
            printf("\t\t+---------------------------------------------+\n\n");
            ajouterAdh(liAdh);
            printf("\t\t");
            system("pause");
            break;
        case '3':
            /****** Modifier un adhérent ******/
            system("cls");
            printf("\n\t\t+---------------------------------------------+\n");
            printf("\t\t|                                             |\n");
            printf("\t\t|            GESTION DES ADHERENTS            |\n");
            printf("\t\t|                                             |\n");
            printf("\t\t+---------------------------------------------+\n\n");
            printf("\t\tDonner le nom d'adhérent: ");
            gets(nom_adh);
            modifierAdh(liAdh, nom_adh);
            printf("\t\t");
            system("pause");
            break;
        case '4':
            /****** Supprimer un adhérent ******/
            system("cls");
            printf("\n\t\t+---------------------------------------------+\n");
            printf("\t\t|                                             |\n");
            printf("\t\t|            GESTION DES ADHERENTS            |\n");
            printf("\t\t|                                             |\n");
            printf("\t\t+---------------------------------------------+\n\n");
            printf("\t\tDonner le nom d'adhérent: ");
            gets(nom_adh);
            supprimerAdh(liAdh, nom_adh);
            printf("\t\t");
            system("pause");
            break;
        case '5':
            /****** Rechercher sur un adhérent ******/
            system("cls");
            printf("\n\t\t+---------------------------------------------+\n");
            printf("\t\t|                                             |\n");
            printf("\t\t|            GESTION DES ADHERENTS            |\n");
            printf("\t\t|                                             |\n");
            printf("\t\t+---------------------------------------------+\n\n");
            printf("\t\tDonner le nom d'adhérent: ");
            gets(nom_adh);
            adh *info = rechercherAdh(liAdh, nom_adh);
            if (info == NULL)
                printf("\n\t\t\t%s n'existe pas!\n\n", nom_adh);
            else
            {
                printf("\t\tL'adhérent numéro %d:\n", info->index);
                printf("\t\t\tNom et prénom: %s %s\n", info->info.nom, info->info.prenom);
                printf("\t\t\tEmail: %s\n", info->info.email);
            }
            printf("\t\t");
            system("pause");
            break;
        case '6':
            system("color 4F");
            retour = true;
            break;
        default:
            break;
        }
    }
}

void gestionLiv()
{
    system("color 5F");
    char titre_liv[30];
    char auteur_liv[15];
    retour = false;
    while (!retour)
    {
        system("cls");
        printf("\n\t\t+---------------------------------------------+\n");
        printf("\t\t|                                             |\n");
        printf("\t\t|              GESTION DES LIVRES             |\n");
        printf("\t\t|                                             |\n");
        printf("\t\t+---------------------------------------------+\n\n");
        printf("\n\t\t+-------------Gestion des livres--------------+\n");
        printf("\t\t|                                             |\n");
        printf("\t\t|         1. Afficher les livres              |\n");
        printf("\t\t|         2. Ajouter un livre                 |\n");
        printf("\t\t|         3. Modifier un livre                |\n");
        printf("\t\t|         4. Supprimer un livre               |\n");
        printf("\t\t|         5. Rechercher sur un livre          |\n");
        printf("\t\t|         6. Retour Menu Principal            |\n");
        printf("\t\t|                                             |\n");
        printf("\t\t+---------------------------------------------+\n");
        reponse = getch();
        switch (reponse)
        {
        case '1':
            /****** Ordonner les livres ******/
            system("cls");
            system("mode con lines=25");
            system("mode con cols=100");
            printf("\n  +---------------------------------------------------------------------------------------------+\n");
            printf("  |                                                                                             |\n");
            printf("  |                                     Afficher les livres                                     |\n");
            printf("  |                                                                                             |\n");
            printf("  +---------------------------------------------------------------------------------------------+\n\n");
            printf("  +---------+--------------------------------------+--------------------------------------------+\n");
            printf("  | Index   |Titre                                 | Nom de l'auteur                            |\n");
            printf("  +---------+--------------------------------------+--------------------------------------------+\n");
            afficherListeLiv(liLiv);
            printf("  ");
            system("pause");
            system("mode con lines=21");
            system("mode con cols=85");
            break;
        case '2':
            /****** Ajouter un livre ******/
            system("cls");
            printf("\n\t\t+---------------------------------------------+\n");
            printf("\t\t|                                             |\n");
            printf("\t\t|              GESTION DES LIVRES             |\n");
            printf("\t\t|                                             |\n");
            printf("\t\t+---------------------------------------------+\n\n");
            ajouterLiv(liLiv);
            printf("\t\t");
            system("pause");
            break;
        case '3':
            /****** Modifier un livre ******/
            system("cls");
            printf("\n\t\t+---------------------------------------------+\n");
            printf("\t\t|                                             |\n");
            printf("\t\t|              GESTION DES LIVRES             |\n");
            printf("\t\t|                                             |\n");
            printf("\t\t+---------------------------------------------+\n\n");
            printf("\t\tDonner le titre de livre: ");
            gets(titre_liv);
            modifierLiv(liLiv, titre_liv);
            printf("\t\t");
            system("pause");
            break;
        case '4':
            /****** Supprimer un livre ******/
            system("cls");
            printf("\n\t\t+---------------------------------------------+\n");
            printf("\t\t|                                             |\n");
            printf("\t\t|              GESTION DES LIVRES             |\n");
            printf("\t\t|                                             |\n");
            printf("\t\t+---------------------------------------------+\n\n");
            printf("\t\tDonner le titre de livre: ");
            gets(titre_liv);
            supprimerLiv(liLiv, titre_liv);
            printf("\t\t");
            system("pause");
            break;
        case '5':
            /****** Rechercher sur un livre ******/
            system("cls");
            printf("\n\t\t+---------------------------------------------+\n");
            printf("\t\t|                                             |\n");
            printf("\t\t|              GESTION DES LIVRES             |\n");
            printf("\t\t|                                             |\n");
            printf("\t\t+---------------------------------------------+\n\n");
            printf("\t\tDonner le titre de livre: ");
            gets(titre_liv);
            liv *info = rechercherLiv(liLiv, titre_liv);
            if (info == NULL)
                printf("\n\t\t\t%s n'existe pas!\n\n", titre_liv);
            else
            {
                printf("\t\tLe livre numéro %d:\n", info->index);
                printf("\t\t\tSon titre: %s\n", info->info.titre);
                printf("\t\t\tNom et prénom de l'auteur: %s\n", info->info.auteur);
            }
            printf("\t\t");
            system("pause");
            break;
        case '6':
            system("color 4F");
            retour = true; // Retour au menu principal
            break;
        default:
            break;
        }
    }
}

void quitter()
{
    do {
        system("cls");
        system("mode con lines=13");
        system("mode con cols=90");
        system("color 4F");
        printf("\n\n\t+------------------------------------------------------------------------+");
        printf("\n\t|                                                                        |");
        printf("\n\t|           Etes-vous sûr de vouloir quitter ?[o/n]:                     |");
        printf("\n\t|                                                                        |");
        printf("\n\t|                 - o: oui                                               |");
        printf("\n\t|                 - n: non                                               |");
        printf("\n\t|                                                                        |");
        printf("\n\t+------------------------------------------------------------------------+\n\n");
        reponse = getch();
    } while ((reponse != 'o') && (reponse != 'n'));
    if (reponse == 'o')
        fermer = true;
}
