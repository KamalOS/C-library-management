#ifndef EMPRUNT_H_INCLUDED
#define EMPRUNT_H_INCLUDED

typedef struct {
    adherent_info *adh;
    livre_info *liv;
} emprunt_info;

typedef struct ListeEmp {
    emprunt_info info;
    struct ListeEmp *suiv;
    struct ListeEmp *prec;
} liste_emprunt;



#endif // EMPRUNT_H_INCLUDED
