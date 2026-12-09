#include "age_data.h"

// Ajoute 1 au bon compteur dans le chainon n
void incrementer_compteur( NoeudAge *n, int type, int genre){
	if(genre==1){
		if(type==1) n->h_cond++;
		if(type==2) n->h_pass++;
		if(type==3) n->h_piet++;
	}else if(genre==2){
		if(type==1) n->f_cond++;
		if(type==2) n->f_pass++;
		if(type==3) n->f_piet++;
	}
}

//Ajoute une personne dans la liste chainée triée
NoeudAge* ajouter_personne(NoeudAge *tete, int age, int type, int genre){
	NoeudAge *precedent=NULL;
	NoeudAge *temp=tete;
	while(temp != NULL && temp->age < age){
		precedent=temp;
		temp= temp->suivant;
	}
	if(temp != NULL && temp->age==age){
		incrementer_compteur(temp, type, genre);
		return tete;
	}
	NoeudAge *nouveau= malloc(sizeof(NoeudAge));
	if(nouveau==NULL){
		return NULL;
	}
	nouveau->age= age;
	nouveau->h_cond=0; nouveau->h_pass=0; nouveau->h_piet=0;
	nouveau->f_cond=0; nouveau->f_pass=0; nouveau->f_piet=0;
	incrementer_compteur(nouveau, type, genre);
	nouveau->suivant= temp;
	if(precedent==NULL){
		return nouveau;
	}else{
		precedent->suivant=nouveau;
		return tete;
	}
}
// Compte le nombre de personnes dans un chainon correspondant aux filtres choisis
int compter_noeud(NoeudAge *n, int	filtre_genre, int filtre_type){
	int total=0;
	if(filtre_genre==0 || filtre_genre==1){
		if(filtre_type==0 || filtre_type==1){
			total= total + n->h_cond;
		}
		if(filtre_type==0 || filtre_type==2){
			total= total + n->h_pass;
		}
		if(filtre_type==0 || filtre_type==3){
			total= total + n->h_piet;
		}
	}
	if(filtre_genre==0 || filtre_genre==2){
		if(filtre_type==0 || filtre_type==1){
			total= total + n->f_cond;
		}
		if(filtre_type==0 || filtre_type==2){
			total= total + n->f_pass;
		}
		if(filtre_type==0 || filtre_type==3){
			total= total + n->f_piet;
		}
	}
	return total;
}
	
void lancerModeAge(char* nom_fichier){
	FILE *f= fopen("cy_crash_tech_big_shuffled.csv", "r");
	if(f==NULL){
		exit(1);
	}
	char temp[1000];
	fgets(temp, 999, f);
	NoeudAge *tete=NULL;
	int annee, id_acc, id_veh, loc, type, graviter, genre, naissance, trajet;
	while(fscanf(f, "%d;%d;%d;%d;%d;%d;%d;%d;%d", &annee, &id_acc, &id_veh, &loc, &type, &graviter, &genre, &naissance, &trajet) == 9){
		int age= annee-naissance;
		if(age>= 0 && age<=120){
			tete= ajouter_personne(tete, age, type, genre);
		}
	}
	fclose(f);
	
	// Verification si la liste chainee marche
	NoeudAge *test= tete;
	while(test!=NULL){
		printf("Age: %d , H_Conducteur=%d, F_Pieton=%d " , test->age, test->h_cond, test->f_piet);
		test= test->suivant;
	}
	
	//On demande les filtres et on affiche les résultats
	int continuer=1; //1= continuer, 0= quitter
	while(continuer==1){
		int filtre_genre = -1; //-1 car ça force l'utilisateur à faire un choix
        printf("\nFiltre genre ( 0: Tous, 1: Homme, 2: Femme ) : ");
        while (scanf("%d", &filtre_genre) != 1 || filtre_genre < 0 || filtre_genre > 2) {
            while (getchar() != '\n'); 
            printf("Erreur veuillez taper 0, 1 ou 2 : ");
        }
		int filtre_type = -1;
        printf("Filtre type ( 0: Tous, 1: Conducteur, 2: Passager, 3: Pieton ) : ");
        while (scanf("%d", &filtre_type) != 1 || filtre_type < 0 || filtre_type > 3) {
            while (getchar() != '\n'); 
            printf("Erreur veuillez taper 0, 1, 2 ou 3 : ");
        }
		//Calcule le total de personnes correspondant aux filtres 
		int total_general= 0;
		NoeudAge *temp= tete;
		while( temp!= NULL){
			total_general= total_general + compter_noeud(temp, filtre_genre, filtre_type);
			temp=temp->suivant;
		}
		//Affichage 
		if(total_general==0){
			printf("Aucune donnee");
		}else{
			printf(" \n Total concerne: %d personnes \n", total_general);
			temp=tete;
			while(temp!=NULL){
				int nb= compter_noeud(temp, filtre_genre, filtre_type);
				if(nb>0){
					float pourcentage = (nb * 100.0) / total_general;
					printf("%d ans | %.2f | ", temp->age, pourcentage);
					
					int nb_hashtag= (nb * 100) / total_general;
					for(int i=0; i<nb_hashtag; i++){
						printf("#");
					}
					printf("\n");
				}
				temp= temp->suivant;
			}
		}
		printf("\nFaire une autre recherche ? (1: oui, 0: non, quitter) : ");
        while (scanf("%d", &continuer) != 1 || (continuer != 0 && continuer != 1)) {
            while (getchar() != '\n'); 
            printf("Erreur ! Tape 1 (oui) ou 0 (non) : ");
        }
	}
	//on libère la mémoire de la liste chainée
	while(tete!=NULL){
		NoeudAge *supprimer= tete;
		tete=tete->suivant;
		free(supprimer);
	}
}

int main(int argc, char **argv){
	lancerModeAge("cy_crash_tech_big_shuffled.csv");
	return 0;
}
						
			
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
