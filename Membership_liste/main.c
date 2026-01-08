#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "membre.h"

static void clearStdin() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int mainMenu() {
    printf("\n=== CLUB SPORTIF (Listes Chainees) ===\n");
    printf("1. Gestion des membres\n");
    printf("2. Statistiques\n");
    printf("3. Quitter\n");
    printf("Choix: ");
    int ch;
    if (scanf("%d", &ch) != 1) { clearStdin(); return -1; }
    clearStdin();
    return ch;
}

int membresMenu() {
    printf("\n--- Gestion des membres ---\n");
    printf("1. Ajouter un membre\n");
    printf("2. Supprimer un membre\n");
    printf("3. Rechercher un membre\n");
    printf("4. Afficher tous les membres\n");
    printf("5. Retour\n");
    printf("Choix: ");
    int ch;
    if (scanf("%d", &ch) != 1) { clearStdin(); return -1; }
    clearStdin();
    return ch;
}

int main() {
    Node* head = NULL;
    int nextId = 1;

    initList(&head, &nextId);

    while (1) {
        int ch = mainMenu();

        if (ch == 1) {
            while (1) {
                int s = membresMenu();

                if (s == 1) ajouterMembre(&head, &nextId);
                else if (s == 2) {
                    printf("Entrer l'ID: ");
                    int id;
                    if (scanf("%d", &id) == 1) {
                        clearStdin();
                        if (supprimerMembre(&head, id)) printf("Supprime.\n");
                        else printf("ID introuvable.\n");
                    }
                }
                else if (s == 3) {
                    printf("Rechercher 1=ID 2=Nom: ");
                    int r;
                    if (scanf("%d", &r) == 1) {
                        clearStdin();
                        if (r == 1) {
                            printf("ID: ");
                            int id;
                            if (scanf("%d", &id) == 1) {
                                clearStdin();
                                Node* m = rechercherMembreParId(head, id);
                                if (m)
                                    printf("ID:%d | %s %s | Age:%d | Abon:%s | Paiement:%s\n",
                                           m->data.id, m->data.nom, m->data.prenom,
                                           m->data.age, m->data.abonnement, m->data.paiement);
                                else printf("Introuvable.\n");
                            }
                        } else if (r == 2) {
                            char name[NAME_LEN];
                            printf("Nom: ");
                            fgets(name, NAME_LEN, stdin);
                            size_t ln = strlen(name);
                            if (ln && name[ln-1]=='\n') name[ln-1] = '\0';
                            rechercherMembreParNom(head, name);
                        }
                    }
                }
                else if (s == 4) afficherTousLesMembres(head);
                else if (s == 5) break;
                else printf("Choix invalide.\n");
            }
        }

        else if (ch == 2) afficherStats(head);

        else if (ch == 3) {
            printf("Bye.\n");
            break;
        }

        else printf("Choix invalide.\n");
    }

    return 0;
}
