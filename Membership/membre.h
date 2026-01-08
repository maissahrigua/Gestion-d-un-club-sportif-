#ifndef MEMBRE_H
#define MEMBRE_H

#define MAX 100

typedef struct {
    int id;
    char nom[30];
    char prenom[30];
    int age;
    char abonnement[10];
    char paiement[10];
} Membre;

void afficherMenuPrincipal();
void afficherMenuGestion();

void ajouterMembre(Membre tab[], int *n);
void afficherMembres(Membre tab[], int n);
int rechercherMembreParID(Membre tab[], int n, int id);
int rechercherMembreParNom(Membre tab[], int n, char nom[]);
void supprimerMembre(Membre tab[], int *n);
void afficherStats(Membre tab[], int n);

#endif
