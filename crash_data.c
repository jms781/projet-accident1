#include "crash_data.h"




void ajouterVictime(NoeudVehicule *veh, int age, int type, int genre, int graviter) {
    NoeudVictime *nouvelle_victime = malloc(sizeof(NoeudVictime));
    if (nouvelle_victime == NULL) {
        printf("Erreur memoire\n");
        exit(1);
    }

    nouvelle_victime->age = age;
    nouvelle_victime->type = type;
    nouvelle_victime->genre = genre;
    nouvelle_victime->graviter = graviter;

    nouvelle_victime->suivant = veh->victimes;
    veh->victimes = nouvelle_victime;
}



NoeudVehicule *ajouterVeh(NoeudAccident *accident, long long id_veh, int motif) {
    NoeudVehicule *temp = accident->veh;
    while (temp != NULL) {
        if (temp->id_veh == id_veh) {
            return temp;
        }
        temp = temp->suivant;
    }

    NoeudVehicule *nouveau_veh = malloc(sizeof(NoeudVehicule));
    if (nouveau_veh == NULL) {
        printf("Erreur memoire\n");
        exit(1);
    }

    nouveau_veh->id_veh = id_veh;
    nouveau_veh->motif = motif;
    nouveau_veh->victimes = NULL;

    nouveau_veh->suivant = accident->veh;
    accident->veh = nouveau_veh;

    return nouveau_veh;
}



void libererVictimes(NoeudVictime *tete) {
    NoeudVictime *temp;
    while (tete != NULL) {
        temp = tete;
        tete = tete->suivant;
        free(temp);
    }
}


void libererVehicules(NoeudVehicule *tete) {
    NoeudVehicule *temp;
    while (tete != NULL) {
        temp = tete;
        tete = tete->suivant;
        libererVictimes(temp->victimes);
        free(temp);
    }
}




int max2(int a, int b) {
    if (a > b) {
        return a;
    } 
    else {
        return b;
    }
}

int min2(int a, int b) {
    if (a < b) {
        return a;
    } 
    else {
        return b;
    }
}

int max3(int a, int b, int c) {
    if (a >= b && a >= c) {
        return a;
    } 
    else if (b >= a && b >= c) {
        return b;
    } 
    else {
        return c;
    }
}

int min3(int a, int b, int c) {
    if (a <= b && a <= c) {
        return a;
    } 
    else if (b <= a && b <= c) {
        return b;
    } 
    else {
        return c;
    }
}







NoeudAccident *creerArbre(long long cle) {
    NoeudAccident *noeud = malloc(sizeof(NoeudAccident));
    if (noeud == NULL) {
        printf("Erreur memoire\n");
        exit(1);
    }
    noeud->cle = cle;
    noeud->fg = NULL;
    noeud->fd = NULL;
    noeud->equilibre = 0;
    noeud->veh = NULL;
    return noeud;
}




NoeudAccident *recherche(NoeudAccident *a, long long cle) {
    if (a == NULL) {
        return NULL;
    } else if (a->cle == cle) {
        return a;
    } else if (cle < a->cle) {
        return recherche(a->fg, cle);
    } else {
        return recherche(a->fd, cle);
    }
}



NoeudAccident *rotationGauche(NoeudAccident *a) {
    NoeudAccident *pivot;
    int eq_a, eq_p;

    pivot = a->fd;
    a->fd = pivot->fg;
    pivot->fg = a;

    eq_a = a->equilibre;
    eq_p = pivot->equilibre;

    a->equilibre = eq_a - max2(eq_p, 0) - 1;
    pivot->equilibre = min3(eq_a - 2, eq_a + eq_p - 2, eq_p - 1);

    a = pivot;
    return a;
}



NoeudAccident *rotationDroite(NoeudAccident *a) {
    NoeudAccident *pivot;
    int eq_a, eq_p;

    pivot = a->fg;
    a->fg = pivot->fd;
    pivot->fd = a;

    eq_a = a->equilibre;
    eq_p = pivot->equilibre;

    a->equilibre = eq_a - min2(eq_p, 0) + 1;
    pivot->equilibre = max3(eq_a + 2, eq_a + eq_p + 2, eq_p + 1);

    a = pivot;
    return a;
}


NoeudAccident *doubleRotationGauche(NoeudAccident *a) {
    a->fd = rotationDroite(a->fd);
    return rotationGauche(a);
}


NoeudAccident *doubleRotationDroite(NoeudAccident *a) {
    a->fg = rotationGauche(a->fg);
    return rotationDroite(a);
}


NoeudAccident *equilibrerAVL(NoeudAccident *a) {
    if (a->equilibre >= 2) {
        if (a->fd->equilibre >= 0) {
            return rotationGauche(a);
        } else {
            return doubleRotationGauche(a);
        }
    } else if (a->equilibre <= -2) {
        if (a->fg->equilibre <= 0) {
            return rotationDroite(a);
        } else {
            return doubleRotationDroite(a);
        }
    }
    return a;
}






NoeudAccident *insertAVL(NoeudAccident *a, long long cle,
                            long long id_veh, int motif,
                            int age, int type, int genre, int graviter,
                            int *h) {
    if (a == NULL) {
        *h = 1;
        NoeudAccident *nouveau = creerArbre(cle);
        NoeudVehicule *veh = ajouterVeh(nouveau, id_veh, motif);
        ajouterVictime(veh, age, type, genre, graviter);
        return nouveau;
    } else if (cle < a->cle) {
        a->fg = insertAVL(a->fg, cle, id_veh, motif, age, type, genre, graviter, h);
        *h = -(*h);
    } else if (cle > a->cle) {
        a->fd = insertAVL(a->fd, cle, id_veh, motif, age, type, genre, graviter, h);
    } else {
        // L'accident existe deja : on ajoute le vehicule/la victime sans changer la hauteur
        NoeudVehicule *veh = ajouterVeh(a, id_veh, motif);
        ajouterVictime(veh, age, type, genre, graviter);
        *h = 0;
        return a;
    }

    if (*h != 0) {
        a->equilibre = a->equilibre + *h;
        a = equilibrerAVL(a);
        if (a->equilibre == 0) {
            *h = 0;
        } else {
            *h = 1;
        }
    }
    return a;
}





void libererAVL(NoeudAccident *a) {
    if (a == NULL) {
        return;
    }
    libererAVL(a->fg);
    libererAVL(a->fd);
    libererVehicules(a->veh);
    free(a);
}




NoeudAccident *chargerAVL(const char *nom_fichier) {
    FILE *f = fopen("cy_crash_tech_big_shuffled.csv", "r");
    if (f == NULL) {
        exit(1);
    }

    char temp[1000];
    fgets(temp, 999, f);

    NoeudAccident *racine = NULL;
    int annee, loc, type, graviter, genre, naissance, trajet;
    long long id_acc, id_veh;
    int h = 0;

    while (fscanf(f, "%d;%lld;%lld;%d;%d;%d;%d;%d;%d",
                  &annee, &id_acc, &id_veh, &loc, &type, &graviter, &genre, &naissance, &trajet) == 9) {
        int age = annee - naissance;
        if (age < 0 || age > 120) {
            age = -1; // Age non renseigne, mais on garde la victime dans l'accident
        }

        long long cle = (long long)annee * 100000000LL + id_acc;
        h = 0;
        racine = insertAVL(racine, cle, id_veh, trajet, age, type, genre, graviter, &h);
    }

    fclose(f);
    return racine;
}




void afficherAccident(NoeudAccident *a) {
    if (a == NULL) {
        printf("Accident introuvable.\n");
        return;
    }

    NoeudVehicule *veh = a->veh;
    while (veh != NULL) {
        printf("\nVehicule %lld (trajet : %d)\n", veh->id_veh, veh->motif);

        NoeudVictime *vic = veh->victimes;
        while (vic != NULL) {
            printf("  - Type : %d | Genre : %d | Age : %d | Gravite : %d\n",
                   vic->type, vic->genre, vic->age, vic->graviter);
            vic = vic->suivant;
        }
        veh = veh->suivant;
    }
}




void lancerModeCrash() {
    NoeudAccident *racine = chargerAVL("cy_crash_tech_big_shuffled.csv");
    if (racine == NULL) {
        return;
    }

    int annee;
    long long id_acc;

    while (1) {
        printf("\nAnnee (0 pour quitter) : ");
        while (scanf("%d", &annee) != 1) {
            while (getchar() != '\n');
            printf("Erreur ! Entrez une annee valide (ou 0 pour quitter) : ");
        }
        while (getchar() != '\n');

        if (annee == 0) {
            break;
        }

        printf("ID de l'accident : ");
        while (scanf("%lld", &id_acc) != 1) {
            while (getchar() != '\n');
            printf("Erreur ! Entrez un ID d'accident valide : ");
        }
        while (getchar() != '\n');

        long long cle = (long long)annee * 100000000LL + id_acc;
        NoeudAccident *res = recherche(racine, cle);
        afficherAccident(res);
    }

    libererAVL(racine);
}




  
