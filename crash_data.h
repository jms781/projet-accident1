
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


typedef struct NoeudVictime {
    int age;
    int type;
    int genre;
    int graviter;
    struct NoeudVictime *suivant;
} NoeudVictime;





typedef struct NoeudVehicule {
    long long id_veh;
    int motif;
    NoeudVictime *victimes;
    struct NoeudVehicule *suivant;
} NoeudVehicule;






typedef struct NoeudAccident {
    long long cle;                 // elmt
    int equilibre;                 // hauteur(fd) - hauteur(fg)
    NoeudVehicule *veh;            // Liste chainée des véhicules de l'accident
    struct NoeudAccident *fg;      
    struct NoeudAccident *fd;     
} NoeudAccident;





void lancerModeCrash();





