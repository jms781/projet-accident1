#ifndef CRASH_DATA_H
#define CRASH_DATA_H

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

// Gestion des listes chainées (véhicules et victimes)
void ajouterVictime(NoeudVehicule *veh, int age, int type, int genre, int graviter);
NoeudVehicule *obtenirOuAjouterVeh(NoeudAccident *accident, long long id_veh, int motif);
void libererVictimes(NoeudVictime *tete);
void libererVehicules(NoeudVehicule *tete);

// Fonctions min / max 
int max2(int a, int b);
int min2(int a, int b);
int max3(int a, int b, int c);
int min3(int a, int b, int c);

// Fonctions AVL 
NoeudAccident *creerArbre(long long cle);
NoeudAccident *recherche(NoeudAccident *a, long long cle);
NoeudAccident *rotationGauche(NoeudAccident *a);
NoeudAccident *rotationDroite(NoeudAccident *a);
NoeudAccident *doubleRotationGauche(NoeudAccident *a);
NoeudAccident *doubleRotationDroite(NoeudAccident *a);
NoeudAccident *equilibrerAVL(NoeudAccident *a);
NoeudAccident *insertionAVL(NoeudAccident *a, long long cle, long long id_veh, int motif, int age, int type, int genre, int graviter, int *h);
void libererAVL(NoeudAccident *a);

int executerDonneesAccident(const char *nom_fichier);

#endif
