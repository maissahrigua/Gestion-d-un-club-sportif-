#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "membre.h"

void afficherMenuPrincipal() {
    printf("\n========= MENU PRINCIPAL =========\n");
    printf("1. Gestion des membres\n");
    printf("2. Statistiques\n");
    printf("3. Quitter\n");
    printf("=================================\n");
    printf("Votre choix : ");
}

void afficherMenuGestion() {
    printf("\n------- GESTION DES MEMBRES -------\n");
    printf("1. Ajouter un membre\n");
    printf("2. Supprimer un membre\n");
    printf("3. Rechercher un membre\n");
    printf("4. Afficher tous les membres\n");
    printf("5. Retour au menu principal\n");
    printf("-------------------------------------\n");
    printf("Votre choix : ");
}

void ajouterMembre(Membre tab[], int *n) {
    if (*n >= MAX) {
        printf("❌ Le tableau est plein.\n");
        return;
    }

    Membre m;
    m.id = *n + 1;

    printf("Nom : ");
    scanf("%s", m.nom);

    printf("Prénom : ");
    scanf("%s", m.prenom);

    printf("Age : ");
    scanf("%d", &m.age);

    printf("Type d'abonnement (Mensuel/Annuel) : ");
    scanf("%s", m.abonnement);

    printf("Etat de paiement (Paye/Non) : ");
    scanf("%s", m.paiement);

    tab[*n] = m;
    (*n)++;

    printf("✔ Membre ajouté avec succès ! ID = %d\n", m.id);
}

void afficherMembres(Membre tab[], int n) {
    if (n == 0) {
        printf("Aucun membre enregistré.\n");
        return;
    }

    printf("\n--- Liste des membres ---\n");
    for (int i = 0; i < n; i++) {
        printf("ID: %d | %s %s | %d ans | %s | Paiement: %s\n",
               tab[i].id, tab[i].nom, tab[i].prenom, tab[i].age,
               tab[i].abonnement, tab[i].paiement);
    }
}

int rechercherMembreParID(Membre tab[], int n, int id) {
    for (int i = 0; i < n; i++) {
        if (tab[i].id == id)
            return i;
    }
    return -1;
}

int rechercherMembreParNom(Membre tab[], int n, char nom[]) {
    for (int i = 0; i < n; i++) {
        if (strcmp(tab[i].nom, nom) == 0)
            return i;
    }
    return -1;
}

void supprimerMembre(Membre tab[], int *n) {
    int id;
    printf("ID du membre à supprimer : ");
    scanf("%d", &id);

    int pos = rechercherMembreParID(tab, *n, id);

    if (pos == -1) {
        printf("❌ Aucun membre trouvé avec cet ID.\n");
        return;
    }

    for (int i = pos; i < (*n) - 1; i++) {
        tab[i] = tab[i + 1];
        tab[i].id = i + 1;
    }

    (*n)--;

    printf("✔ Membre supprimé.\n");
}

void afficherStats(Membre tab[], int n) {
    if (n == 0) {
        printf("Aucune donnée pour calculer les statistiques.\n");
        return;
    }

    int total = n;
    int annuel = 0;
    int sumAge = 0;

    for (int i = 0; i < n; i++) {
        if (strcmp(tab[i].abonnement, "Annuel") == 0) annuel++;
        sumAge += tab[i].age;
    }

    double pourcentageAnnuel = (annuel * 100.0) / total;
    double moyenneAge = sumAge / (double)total;

    printf("\n=== Statistiques du club ===\n");
    printf("Nombre total de membres: %d\n", total);
    printf("Pourcentage des abonnements annuels: %.2f%%\n", pourcentageAnnuel);
    printf("Age moyen des membres: %.2f\n", moyenneAge);
}
