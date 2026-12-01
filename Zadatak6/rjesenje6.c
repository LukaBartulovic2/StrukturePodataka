#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Artikl {
    char naziv[50];
    int kolicina;
    float cijena;
    struct Artikl *next;
} Artikl;

typedef struct Racun {
    char datum[11];
    Artikl *artikli;
    struct Racun *next;
} Racun;

Artikl* dodajArtiklSortirano(Artikl *head, const char *naziv, int kolicina, float cijena) {
    Artikl *new = (Artikl*)malloc(sizeof(Artikl));
    strcpy(new->naziv, naziv);
    new->kolicina = kolicina;
    new->cijena = cijena;
    new->next = NULL;

    if (head == NULL || strcmp(head->naziv, naziv) > 0) {
        new->next = head;
        return new;
    }

    Artikl *trenutni = head;
    while (trenutni->next != NULL && strcmp(trenutni->next->naziv, naziv) < 0) {
        trenutni = trenutni->next;
    }

    new->next = trenutni->next;
    trenutni->next = new;
    return head;
}

Racun* dodajRacunSortirano(Racun *head, const char *datum) {
    Racun *new = (Racun*)malloc(sizeof(Racun));
    strcpy(new->datum, datum);
    new->artikli = NULL;
    new->next = NULL;

    if (head == NULL || strcmp(head->datum, datum) > 0) {
        new->next = head;
        return new;
    }

    Racun *trenutni = head;
    while (trenutni->next != NULL && strcmp(trenutni->next->datum, datum) < 0) {
        trenutni = trenutni->next;
    }

    new->next = trenutni->next;
    trenutni->next = new;
    return head;
}

Racun* ucitajPodatke() {
    FILE *f = fopen("racuni.txt", "r");
    if (!f) return NULL;

    char nazivDatoteke[100];
    Racun *headRacuna = NULL;

    while (fscanf(f, "%99s", nazivDatoteke) == 1) {
        FILE *rf = fopen(nazivDatoteke, "r");
        if (!rf) continue;

        char datum[11];
        if (fscanf(rf, "%10s", datum) != 1) {
            fclose(rf);
            continue;
        }

        headRacuna = dodajRacunSortirano(headRacuna, datum);

        Racun *trenutniRacun = headRacuna;
        while (strcmp(trenutniRacun->datum, datum) != 0) {
            trenutniRacun = trenutniRacun->next;
        }

        char linija[150];
        while (fgets(linija, sizeof(linija), rf)) {
            if (strlen(linija) <= 1) continue;
            char nazivArtikla[50];
            int kol;
            float cij;
            
            if (sscanf(linija, "%49[^,], %d, %f", nazivArtikla, &kol, &cij) == 3) {
                 trenutniRacun->artikli = dodajArtiklSortirano(trenutniRacun->artikli, nazivArtikla, kol, cij);
            }
        }
        fclose(rf);
    }
    fclose(f);
    return headRacuna;
}

void izvrsiUpit(Racun *head) {
    char trazeniArtikl[50];
    char pocetniDatum[11], zavrsniDatum[11];

    printf("Unesite naziv artikla: ");
    scanf(" %[^\n]", trazeniArtikl);
    printf("Unesite pocetni datum (YYYY-MM-DD): ");
    scanf("%10s", pocetniDatum);
    printf("Unesite zavrsni datum (YYYY-MM-DD): ");
    scanf("%10s", zavrsniDatum);

    int ukupnaKolicina = 0;
    float ukupnoNovaca = 0.0;

    Racun *r = head;
    while (r != NULL) {
        if (strcmp(r->datum, pocetniDatum) >= 0 && strcmp(r->datum, zavrsniDatum) <= 0) {
            Artikl *a = r->artikli;
            while (a != NULL) {
                if (strcmp(a->naziv, trazeniArtikl) == 0) {
                    ukupnaKolicina += a->kolicina;
                    ukupnoNovaca += a->kolicina * a->cijena;
                }
                a = a->next;
            }
        }
        r = r->next;
    }

    printf("\nRezultat upita za artikl '%s' u razdoblju od %s do %s:\n", trazeniArtikl, pocetniDatum, zavrsniDatum);
    printf("Ukupno kupljena kolicina: %d\n", ukupnaKolicina);
    printf("Ukupno potroseno novaca: %.2f\n", ukupnoNovaca);
}

void oslobodiMemoriju(Racun *head) {
    while (head != NULL) {
        Racun *tempR = head;
        head = head->next;
        Artikl *a = tempR->artikli;
        while (a != NULL) {
            Artikl *tempA = a;
            a = a->next;
            free(tempA);
        }
        free(tempR);
    }
}

int main() {
    Racun *head = ucitajPodatke();
    if (!head) {
        printf("greska\n");
        return 1;
    }

    izvrsiUpit(head);
    oslobodiMemoriju(head);
    return 0;
}