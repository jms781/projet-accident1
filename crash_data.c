#include "crash_data.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>



void add_victim(VehicleNode *vehicle, int age, int user_type, int gender, int severity) {
    VictimNode *new_victim = malloc(sizeof(VictimNode));
    if (!new_victim) {
        perror("Erreur d'allocation memoire (VictimNode)");
        exit(EXIT_FAILURE);
    }

    new_victim->age = age;
    new_victim->user_type = user_type;
    new_victim->gender = gender;
    new_victim->severity = severity;

    // Insertion en tete : O(1)
    new_victim->next = vehicle->victims;
    vehicle->victims = new_victim;
}



VehicleNode *get_or_add_vehicle(CrashNode *crash, const char *vehicle_id, int purpose) {
    VehicleNode *curr = crash->vehicles;
    while (curr != NULL) {
        if (strcmp(curr->vehicle_id, vehicle_id) == 0) {
            return curr;
        }
        curr = curr->next;
    }

    VehicleNode *new_vehicle = malloc(sizeof(VehicleNode));
    if (!new_vehicle) {
        perror("Erreur d'allocation memoire (VehicleNode)");
        exit(EXIT_FAILURE);
    }

    strncpy(new_vehicle->vehicle_id, vehicle_id, sizeof(new_vehicle->vehicle_id) - 1);
    new_vehicle->vehicle_id[sizeof(new_vehicle->vehicle_id) - 1] = '\0';
    new_vehicle->purpose = purpose;
    new_vehicle->victims = NULL;

    // Insertion en tete : O(1)
    new_vehicle->next = crash->vehicles;
    crash->vehicles = new_vehicle;

    return new_vehicle;
}





void free_victims(VictimNode *head) {
    VictimNode *tmp;
    while (head != NULL) {
        tmp = head;
        head = head->next;
        free(tmp);
    }
}

void free_vehicles(VehicleNode *head) {
    VehicleNode *tmp;
    while (head != NULL) {
        tmp = head;
        head = head->next;
        free_victims(tmp->victims);
        free(tmp);
    }
}























int avl_height(const CrashNode *node) {
    return node ? node->height : 0;
}

int max_int(int a, int b) {
    return (a > b) ? a : b;
}

void update_height(CrashNode *node) {
    if (node) {
        node->height = 1 + max_int(avl_height(node->left), avl_height(node->right));
    }
}

int get_balance(const CrashNode *node) {
    return node ? avl_height(node->left) - avl_height(node->right) : 0;
}

CrashNode *rotate_right(CrashNode *y) {
    CrashNode *x = y->left;
    CrashNode *t2 = x->right;

    x->right = y;
    y->left = t2;

    update_height(y);
    update_height(x);

    return x;
}

CrashNode *rotate_left(CrashNode *x) {
    CrashNode *y = x->right;
    CrashNode *t2 = y->left;

    y->left = x;
    x->right = t2;

    update_height(x);
    update_height(y);

    return y;
}

CrashNode *create_crash_node(long long key) {
    CrashNode *node = calloc(1, sizeof(CrashNode));
    if (!node) {
        perror("Erreur d'allocation memoire (CrashNode)");
        exit(EXIT_FAILURE);
    }
    node->key = key;
    node->height = 1;
    node->left = NULL;
    node->right = NULL;
    node->vehicles = NULL;
    return node;
}

CrashNode *insert_crash_record(CrashNode *node, long long key,
                               const char *vehicle_id, int purpose,
                               int age, int user_type,
                               int gender, int severity) {
    if (node == NULL) {
        CrashNode *new_node = create_crash_node(key);
        VehicleNode *veh = get_or_add_vehicle(new_node, vehicle_id, purpose);
        add_victim(veh, age, user_type, gender, severity);
        return new_node;
    }

    if (key < node->key) {
        node->left = insert_crash_record(node->left, key, vehicle_id, purpose,
                                         age, user_type, gender, severity);
    } else if (key > node->key) {
        node->right = insert_crash_record(node->right, key, vehicle_id, purpose,
                                          age, user_type, gender, severity);
    } else {
        VehicleNode *veh = get_or_add_vehicle(node, vehicle_id, purpose);
        add_victim(veh, age, user_type, gender, severity);
        return node;
    }

    update_height(node);
    int balance = get_balance(node);

    // Gauche-Gauche
    if (balance > 1 && key < node->left->key) {
        return rotate_right(node);
    }

    // Droite-Droite
    if (balance < -1 && key > node->right->key) {
        return rotate_left(node);
    }

    // Gauche-Droite
    if (balance > 1 && key > node->left->key) {
        node->left = rotate_left(node->left);
        return rotate_right(node);
    }

    // Droite-Gauche
    if (balance < -1 && key < node->right->key) {
        node->right = rotate_right(node->right);
        return rotate_left(node);
    }

    return node;
}

const CrashNode *search_crash_node(const CrashNode *root, long long key) {
    const CrashNode *curr = root;
    while (curr != NULL) {
        if (key == curr->key) {
            return curr;
        } else if (key < curr->key) {
            curr = curr->left;
        } else {
            curr = curr->right;
        }
    }
    return NULL;
}

void free_crash_avl(CrashNode *root) {
    if (root == NULL) {
        return;
    }
    free_crash_avl(root->left);
    free_crash_avl(root->right);
    free_vehicles(root->vehicles);
    free(root);
}
