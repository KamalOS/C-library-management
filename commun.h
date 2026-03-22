#ifndef COMMON_H_INCLUDED
#define COMMON_H_INCLUDED

/** Les erreurs **/
#define erreur_memoire fprintf(stderr, "Il n'y a pas assez de mémoire!")
#define erreur_initiale puts("Liste pas encore initialisée!")

/* pour facilitation */
// allouer une case memoire
#define Allouer(type) ((type*)malloc(sizeof(type)))

#endif // COMMON_H_INCLUDED
