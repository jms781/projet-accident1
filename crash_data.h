
#include <stdio.h>
#include <stdlib.h>
#include <string.h>



// 1. Etage du bas : une victime liée à un véhicule
typedef struct VictimNode {
    int age;                  // Age au moment de l'accident (year - birth_year)
    int user_type;            // 1 = conducteur, 2 = passager, 3 = pieton
    int gender;               // 1 = masculin, 2 = feminin, autre = non releve
    int severity;             // 1 = indemne, 2 = tue, 3 = blesse grave, 4 = blesse leger
    struct VictimNode *next;  // Victime suivante dans ce vehicule
} VictimNode;





// 2. Etage du milieu : un véhicule impliqué dans l'accident
typedef struct VehicleNode {
    char vehicle_id[7];       // Identifiant du vehicule (ex : "A01", "B02") + '\0'
    int purpose;              // Type de trajet (-1/0 = non renseigne, 1 = domicile-travail, etc.)
    VictimNode *victims;      // Liste chainee des victimes de ce vehicule
    struct VehicleNode *next; // Vehicule suivant dans l'accident
} VehicleNode;






// 3. Etage du haut : un noeud de l'AVL représentant un accident
typedef struct CrashNode {
    long long key;            // Cle = year + collision_id (ex : 200500000001)
    int height;               // Hauteur du noeud pour l'equilibrage de l'AVL
    VehicleNode *vehicles;    // Liste chainee des vehicules de l'accident
    struct CrashNode *left;   // Fils gauche dans l'AVL
    struct CrashNode *right;  // Fils droit dans l'AVL
} CrashNode;

int run_crash_data(const char *filename);

#endif
