
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// 1. Etage du bas : une victime liée à un véhicule
typedef struct NoeudVictime {
    int age;
    int type;
    int genre;
    int graviter;
    struct NoeudVictime *suivant;
} NoeudVictime;




// 2. Etage du milieu : un véhicule impliqué dans l'accident
typedef struct NoeudVehicule {
    long long id_veh;
    int motif;
    NoeudVictime *victimes;
    struct NoeudVehicule *suivant;
} NoeudVehicule;





// 3. Etage du haut : un noeud de l'AVL représentant un accident
typedef struct NoeudAccident {
    long long cle;                 // elmt
    int equilibre;                 // hauteur(fd) - hauteur(fg)
    NoeudVehicule *veh;            // Liste chainée des véhicules de l'accident
    struct NoeudAccident *fg;      
    struct NoeudAccident *fd;     
} NoeudAccident;







void lancerModeCrash();





