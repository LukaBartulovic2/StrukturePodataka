#include <stdio.h>
#include <stdlib.h>

typedef struct Clan {
    double koeficijent;
    int eksponent;
    struct Clan* next;
} Clan;

Clan* stvori_clana(double koef, int eks) {
    Clan* novi = (Clan*)malloc(sizeof(Clan));
    if (!novi) {
        printf("greska alokacija\n");
        exit(1);
    }
    novi->koeficijent = koef;
    novi->eksponent = eks;
    novi->next = NULL;
    return novi;
}

void dodaj_clan(Clan** head, double koef, int eks) {
    if (koef == 0) return;

    Clan* current = *head;
    Clan* previous = NULL;

    while (current != NULL) {
        if (current->eksponent == eks) {
            current->koeficijent += koef;
            return;
        }
        current = current->next;
    }

    Clan* novi = stvori_clana(koef, eks);
    current = *head;

    while (current != NULL && current->eksponent > eks) {
        previous = current;
        current = current->next;
    }

    if (previous == NULL) {
        novi->next = *head;
        *head = novi;
    } else {
        novi->next = current;
        previous->next = novi;
    }
}

Clan* ucitaj_polinom(FILE* dat) {
    int n, eks;
    double koef;
    Clan* head = NULL;

    if (fscanf(dat, "%d", &n) != 1) return NULL;

    for (int i = 0; i < n; i++) {
        fscanf(dat, "%lf %d", &koef, &eks);
        dodaj_clan(&head, koef, eks);
    }
    return head;
}

void ispisi_polinom(Clan* head) {
    if (head == NULL) {
        printf("0\n");
        return;
    }

    Clan* current = head;
    int prvi = 1;

    while (current != NULL) {
        if (current->koeficijent == 0) {
            current = current->next;
            continue;
        }

        if (current->koeficijent > 0 && !prvi) {
            printf(" + ");
        } else if (current->koeficijent < 0) {
            printf(" - ");
        }

        double k = current->koeficijent < 0 ? -current->koeficijent : current->koeficijent;

        if (current->eksponent == 0) {
            printf("%.2f", k);
        } else if (current->eksponent == 1) {
            if (k != 1.0) printf("%.2f*", k);
            printf("x");
        } else {
            if (k != 1.0) printf("%.2f*", k);
            printf("x^%d", current->eksponent);
        }

        prvi = 0;
        current = current->next;
    }
    printf("\n");
}

Clan* zbroji_polinome(Clan* p1, Clan* p2) {
    Clan* rezultat = NULL;

    Clan* current = p1;
    while (current != NULL) {
        dodaj_clan(&rezultat, current->koeficijent, current->eksponent);
        current = current->next;
    }

    current = p2;
    while (current != NULL) {
        dodaj_clan(&rezultat, current->koeficijent, current->eksponent);
        current = current->next;
    }

    return rezultat;
}

Clan* pomnozi_polinome(Clan* p1, Clan* p2) {
    Clan* rezultat = NULL;

    for (Clan* i = p1; i != NULL; i = i->next) {
        for (Clan* j = p2; j != NULL; j = j->next) {
            double novi_koef = i->koeficijent * j->koeficijent;
            int novi_eks = i->eksponent + j->eksponent;
            dodaj_clan(&rezultat, novi_koef, novi_eks);
        }
    }

    return rezultat;
}

void oslobodi_polinom(Clan* head) {
    Clan* temp;
    while (head != NULL) {
        temp = head;
        head = head->next;
        free(temp);
    }
}

int main() {
    FILE* datoteka = fopen("polinomi.txt", "r");
    if (!datoteka) {
        printf("greska datoteka\n");
        return 1;
    }

    Clan* p1 = ucitaj_polinom(datoteka);
    Clan* p2 = ucitaj_polinom(datoteka);
    fclose(datoteka);

    printf("Polinom 1: ");
    ispisi_polinom(p1);

    printf("Polinom 2: ");
    ispisi_polinom(p2);

    Clan* zbroj = zbroji_polinome(p1, p2);
    printf("Zbroj:     ");
    ispisi_polinom(zbroj);

    Clan* umnozak = pomnozi_polinome(p1, p2);
    printf("Umnožak:   ");
    ispisi_polinom(umnozak);

    oslobodi_polinom(p1);
    oslobodi_polinom(p2);
    oslobodi_polinom(zbroj);
    oslobodi_polinom(umnozak);

    return 0;
}