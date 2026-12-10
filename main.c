#include <stdio.h>
#include <stdlib.h>
#include "year_data.h"
#include "age_data.h"
#include "crash_data.h"


int main (int argc, char **argv){
	if(argc!=3){
		printf(" erreur dans le nombre d'arguments!");
		exit(1);
	}
	int choix= -1; //-1 pour forcer l'utilisateur à faire un choix
	while(choix!=0){
		printf("1: Statistiques par annee\n");
		printf("2: Statistiques par age\n");
		printf("3: Statistiques par crash\n");
		printf("0: Quitter\n");
		printf("Votre choix: ");
		
		while(scanf("%d", &choix) != 1){
			while(getchar() != '\n');
			printf("Erreur: veuillez entrer 0, 1, 2 ou 3: ");
		}
		if(choix==1){
			lancerModeAnnee();
		}
		else if(choix==2){
			lancerModeAge();
		}
		else if(choix==3){
			lancerModeCrash();
		}
		else if(choix != 0){
			printf("Erreur, veuillez choisir 0, 1, 2 ou 3\n");
		}
	}
	return 0;
}
		
	
