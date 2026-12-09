#include <stdio.h>
#include <stdlib.h>

//Un chainon= 1 age avec les 6 compteurs
typedef struct NoeudAge{
int age;
int h_cond, h_pass, h_piet;
int f_cond, f_pass, f_piet;
struct NoeudAge *suivant;
}NoeudAge;

void incrementer_compteur(NoeudAge *noeud, int type, int genre);
NoeudAge* ajouter_personne(NoeudAge *tete, int age, int type, int genre);
int compter_noeud(NoeudAge *noeud, int filtre_genre, int filtre_type);
void lancerModeAge();
