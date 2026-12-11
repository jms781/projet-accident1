#include "crash_data.h"

// Ajoute une victime au début de la liste chainée du véhicule
void ajouterVictime(NoeudVehicule *veh, int age, int type, int genre, int graviter){
	NoeudVictime *nouvelle_victime= malloc(sizeof(NoeudVictime));
	if(nouvelle_victime==NULL){
		exit(1);
	}
	nouvelle_victime->age= age;
	nouvelle_victime->type= type;
	nouvelle_victime->genre= genre;
	nouvelle_victime->graviter= graviter;
	nouvelle_victime->suivant= veh->victimes;
	veh->victimes= nouvelle_victime;
}

// Ajoute un véhicule dans la liste chainée de l'accident 
NoeudVehicule* ajouterVeh(NoeudAccident *accident, long long id_veh, int motif){
	NoeudVehicule *temp= accident->veh;
	while(temp != NULL){
		if(temp->id_veh == id_veh){
			return temp;
		}
		temp= temp->suivant;
	}
	NoeudVehicule *nouveau_veh= malloc(sizeof(NoeudVehicule));
	if(nouveau_veh==NULL){
		exit(1);
	}
	nouveau_veh->id_veh= id_veh;
	nouveau_veh->motif= motif;
	nouveau_veh->victimes= NULL;
	nouveau_veh->suivant= accident->veh;
	accident->veh= nouveau_veh;
	return nouveau_veh;
}

// Libère la mémoire de la liste chainée des victimes
void libererVictimes(NoeudVictime *tete){
	while(tete != NULL){
		NoeudVictime *supprimer= tete;
		tete= tete->suivant;
		free(supprimer);
	}
}

// Libère la mémoire de la liste chainée des véhicules et de leurs victimes
void libererVehicules(NoeudVehicule *tete){
	while(tete != NULL){
		NoeudVehicule *supprimer= tete;
		tete= tete->suivant;
		libererVictimes(supprimer->victimes);
		free(supprimer);
	}
}


int max2(int a, int b){
	if(a > b){
		return a;
	}
	else{
		return b;
	}
}

int min2(int a, int b){
	if(a < b){
		return a;
	}
	else{
		return b;
	}
}

int max3(int a, int b, int c){
	if(a >= b && a >= c){
		return a;
	}
	else if(b >= a && b >= c){
		return b;
	}
	else{
		return c;
	}
}

int min3(int a, int b, int c){
	if(a <= b && a <= c){
		return a;
	}
	else if(b <= a && b <= c){
		return b;
	}
	else{
		return c;
	}
}

// Crée un nouveau noeud dans l'AVL
NoeudAccident* creerArbre(long long cle){
	NoeudAccident *noeud= malloc(sizeof(NoeudAccident));
	if(noeud==NULL){
		exit(1);
	}
	noeud->cle= cle;
	noeud->fg= NULL;
	noeud->fd= NULL;
	noeud->equilibre= 0;
	noeud->veh= NULL;
	return noeud;
}

// Recherche un accident dans l'AVL à partir de sa clé
NoeudAccident* recherche(NoeudAccident *a, long long cle){
	if(a == NULL){
		return NULL;
	}
	else if(a->cle == cle){
		return a;
	}
	else if(cle < a->cle){
		return recherche(a->fg, cle);
	}
	else{
		return recherche(a->fd, cle);
	}
}


NoeudAccident* rotationGauche(NoeudAccident *a){
	NoeudAccident *pivot;
	int eq_a, eq_p;
	pivot= a->fd;
	a->fd= pivot->fg;
	pivot->fg= a;
	eq_a= a->equilibre;
	eq_p= pivot->equilibre;
	a->equilibre= eq_a - max2(eq_p, 0) - 1;
	pivot->equilibre= min3(eq_a - 2, eq_a + eq_p - 2, eq_p - 1);
	a= pivot;
	return a;
}


NoeudAccident* rotationDroite(NoeudAccident *a){
	NoeudAccident *pivot;
	int eq_a, eq_p;
	pivot= a->fg;
	a->fg= pivot->fd;
	pivot->fd= a;
	eq_a= a->equilibre;
	eq_p= pivot->equilibre;
	a->equilibre= eq_a - min2(eq_p, 0) + 1;
	pivot->equilibre= max3(eq_a + 2, eq_a + eq_p + 2, eq_p + 1);
	a= pivot;
	return a;
}


NoeudAccident* doubleRotationGauche(NoeudAccident *a){
	a->fd= rotationDroite(a->fd);
	return rotationGauche(a);
}


NoeudAccident* doubleRotationDroite(NoeudAccident *a){
	a->fg= rotationGauche(a->fg);
	return rotationDroite(a);
}


NoeudAccident* equilibrerAVL(NoeudAccident *a){
	if(a->equilibre >= 2){
		if(a->fd->equilibre >= 0){
			return rotationGauche(a);
		}
		else{
			return doubleRotationGauche(a);
		}
	}
	else if(a->equilibre <= -2){
		if(a->fg->equilibre <= 0){
			return rotationDroite(a);
		}
		else{
			return doubleRotationDroite(a);
		}
	}
	return a;
}

// Insère un accident dans l'AVL
NoeudAccident* insertAVL(NoeudAccident *a, long long cle, long long id_veh, int motif, int age, int type, int genre, int graviter, int *h){
	if(a == NULL){
		*h= 1;
		NoeudAccident *nouveau= creerArbre(cle);
		NoeudVehicule *veh= ajouterVeh(nouveau, id_veh, motif);
		ajouterVictime(veh, age, type, genre, graviter);
		return nouveau;
	}
	else if(cle < a->cle){
		a->fg= insertAVL(a->fg, cle, id_veh, motif, age, type, genre, graviter, h);
		*h= -(*h);
	}
	else if(cle > a->cle){
		a->fd= insertAVL(a->fd, cle, id_veh, motif, age, type, genre, graviter, h);
	}
	else{ 	// L'accident existe déjà donc on ajoute juste le véhicule et la victime

		NoeudVehicule *veh= ajouterVeh(a, id_veh, motif);
		ajouterVictime(veh, age, type, genre, graviter);
		*h= 0;
		return a;
	}
	if(*h != 0){
		a->equilibre= a->equilibre + *h;
		a= equilibrerAVL(a);
		if(a->equilibre == 0){
		*h= 0;
	}
	else{
	*h= 1;
	}
	}
	return a;
}

// Libère la mémoire de l'AVL
void libererAVL(NoeudAccident *a){
	if(a == NULL){
		return;
	}
	libererAVL(a->fg);
	libererAVL(a->fd);
	libererVehicules(a->veh);
	free(a);
}

// Lit le fichier et remplit l'AVL
NoeudAccident* chargerAVL(char *fichier){
	FILE *f= fopen(fichier, "r");
	if(f==NULL){
		exit(1);
	}
	char temp[1000];
	fgets(temp, 999, f);
	NoeudAccident *racine= NULL;
	int annee, loc, type, graviter, genre, naissance, trajet;
	long long id_acc, id_veh;
	int h= 0;
	while(fscanf(f, "%d;%lld;%lld;%d;%d;%d;%d;%d;%d", &annee, &id_acc, &id_veh, &loc, &type, &graviter, &genre, &naissance, &trajet) == 9){
	int age= annee-naissance;
	if(age<0 || age>120){
		age= -1; //-1 si l'age n'est pas valide
	}
	long long cle= annee;
	cle= cle * 100000000 + id_acc;
	h= 0;
	racine= insertAVL(racine, cle, id_veh, trajet, age, type, genre, graviter, &h);
	}
	fclose(f);
	return racine;
}

// Affichage
void afficherAccident(NoeudAccident *a){
	if(a == NULL){
		printf("Accident introuvable\n");
		return;
	}
	NoeudVehicule *veh= a->veh;
	while(veh != NULL){
		printf("\nVehicule %lld (trajet : %d)\n", veh->id_veh, veh->motif);
		NoeudVictime *vic= veh->victimes;
		while(vic != NULL){
			printf("  - Type : %d | Genre : %d | Age : %d | Gravite : %d\n", vic->type, vic->genre, vic->age, vic->graviter);
			vic= vic->suivant;
		}
	veh= veh->suivant;
	}
}

void lancerModeCrash(char *fichier){
	NoeudAccident *racine= chargerAVL(fichier);
	if(racine == NULL){
		printf("Aucune donnee\n");
		return;
	}
	int continuer= 1; //1= continuer, 0= quitter
	while(continuer==1){
		int annee= -1; //-1 car ça force l'utilisateur à faire un choix
		printf("\nEntrez une annee (entre 2005 et 2024) : ");
		while(scanf("%d", &annee) != 1 || annee < 2005 || annee > 2024){
			while(getchar() != '\n');
			printf("Erreur veuillez taper une annee entre 2005 et 2024 : ");
		}
		long long id_acc= -1; //-1 car ça force l'utilisateur à faire un choix
		printf("Entrez l'ID de l'accident : ");
		while(scanf("%lld", &id_acc) != 1 || id_acc < 0){
			while(getchar() != '\n');
			printf("Erreur veuillez taper un ID valide : ");
		}
		long long cle= annee;
		cle= cle * 100000000 + id_acc;
		NoeudAccident *res= recherche(racine, cle);
		afficherAccident(res);
		printf("\nFaire une autre recherche ? (1: oui, 0: non, quitter) : ");
		while(scanf("%d", &continuer) != 1 || (continuer != 0 && continuer != 1)){
			while(getchar() != '\n');
			printf("Erreur ! Tape 1 (oui) ou 0 (non) : ");
		}
	}

	libererAVL(racine);
}
