#ifndef MEMBRE_H
#define MEMBRE_H

#include <stdbool.h>

#define NAME_LEN 50
#define SUBS_LEN 10
#define PAY_LEN 10

typedef struct {
    int id;
    char nom[NAME_LEN];
    char prenom[NAME_LEN];
    int age;
    char abonnement[SUBS_LEN];
    char paiement[PAY_LEN];
} Membre;

typedef struct Node {
    Membre data;
    struct Node* next;
} Node;

void initList(Node** head, int* nextId);
void ajouterMembre(Node** head, int* nextId);
bool supprimerMembre(Node** head, int id);
Node* rechercherMembreParId(Node* head, int id);
void rechercherMembreParNom(Node* head, const char* nom);
void modifierMembre(Node* head, int id);
void afficherTousLesMembres(Node* head);
void afficherStats(Node* head);

#endif

