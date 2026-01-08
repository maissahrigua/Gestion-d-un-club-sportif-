#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "membre.h"

static void readLine(char *buffer, int size) {
    if (fgets(buffer, size, stdin)) {
        size_t ln = strlen(buffer);
        if (ln > 0 && buffer[ln-1] == '\n') buffer[ln-1] = '\0';
    }
}

void initList(Node** head, int* nextId) {
    *head = NULL;
    *nextId = 1;
}

void ajouterMembre(Node** head, int* nextId) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    if (!newNode) {
        printf("Erreur memoire.\n");
        return;
    }

    newNode->data.id = (*nextId)++;

    printf("Nom: ");
    readLine(newNode->data.nom, NAME_LEN);

    printf("Prenom: ");
    readLine(newNode->data.prenom, NAME_LEN);

    char tmp[20];
    while (1) {
        printf("Age: ");
        readLine(tmp, sizeof(tmp));
        int a = atoi(tmp);
        if (a > 0 && a < 120) { newNode->data.age = a; break; }
        printf("Age invalide. Reessayer.\n");
    }

    while (1) {
        printf("Abonnement (1 = Mensuel, 2 = Annuel): ");
        readLine(tmp, sizeof(tmp));
        if (strcmp(tmp, "1") == 0) { strcpy(newNode->data.abonnement, "Mensuel"); break; }
        if (strcmp(tmp, "2") == 0) { strcpy(newNode->data.abonnement, "Annuel"); break; }
        printf("Choix invalide.\n");
    }

    while (1) {
        printf("Etat paiement (1 = Paye, 2 = Non paye): ");
        readLine(tmp, sizeof(tmp));
        if (strcmp(tmp, "1") == 0) { strcpy(newNode->data.paiement, "Paye"); break; }
        if (strcmp(tmp, "2") == 0) { strcpy(newNode->data.paiement, "Non paye"); break; }
        printf("Choix invalide.\n");
    }

    newNode->next = *head;
    *head = newNode;

    printf("Membre ajoute (ID = %d).\n", newNode->data.id);
}

bool supprimerMembre(Node** head, int id) {
    Node* curr = *head;
    Node* prev = NULL;

    while (curr) {
        if (curr->data.id == id) {
            if (prev) prev->next = curr->next;
            else *head = curr->next;
            free(curr);
            return true;
        }
        prev = curr;
        curr = curr->next;
    }

    return false;
}

Node* rechercherMembreParId(Node* head, int id) {
    Node* curr = head;
    while (curr) {
        if (curr->data.id == id) return curr;
        curr = curr->next;
    }
    return NULL;
}

void rechercherMembreParNom(Node* head, const char* nom) {
    int found = 0;
    Node* curr = head;

    while (curr) {
        if (strcasecmp(curr->data.nom, nom) == 0) {
            Membre* m = &curr->data;
            printf("ID:%d | %s %s | Age:%d | Abon:%s | Paiement:%s\n",
                   m->id, m->nom, m->prenom, m->age, m->abonnement, m->paiement);
            found++;
        }
        curr = curr->next;
    }

    if (!found) printf("Aucun membre avec ce nom.\n");
}

void modifierMembre(Node* head, int id) {
    Node* n = rechercherMembreParId(head, id);
    if (!n) {
        printf("ID introuvable.\n");
        return;
    }

    Membre* m = &n->data;
    char tmp[50];

    printf("Nom (%s) : ", m->nom);
    readLine(tmp, sizeof(tmp));
    if (strlen(tmp) > 0) strcpy(m->nom, tmp);

    printf("Prenom (%s) : ", m->prenom);
    readLine(tmp, sizeof(tmp));
    if (strlen(tmp) > 0) strcpy(m->prenom, tmp);

    printf("Age (%d) : ", m->age);
    readLine(tmp, sizeof(tmp));
    if (strlen(tmp) > 0) {
        int a = atoi(tmp);
        if (a > 0 && a < 120) m->age = a;
    }

    printf("Abonnement 1=Mensuel 2=Annuel (%s) : ", m->abonnement);
    readLine(tmp, sizeof(tmp));
    if (strcmp(tmp, "1") == 0) strcpy(m->abonnement, "Mensuel");
    else if (strcmp(tmp, "2") == 0) strcpy(m->abonnement, "Annuel");

    printf("Paiement 1=Paye 2=Non paye (%s) : ", m->paiement);
    readLine(tmp, sizeof(tmp));
    if (strcmp(tmp, "1") == 0) strcpy(m->paiement, "Paye");
    else if (strcmp(tmp, "2") == 0) strcpy(m->paiement, "Non paye");

    printf("Membre modifie.\n");
}

void afficherTousLesMembres(Node* head) {
    if (!head) {
        printf("Aucun membre.\n");
        return;
    }

    Node* curr = head;
    while (curr) {
        Membre* m = &curr->data;
        printf("ID:%d | %s %s | Age:%d | Abon:%s | Paiement:%s\n",
               m->id, m->nom, m->prenom, m->age, m->abonnement, m->paiement);
        curr = curr->next;
    }
}

void afficherStats(Node* head) {
    if (!head) {
        printf("Aucune donnee.\n");
        return;
    }

    int total = 0;
    int annual = 0;
    int sumAge = 0;

    Node* curr = head;
    while (curr) {
        total++;
        if (strcasecmp(curr->data.abonnement, "Annuel") == 0) annual++;
        sumAge += curr->data.age;
        curr = curr->next;
    }

    printf("Total membres: %d\n", total);
    printf("Pourcentage annuel: %.2f%%\n", (annual * 100.0) / total);
    printf("Age moyen: %.2f\n", sumAge / (double)total);
}

