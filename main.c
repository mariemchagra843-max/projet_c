#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#define FICHIER_TARIFS        "tarifs.txt"
#define FICHIER_RESERVATIONS  "reservations.txt"
struct Salle {
    char   nom[30];
    int    capacite;
    double tarif_horaire;
    char   equipements[100];
};
struct Reservation {
    int    id;
    char   nom_client[50];
    char   salle[30];
    char   date[11];
    char   heure_debut[6];
    char   heure_fin[6];
    int    nombre_personnes;
    double tarif;
    char   statut[12];
};
struct Salle salles[20];
int nb_salles = 0;
struct Reservation  reservations[500];
int nb_reservations = 0;
double taux_tva = 0.19;
void remplacer_caractere(char texte[], char ancien, char nouveau) {
    int i;
    for (i = 0; texte[i] != '\0'; i++) {
        if (texte[i] == ancien) {
            texte[i] = nouveau;
        }
    }
}
void en_minuscules(char source[], char destination[]) {
    int i;
    for (i = 0; source[i] != '\0'; i++) {
        destination[i] = tolower((unsigned char) source[i]);
    }
    destination[i] = '\0';
}
void lire_texte(char question[], char resultat[], int taille) {
    char ligne[200];
    int longueur;

    printf("%s", question);
    if (fgets(ligne, 200, stdin) == NULL) {
        printf("\n");
        exit(0);
    }
    longueur = strlen(ligne);
    if (longueur > 0 && ligne[longueur - 1] == '\n') {
        ligne[longueur - 1] = '\0';
    }
    strncpy(resultat, ligne, taille - 1);
    resultat[taille - 1] = '\0';
}
int lire_entier(char question[]) {
    char ligne[100];
    int nombre;

    while (1) {
        lire_texte(question, ligne, 100);
        if (sscanf(ligne, "%d", &nombre) == 1) {
            return nombre;
        }
        printf("Erreur : entrez un nombre entier.\n");
    }
}
double lire_decimal(char question[]) {
    char ligne[100];
    double nombre;

    while (1) {
        lire_texte(question, ligne, 100);
        remplacer_caractere(ligne, ',', '.');
        if (sscanf(ligne, "%lf", &nombre) == 1) {
            return nombre;
        }
        printf("Erreur : entrez un nombre (ex : 25.500).\n");
    }
}
int heure_valide(char heure[]) {
    int h,m;
    if (strlen(heure) != 5 || heure[2] != ':') return 0;
    if (!isdigit((unsigned char) heure[0]) || !isdigit((unsigned char) heure[1]) ||
        !isdigit((unsigned char) heure[3]) || !isdigit((unsigned char) heure[4])) return 0;
    sscanf(heure, "%d:%d", &h, &m);
    return (h <= 23 && m <= 59);
}
int date_valide(char date[]) {
    int i, annee, mois, jour;
    int jours_par_mois[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    if (strlen(date) != 10 || date[4] != '-' || date[7] != '-') return 0;
    for (i = 0; i < 10; i++) {
        if (i != 4 && i != 7 && !isdigit((unsigned char) date[i])) return 0;
    }
    sscanf(date, "%d-%d-%d", &annee, &mois, &jour);
    if (mois < 1 || mois > 12 || jour < 1) return 0;
    if (mois == 2 && ((annee % 4 == 0 && annee % 100 != 0) || annee % 400 == 0)) {
        jours_par_mois[1] = 29;
    }
    return (jour <= jours_par_mois[mois - 1]);
}
int en_minutes(char heure[]) {
    int h, m;
    sscanf(heure, "%d:%d", &h, &m);
    return h * 60 + m;
}
void sauvegarder_reservations() {
    FILE *f;
    int i;
    char nom[50];
    f = fopen(FICHIER_RESERVATIONS, "w");
    if (f == NULL) {
        printf("Erreur : impossible d'ecrire %s\n", FICHIER_RESERVATIONS);
        return;
    }
    for (i = 0; i < nb_reservations; i++) {
        char salle_sans_espace[30];
        strcpy(nom, reservations[i].nom_client);
        remplacer_caractere(nom, ' ', '_');
        strcpy(salle_sans_espace, reservations[i].salle);
        remplacer_caractere(salle_sans_espace, ' ', '_');
        fprintf(f, "%d %s %s %s %s %s %d %.3f %s\n",
                reservations[i].id, nom, salle_sans_espace,
                reservations[i].date, reservations[i].heure_debut,
                reservations[i].heure_fin, reservations[i].nombre_personnes,
                reservations[i].tarif, reservations[i].statut);
    }
    fclose(f);
}
void charger_reservations() {
    FILE *f;
    int i;
    f = fopen(FICHIER_RESERVATIONS, "r");
    if (f == NULL) {
        return;
    }
    while (nb_reservations < 500&&
           fscanf(f, "%d %49s %29s %10s %5s %5s %d %lf %11s",
                  &reservations[nb_reservations].id,
                  reservations[nb_reservations].nom_client,
                  reservations[nb_reservations].salle,
                  reservations[nb_reservations].date,
                  reservations[nb_reservations].heure_debut,
                  reservations[nb_reservations].heure_fin,
                  &reservations[nb_reservations].nombre_personnes,
                  &reservations[nb_reservations].tarif,
                  reservations[nb_reservations].statut) == 9) {
        i = nb_reservations;
        remplacer_caractere(reservations[i].nom_client, '_', ' ');
        remplacer_caractere(reservations[i].salle, '_', ' ');
        nb_reservations++;
    }
    fclose(f);
}
void sauvegarder_tarifs() {
    FILE *f;
    int i;
    char nom[30];
    f = fopen(FICHIER_TARIFS, "w");
    if (f == NULL) {
        printf("Erreur : impossible d'ecrire %s\n", FICHIER_TARIFS);
        return;
    }
    fprintf(f, "%.4f\n", taux_tva);
    for (i = 0; i < nb_salles; i++) {
        strcpy(nom, salles[i].nom);
        remplacer_caractere(nom, ' ', '_');
        fprintf(f, "%s %d %.3f %s\n", nom, salles[i].capacite,
                salles[i].tarif_horaire, salles[i].equipements);
    }
    fclose(f);
}
void ajouter_salle(char nom[], int capacite, double tarif, char equipements[]) {
    strcpy(salles[nb_salles].nom, nom);
    salles[nb_salles].capacite = capacite;
    salles[nb_salles].tarif_horaire = tarif;
    strcpy(salles[nb_salles].equipements, equipements);
    nb_salles++;
}
void charger_tarifs() {
    FILE *f;
    f = fopen(FICHIER_TARIFS, "r");
    if (f == NULL) {
        ajouter_salle("salle 1",   4,  20.000, "TV,Wi-Fi");
        ajouter_salle("salle 2",   8,  35.000, "Projecteur,Tableau_blanc,Wi-Fi");
        ajouter_salle("salle 3", 12, 55.000, "Projecteur,Visioconference,Wi-Fi");
        ajouter_salle("salle 4",   20, 90.000, "Scene,Sonorisation,Projecteur,Wi-Fi");
        sauvegarder_tarifs();
        return;
    }
    fscanf(f, "%lf", &taux_tva);
    while (nb_salles < 20 &&
           fscanf(f, "%29s %d %lf %99s",
                  salles[nb_salles].nom,
                  &salles[nb_salles].capacite,
                  &salles[nb_salles].tarif_horaire,
                  salles[nb_salles].equipements) == 4) {
        remplacer_caractere(salles[nb_salles].nom, '_', ' ');
        nb_salles++;
    }
    fclose(f);
}
int trouver_salle(char nom[]) {
    int i;
    char nom1[100], nom2[100];

    en_minuscules(nom, nom1);
    for (i = 0; i < nb_salles; i++) {
        en_minuscules(salles[i].nom, nom2);
        if (strcmp(nom1, nom2) == 0) {
            return i;
        }
    }
    return -1;
}
void afficher_salles() {
    int i;
    char equip[100];
    printf("\nSalles disponibles :\n");
    for (i = 0; i < nb_salles; i++) {
        strcpy(equip, salles[i].equipements);
        remplacer_caractere(equip, '_', ' ');
        printf("  - %-8s %2d pers.  %8.3f DT/h  [%s]\n", salles[i].nom,
               salles[i].capacite, salles[i].tarif_horaire, equip);
    }
}
double calculer_tarif(int numero_salle, int debut, int fin) {
    double duree_heures = (fin - debut) / 60.0;
    return salles[numero_salle].tarif_horaire * duree_heures;
}
void modifier_tarif() {
    char nom[30];
    int i;
    double nouveau;
    lire_texte("Nom de la salle : ", nom, 30);
    i = trouver_salle(nom);
    if (i == -1) {
        printf("Erreur : salle inconnue.\n");
        return;
    }
    nouveau = lire_decimal("Nouveau tarif horaire (DT) : ");
    if (nouveau <= 0) {
        printf("Erreur : le tarif doit etre positif.\n");
        return;
    }
    salles[i].tarif_horaire = nouveau;
    sauvegarder_tarifs();
    printf("Tarif mis a jour. (Les anciennes reservations gardent leur prix.)\n");
}

int salle_disponible(char salle[], char date[], int debut, int fin) {
    int i;

    for (i = 0; i < nb_reservations; i++) {
        if (strcmp(reservations[i].statut, "confirmee") != 0) continue;
        if (strcmp(reservations[i].salle, salle) != 0) continue;
        if (strcmp(reservations[i].date, date) != 0) continue;

        if (debut < en_minutes(reservations[i].heure_fin) &&
            en_minutes(reservations[i].heure_debut) < fin) {
            return 0;
        }
    }
    return 1;
}
int trouver_reservation(int id) {
    int i;
    for (i = 0; i < nb_reservations; i++) {
        if (reservations[i].id == id) {
            return i;
        }
    }
    return -1;
}
void ecrire_facture(int i);
void nouvelle_reservation() {
    struct Reservation r;
    char nom_salle[30], reponse[10];
    int s, debut, fin;

    if (nb_reservations >= 500) {
        printf("Erreur : le nombre maximum de reservations est atteint.\n");
        return;
    }
    afficher_salles();
    printf("\n");
    lire_texte("Nom du client : ", r.nom_client, 50);
    if (strlen(r.nom_client) == 0) {
        printf("Erreur : le nom du client est obligatoire.\n");
        return;
    }
    lire_texte("Salle : ", nom_salle, 30);
    s = trouver_salle(nom_salle);
    if (s == -1) {
        printf("Erreur : salle inconnue.\n");
        return;
    }
    strcpy(r.salle, salles[s].nom);

    lire_texte("Date (AAAA-MM-JJ) : ", r.date, 11);
    if (!date_valide(r.date)) {
        printf("Erreur : date invalide (exemple : 2026-03-12).\n");
        return;
    }

    lire_texte("Heure de debut (HH:MM) : ", r.heure_debut, 6);
    lire_texte("Heure de fin (HH:MM) : ", r.heure_fin, 6);
    if (!heure_valide(r.heure_debut) || !heure_valide(r.heure_fin)) {
        printf("Erreur : heure invalide (exemple : 09:30).\n");
        return;
    }
    debut = en_minutes(r.heure_debut);
    fin = en_minutes(r.heure_fin);
    if (fin <= debut) {
        printf("Erreur : l'heure de fin doit etre apres l'heure de debut.\n");
        return;
    }
    if (debut < 480 || fin > 1200) {
        printf("Erreur : les salles sont ouvertes de 08:00 a 20:00.\n");
        return;
    }

    r.nombre_personnes = lire_entier("Nombre de personnes : ");
    if (r.nombre_personnes <= 0) {
        printf("Erreur : le nombre de personnes doit etre positif.\n");
        return;
    }
    if (!salle_disponible(r.salle, r.date, debut, fin)) {
        printf("Erreur : la salle %s est deja reservee sur ce creneau.\n", r.salle);
        return;
    }
    if (r.nombre_personnes > salles[s].capacite) {
        printf("Erreur : la salle %s accepte %d personnes maximum.\n",
               r.salle, salles[s].capacite);
        return;
    }
    r.tarif = calculer_tarif(s, debut, fin);
    r.id = nb_reservations + 1;
    strcpy(r.statut, "confirmee");
    reservations[nb_reservations] = r;
    nb_reservations++;
    sauvegarder_reservations();
    printf("OK : reservation n.%d enregistree. Tarif : %.3f DT (HT).\n", r.id, r.tarif);
    lire_texte("Generer la facture maintenant ? (o/n) : ", reponse, 10);
    if (reponse[0] == 'o' || reponse[0] == 'O') {
        ecrire_facture(nb_reservations - 1);
    }
}
void annuler_reservation() {
    int id, i;
    id = lire_entier("Numero de la reservation a annuler : ");
    i = trouver_reservation(id);
    if (i == -1) {
        printf("Erreur : reservation introuvable.\n");
        return;
    }
    if (strcmp(reservations[i].statut, "annulee") == 0) {
        printf("Cette reservation est deja annulee.\n");
        return;
    }
    strcpy(reservations[i].statut, "annulee");
    sauvegarder_reservations();
    printf("Reservation n.%d annulee.\n", id);
}
void afficher_une_reservation(int i) {
    printf("%3d  %-16s %-8s %s  %s-%s  %3d pers  %9.3f DT  %s\n",
           reservations[i].id, reservations[i].nom_client, reservations[i].salle,
           reservations[i].date, reservations[i].heure_debut,
           reservations[i].heure_fin, reservations[i].nombre_personnes,
           reservations[i].tarif, reservations[i].statut);
}

void afficher_reservations() {
    int i;
    if (nb_reservations == 0) {
        printf("Aucune reservation.\n");
        return;
    }
    printf("\n ID  Client           Salle        Date       Horaire      Pers      Tarif HT    Statut\n");
    for (i = 0; i < nb_reservations; i++) {
        afficher_une_reservation(i);
    }
}
void rechercher_client() {
    char recherche[50], nom_minuscule[100], recherche_minuscule[100];
    int i, trouve = 0;

    lire_texte("Nom du client (ou un morceau) : ", recherche, 50);
    en_minuscules(recherche, recherche_minuscule);

    for (i = 0; i < nb_reservations; i++) {
        en_minuscules(reservations[i].nom_client, nom_minuscule);
        if (strstr(nom_minuscule, recherche_minuscule) != NULL) {
            afficher_une_reservation(i);
            trouve++;
        }
    }
    if (trouve == 0) {
        printf("Aucune reservation trouvee.\n");
    }
}
void ecrire_facture(int i) {
    FILE *f;
    char nom_fichier[50];
    double duree, tva, ttc;

    snprintf(nom_fichier, sizeof nom_fichier, "facture_%d.txt", reservations[i].id);
    f = fopen(nom_fichier, "w");
    if (f == NULL) {
        printf("Erreur : impossible de creer %s\n", nom_fichier);
        return;
    }

    duree = (en_minutes(reservations[i].heure_fin) -
             en_minutes(reservations[i].heure_debut)) / 60.0;
    tva = reservations[i].tarif * taux_tva;
    ttc = reservations[i].tarif + tva;

    fprintf(f, "==================================================\n");
    fprintf(f, "              FACTURE N. %d\n", reservations[i].id);
    fprintf(f, "==================================================\n");
    fprintf(f, "Client      : %s\n", reservations[i].nom_client);
    fprintf(f, "Salle       : %s\n", reservations[i].salle);
    fprintf(f, "Date        : %s\n", reservations[i].date);
    fprintf(f, "Horaire     : %s - %s\n", reservations[i].heure_debut, reservations[i].heure_fin);
    fprintf(f, "Duree       : %g heure(s)\n", duree);
    fprintf(f, "--------------------------------------------------\n");
    fprintf(f, "Montant HT  : %.3f DT\n", reservations[i].tarif);
    fprintf(f, "TVA (%g%%)   : %.3f DT\n", taux_tva * 100, tva);
    fprintf(f, "MONTANT TTC : %.3f DT\n", ttc);
    fprintf(f, "==================================================\n");
    fclose(f);

    printf("Facture creee : %s\n", nom_fichier);
}
void generer_facture() {
    int id, i;

    id = lire_entier("Numero de la reservation a facturer : ");
    i = trouver_reservation(id);
    if (i == -1) {
        printf("Erreur : reservation introuvable.\n");
        return;
    }
    if (strcmp(reservations[i].statut, "annulee") == 0) {
        printf("Erreur : on ne facture pas une reservation annulee.\n");
        return;
    }
    ecrire_facture(i);
}
void trier_positions(int ordre[], double valeurs[], int n) {
    int i, j, temp;
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - 1 - i; j++) {
            if (valeurs[ordre[j]] < valeurs[ordre[j + 1]]) {
                temp = ordre[j];
                ordre[j] = ordre[j + 1];
                ordre[j + 1] = temp;
            }
        }
    }
}
void afficher_statistiques() {
    double chiffre[20];
    double nombre[20];
    int    ordre[20];
    char   mois[120][8];
    int    compte_mois[120];
    int    nb_mois = 0;
    char   m[8], texte_temp[8];
    int    i, j, k, trouve, entier_temp;
    for (i = 0; i < nb_salles; i++) {
        chiffre[i] = 0;
        nombre[i] = 0;
    }
    for (j = 0; j < nb_reservations; j++) {
        if (strcmp(reservations[j].statut, "confirmee") != 0) continue;

        i = trouver_salle(reservations[j].salle);
        if (i != -1) {
            chiffre[i] = chiffre[i] + reservations[j].tarif;
            nombre[i] = nombre[i] + 1;
        }
        strncpy(m, reservations[j].date, 7);
        m[7] = '\0';
        trouve = -1;
        for (k = 0; k < nb_mois; k++) {
            if (strcmp(mois[k], m) == 0) trouve = k;
        }
        if (trouve == -1 && nb_mois < 120) {
            strcpy(mois[nb_mois], m);
            compte_mois[nb_mois] = 0;
            trouve = nb_mois;
            nb_mois++;
        }
        if (trouve != -1) compte_mois[trouve]++;
    }
    printf("\nChiffre d'affaires par salle (HT) :\n");
    for (i = 0; i < nb_salles; i++) ordre[i] = i;
    trier_positions(ordre, chiffre, nb_salles);
    for (k = 0; k < nb_salles; k++) {
        printf("  %-8s %12.3f DT\n", salles[ordre[k]].nom, chiffre[ordre[k]]);
    }
    for (i = 0; i < nb_mois - 1; i++) {
        for (j = 0; j < nb_mois - 1 - i; j++) {
            if (strcmp(mois[j], mois[j + 1]) > 0) {
                strcpy(texte_temp, mois[j]);
                strcpy(mois[j], mois[j + 1]);
                strcpy(mois[j + 1], texte_temp);
                entier_temp = compte_mois[j];
                compte_mois[j] = compte_mois[j + 1];
                compte_mois[j + 1] = entier_temp;
            }
        }
    }
    printf("\nReservations par mois :\n");
    if (nb_mois == 0) printf("  (aucune)\n");
    for (k = 0; k < nb_mois; k++) {
        printf("  %s : %d\n", mois[k], compte_mois[k]);
    }
    printf("\nSalles les plus populaires :\n");
    for (i = 0; i < nb_salles; i++) ordre[i] = i;
    trier_positions(ordre, nombre, nb_salles);
    for (k = 0; k < nb_salles; k++) {
        printf("  %d. %-8s %d reservation(s)\n", k + 1,
               salles[ordre[k]].nom, (int) nombre[ordre[k]]);
    }
}
void afficher_menu() {
    printf("\n========== GESTION DES RESERVATIONS ==========\n");
    printf(" 1. Nouvelle reservation\n");
    printf(" 2. Afficher les reservations\n");
    printf(" 3. Annuler une reservation\n");
    printf(" 4. Generer une facture\n");
    printf(" 5. Statistiques\n");
    printf(" 6. Rechercher les reservations d'un client\n");
    printf(" 7. Modifier le tarif d'une salle\n");
    printf(" 8. Voir les salles\n");
    printf(" 0. Quitter\n");
}
int main()
{
    int choix;
    charger_tarifs();
    charger_reservations();
    printf("%d reservation(s) chargee(s). Montants en dinars tunisiens (DT), TVA %g%%.\n",
           nb_reservations, taux_tva * 100);

    do {
        afficher_menu();
        choix = lire_entier("Votre choix : ");

        switch (choix) {
            case 1: nouvelle_reservation();    break;
            case 2: afficher_reservations();   break;
            case 3: annuler_reservation();     break;
            case 4: generer_facture();         break;
            case 5: afficher_statistiques();   break;
            case 6: rechercher_client();       break;
            case 7: modifier_tarif();          break;
            case 8: afficher_salles();         break;
            case 0: printf("Au revoir !\n");   break;
            default: printf("Choix invalide.\n");
        }
    } while (choix != 0);
    return 0;
}
