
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
    long long cle;                 
    int equilibre;                 
    NoeudVehicule *veh;          
    struct NoeudAccident *fg;      
    struct NoeudAccident *fd;     
} NoeudAccident;



void ajouterVictime(NoeudVehicule *veh, int age, int type, int genre, int graviter);
NoeudVehicule* ajouterVeh(NoeudAccident *accident, long long id_veh, int motif);
void libererVictimes(NoeudVictime *tete);
void libererVehicules(NoeudVehicule *tete);
int max2(int a, int b);
int min2(int a, int b);
int max3(int a, int b, int c);
int min3(int a, int b, int c);
NoeudAccident* creerArbre(long long cle);
NoeudAccident* recherche(NoeudAccident *a, long long cle);
NoeudAccident* rotationGauche(NoeudAccident *a);
NoeudAccident* rotationDroite(NoeudAccident *a);
NoeudAccident* doubleRotationGauche(NoeudAccident *a);
NoeudAccident* doubleRotationDroite(NoeudAccident *a);
NoeudAccident* equilibrerAVL(NoeudAccident *a);
NoeudAccident* insertAVL(NoeudAccident *a, long long cle, long long id_veh, int motif, int age, int type, int genre, int graviter, int *h);
void libererAVL(NoeudAccident *a);
NoeudAccident* chargerAVL(char *fichier);
void afficherAccident(NoeudAccident *a);
void lancerModeCrash();

