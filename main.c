#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX 100

// 0. Structure adaptée aux colonnes de ton fichier CSV
typedef struct {
    char id[20];
    char nom[100];
    char adresse[150];
    char ville[50];
    int etat; // 1 = OUVERT, 0 = FERME/AUTRE
    int placesDisponibles;
    int capacite;
} Parking;

// --- PROTOTYPES ---
int lesparkings(Parking p[], const char* nomFichier);
void afficheparking(Parking p[], int nb, const char* id);
void afficheparkings(Parking p[], int nb);
void sortieParking(Parking p[], int nb, const char* id, const char* plaque, int heuresPassees);
void suiviclient(const char* plaque, float montant);
void mettreAJourOccupation(Parking p[], int nb, const char* id, int entree);
int modeAdministrateur();
int verifierPlacesDisponibles(Parking p[], int nb, const char* id);
void sauvegarderEtatParking(Parking p[], int nb, const char* nomFichier);

// --- PROGRAMME PRINCIPAL ---
int main() {
    Parking p[MAX];
    int nbParkings = lesparkings(p, "parking-metropole.csv");
    int choix;
    char idTest[20], plaque[20];

    if (nbParkings == 0) {
        printf("Erreur : Impossible de lire le fichier ou fichier vide.\n");
        return 1;
    }

    do {
        printf("\n=== GESTION DES PARKINGS LILLOIS ===\n");
        printf("1. Afficher la liste de tous les parkings\n");
        printf("2. Rechercher un parking par son ID\n");
        printf("3. Enregistrer l'entree d'un vehicule\n");
        printf("4. Enregistrer la sortie d'un vehicule\n");
        printf("5. Mode Administrateur\n");
        printf("0. Quitter et sauvegarder les modifications\n");
        printf("Choix : ");
        scanf("%d", &choix);

        switch(choix) {
            case 1: 
                afficheparkings(p, nbParkings); 
                break;
            case 2:
                printf("Entrez l'identifiant (ex: LIL0003) : "); scanf("%s", idTest);
                afficheparking(p, nbParkings, idTest);
                break;
            case 3:
                printf("ID du parking : "); scanf("%s", idTest);
                if(verifierPlacesDisponibles(p, nbParkings, idTest) == 0) {
                    mettreAJourOccupation(p, nbParkings, idTest, 1);
                    printf("Entree validee. Une place a ete retiree.\n");
                } else {
                    printf("Action impossible : Parking plein ou introuvable.\n");
                }
                break;
            case 4:
                printf("ID du parking : "); scanf("%s", idTest);
                printf("Plaque d'immatriculation : "); scanf("%s", plaque);
                // On simule une sortie après 2h pour le test
                mettreAJourOccupation(p, nbParkings, idTest, 0);
                sortieParking(p, nbParkings, idTest, plaque, 2);
                break;
            case 5:
                if(modeAdministrateur()) {
                    printf("Acces Admin accorde. Mode edition active.\n");
                    // Possibilité d'ajouter des fonctions d'édition ici
                }
                break;
            case 0:
                sauvegarderEtatParking(p, nbParkings, "parking-metropole.csv");
                printf("Donnees sauvegardees. Fin du programme.\n");
                break;
            default: 
                printf("Option invalide.\n");
        }
    } while(choix != 0);

    return 0;
}

// --- IMPLEMENTATION DES FONCTIONS ---

// 1. Lecture du fichier CSV (Format: Identifiant;Nom;Adresse;Ville;Etat;Dispo;Capacite)
int lesparkings(Parking p[], const char* nomFichier) {
    FILE* f = fopen(nomFichier, "r");
    if (!f) return 0;
    
    char ligne[512];
    int i = 0;
    fgets(ligne, 512, f); // Sauter l'entête
    
    while(fgets(ligne, 512, f) && i < MAX) {
        char etatTxt[20];
        // Lecture selon le format de ton image
        sscanf(ligne, "%[^;];%[^;];%[^;];%[^;];%[^;];%d;%d", 
               p[i].id, p[i].nom, p[i].adresse, p[i].ville, etatTxt, &p[i].placesDisponibles, &p[i].capacite);
        
        if(strcmp(etatTxt, "OUVERT") == 0) p[i].etat = 1; else p[i].etat = 0;
        i++;
    }
    fclose(f);
    return i;
}

// 2. Afficher un parking spécifique
void afficheparking(Parking p[], int nb, const char* id) {
    for(int i = 0; i < nb; i++) {
        if(strcmp(p[i].id, id) == 0) {
            printf("\n--- Details du Parking %s ---\n", p[i].id);
            printf("Nom      : %s\n", p[i].nom);
            printf("Adresse  : %s, %s\n", p[i].adresse, p[i].ville);
            printf("Places   : %d / %d\n", p[i].placesDisponibles, p[i].capacite);
            printf("Statut   : %s\n", p[i].etat ? "OUVERT" : "FERME");
            return;
        }
    }
    printf("Aucun parking trouve avec l'ID %s.\n", id);
}

// 3. Afficher la liste complète
void afficheparkings(Parking p[], int nb) {
    printf("\n%-10s | %-25s | %-10s\n", "ID", "NOM", "DISPO");
    printf("--------------------------------------------------\n");
    for(int i = 0; i < nb; i++) {
        printf("%-10s | %-25.25s | %d/%d\n", p[i].id, p[i].nom, p[i].placesDisponibles, p[i].capacite);
    }
}

// 4. Gestion de la sortie et prix
void sortieParking(Parking p[], int nb, const char* id, const char* plaque, int heuresPassees) {
    float tarifHoraire = 1.80; // Tarif par heure
    float total = heuresPassees * tarifHoraire;
    printf("\nFacture pour le vehicule %s :\n", plaque);
    printf("Temps : %d heures | Total : %.2f euros\n", heuresPassees, total);
    suiviclient(plaque, total);
}

// 5. Suivi des clients dans un fichier texte
void suiviclient(const char* plaque, float montant) {
    FILE* f = fopen("suivi_clients.txt", "a");
    if(f) {
        fprintf(f, "Vehicule: %s | Montant paye: %.2f EUR\n", plaque, montant);
        fclose(f);
    }
}

// 6. Mise à jour des places
void mettreAJourOccupation(Parking p[], int nb, const char* id, int entree) {
    for(int i = 0; i < nb; i++) {
        if(strcmp(p[i].id, id) == 0) {
            if(entree == 1 && p[i].placesDisponibles > 0) p[i].placesDisponibles--;
            else if (entree == 0 && p[i].placesDisponibles < p[i].capacite) p[i].placesDisponibles++;
        }
    }
}

// 7. Verification Admin
int modeAdministrateur() {
    char code[10];
    printf("Entrez le code secret : ");
    scanf("%s", code);
    if(strcmp(code, "admin2024") == 0) return 1;
    printf("Code incorrect.\n");
    return 0;
}

// 8. Verification disponibilite
int verifierPlacesDisponibles(Parking p[], int nb, const char* id) {
    for(int i = 0; i < nb; i++) {
        if(strcmp(p[i].id, id) == 0) {
            return (p[i].placesDisponibles <= 0) ? 1 : 0;
        }
    }
    return 1; // Par defaut plein si non trouve
}

// 9. Sauvegarde dans le CSV
void sauvegarderEtatParking(Parking p[], int nb, const char* nomFichier) {
    FILE* f = fopen(nomFichier, "w");
    if(f) {
        // Re-ecriture de l'entete
        fprintf(f, "Identifiant;Nom;Adresse;Ville;Etat;Places disponibles;Capacite max\n");
        for(int i = 0; i < nb; i++) {
            fprintf(f, "%s;%s;%s;%s;%s;%d;%d\n", 
                    p[i].id, p[i].nom, p[i].adresse, p[i].ville, 
                    p[i].etat ? "OUVERT" : "FERME", 
                    p[i].placesDisponibles, p[i].capacite);
        }
        fclose(f);
    }
}
