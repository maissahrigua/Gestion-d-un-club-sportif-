#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "membre.h"

int main() {
    Membre tab[MAX];
    int n = 0;
    int choix, choixGestion;

    while (1) {
        afficherMenuPrincipal();
        scanf("%d", &choix);

        switch (choix) {
            case 1:
                do {
                    afficherMenuGestion();
                    scanf("%d", &choixGestion);

                    switch (choixGestion) {
                        case 1:
                            ajouterMembre(tab, &n);
                            break;

                        case 2:
                            supprimerMembre(tab, &n);
                            break;

                        case 3: {
                            int type;
                            printf("1. Rechercher par ID\n2. Rechercher par nom\n");
                            scanf("%d", &type);

                            if (type == 1) {
                                int id;
                                printf("ID : ");
                                scanf("%d", &id);
                                int pos = rechercherMembreParID(tab, n, id);

                                if (pos == -1) printf("Membre introuvable.\n");
                                else {
                                    Membre m = tab[pos];
                                    printf("ID: %d | %s %s | %d ans | %s | Paiement: %s\n",
                                           m.id, m.nom, m.prenom, m.age,
                                           m.abonnement, m.paiement);
                                }
                            } else {
                                char nom[30];
                                printf("Nom : ");
                                scanf("%s", nom);
                                int pos = rechercherMembreParNom(tab, n, nom);

                                if (pos == -1) printf("Membre introuvable.\n");
                                else {
                                    Membre m = tab[pos];
                                    printf("ID: %d | %s %s | %d ans | %s | Paiement: %s\n",
                                           m.id, m.nom, m.prenom, m.age,
                                           m.abonnement, m.paiement);
                                }
                            }
                        } break;

                        case 4:
                            afficherMembres(tab, n);
                            break;

                        case 5:
                            break;

                        default:
                            printf("Choix invalide.\n");
                    }

                } while (choixGestion != 5);
                break;

            case 2:
                afficherStats(tab, n);
                break;

            case 3:
                printf("Au revoir !\n");
                exit(0);

            default:
                printf("Choix invalide.\n");
        }
    }

    return 0;
}
