# include <stdio.h>
#include <stdlib.h>

//Un chainon= 1 age avec les 6 compteurs
typedef struct NoeudAge{
int age;
int h_cond, h_pass, h_piet;
int f_cond, f_pass, f_piet;
struct NoeudAge *suivant;
}NoeudAge;


void lancerModeAge(char* nom_fichier);
