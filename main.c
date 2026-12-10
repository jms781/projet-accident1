#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "year_data.h"
#include "age_data.h"
#include "crash_data.h"



int main (int argc, char **argv){
	if(argc != 3){
		printf("Erreur dans le nombre d'arguments");
		exit(1);
	}
	if(strcmp(argv[1], "YEAR_DATA") == 0){
		lancerModeAnnee(argv[2]);
	}
	else if(strcmp(argv[1], "AGE_DATA") == 0){
		lancerModeAge(argv[2]);
	}
	else if(strcmp(argv[1], "CRASH_DATA") == 0){
		lancerModeCrash(argv[2]);
	}
	else{
		printf("Erreur, mode introuvable\n");
		exit(1);
	}

	return 0;
}
		
