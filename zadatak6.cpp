#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Definicija strukture za artikl (?vor unutar ra?una)
struct Artikl {
    char naziv[50];
    int kolicina;
    float cijena;
    struct Artikl* artiklNext;
};

// Definicija strukture za ra?un (?vor glavne vezane liste)
struct Racun {
    char datum[15]; // format YYYY-MM-DD
    struct Racun* next;
    struct Artikl* artiklNext;
};

typedef struct Racun* Position;
typedef struct Artikl* PositionArt;

// Funkcija za umetanje ra?una sortirano po datumu (uzlazno)
Position dodajRacunSortirano(Position head, char* datum) {
    Position noviRacun = (Position)malloc(sizeof(struct Racun));
    if (!noviRacun) {
        printf("Greska pri alokaciji memorije za racun!\n");
        return head;
    }
    strcpy(noviRacun->datum, datum);
    noviRacun->next = NULL;
    noviRacun->artiklNext = NULL;

    // Ako je lista prazna ili novi ra?un ide na sam po?etak (stariji datum)
    if (head == NULL || strcmp(datum, head->datum) < 0) {
        noviRacun->next = head;
        return noviRacun;
    }

    Position current = head;
    while (current->next != NULL && strcmp(current->next->datum, datum) < 0) {
        current = current->next;
    }

    noviRacun->next = current->next;
    current->next = noviRacun;

    return head;
}

// Funkcija za umetanje artikla u ra?un sortirano po nazivu artikla (uzlazno)
PositionArt dodajArtiklSortirano(PositionArt headArt, char* naziv, int kolicina, float cijena) {
    PositionArt noviArtikl = (PositionArt)malloc(sizeof(struct Artikl));
    if (!noviArtikl) {
        printf("Greska pri alokaciji memorije za artikl!\n");
        return headArt;
    }
    strcpy(noviArtikl->naziv, naziv);
    noviArtikl->kolicina = kolicina;
    noviArtikl->cijena = cijena;
    noviArtikl->artiklNext = NULL;

    // Ako je lista artikala prazna ili novi artikl ide na po?etak po abecedi
    if (headArt == NULL || strcmp(naziv, headArt->naziv) < 0) {
        noviArtikl->artiklNext = headArt;
        return noviArtikl;
    }

    PositionArt current = headArt;
    while (current->artiklNext != NULL && strcmp(current->artiklNext->naziv, naziv) < 0) {
        current = current->artiklNext;
    }

    noviArtikl->artiklNext = current->artiklNext;
    current->artiklNext = noviArtikl;

    return headArt;
}

// Funkcija za u?itavanje ra?una iz datoteka
Position ucitajRacune(char* nazivGlavneDatoteke) {
    FILE* fp = fopen(nazivGlavneDatoteke, "r");
    if (!fp) {
        printf("Greska pri otvaranju datoteke %s\n", nazivGlavneDatoteke);
        return NULL;
    }

    Position head = NULL;
    char putanja[100];

    // ?itamo red po red putanje do pojedina?nih ra?una (npr. racun1.txt)
    while (fscanf(fp, "%s", putanja) == 1) {
        FILE* fpRacun = fopen(putanja, "r");
        if (!fpRacun) {
            printf("Upozorenje: Nije moguce otvoriti datoteku racuna: %s\n", putanja);
            continue;
        }

        char datum[15];
        if (fscanf(fpRacun, "%s", datum) != 1) {
            fclose(fpRacun);
            continue;
        }

        // Dodajemo ra?un u glavnu listu sortirano po datumu
        head = dodajRacunSortirano(head, datum);

        // Pronalazimo upravo dodani ra?un da mu pridružimo artikle
        Position currentRacun = head;
        while (currentRacun != NULL && strcmp(currentRacun->datum, datum) != 0) {
            currentRacun = currentRacun->next;
        }

        // ?itanje artikala iz pojedina?ne datoteke ra?una
        char nazivArtikla[50];
        int kol;
        float cij;
        while (fscanf(fpRacun, "%s %d %f", nazivArtikla, &kol, &cij) == 3) {
            if (currentRacun != NULL) {
                currentRacun->artiklNext = dodajArtiklSortirano(currentRacun->artiklNext, nazivArtikla, kol, cij);
            }
        }

        fclose(fpRacun);
    }

    fclose(fp);
    return head;
}

// Ispis cijele strukture (ra?uni i pripadaju?i artikli)
void ispisiListu(Position head) {
    Position tempRacun = head;
    if (!tempRacun) {
        printf("Lista racuna je prazna.\n");
        return;
    }

    while (tempRacun != NULL) {
        printf("\n-\n");
        printf("RACUN - Datum: %s\n", tempRacun->datum);
        printf("-\n");
        PositionArt tempArtikl = tempRacun->artiklNext;
        while (tempArtikl != NULL) {
            printf("  * Artikl: %-15s | Kolicina: %d | Cijena po komadu: %.2f EUR\n",
                tempArtikl->naziv, tempArtikl->kolicina, tempArtikl->cijena);
            tempArtikl = tempArtikl->artiklNext;
        }
        tempRacun = tempRacun->next;
    }
    printf("\n");
}


// DODATNE FUNKCIONALNOSTI / FILTERI (ZA 3)


// 1. Upit: Koliko novca je ukupno potrošeno na specifi?ni artikl u odre?enom vremenskom razdoblju i u kojoj koli?ini isti kupljen (Zadatak iz teksta)
void pretraziArtiklUPeriodu(Position head, char* trazeniArtikl, char* datumOd, char* datumDo) {
    float ukupnoNovca = 0.0;
    int ukupnaKolicina = 0;
    int pronadjeno = 0;

    Position current = head;
    while (current != NULL) {
        // Provjera je li datum ra?una unutar zadanog intervala [datumOd, datumDo]
        if (strcmp(current->datum, datumOd) >= 0 && strcmp(current->datum, datumDo) <= 0) {
            PositionArt art = current->artiklNext;
            while (art != NULL) {
                if (strcmp(art->naziv, trazeniArtikl) == 0) {
                    ukupnaKolicina += art.kolicina; // ili art->kolicina
                    ukupnoNovca += (art->kolicina * art->cijena);
                    pronadjeno = 1;
                }
                art = art->artiklNext;
            }
        }
        current = current->next;
    }

    printf("\n--- REZULTAT PRETRAGE ZA ARTIKL: '%s' ---\n", trazeniArtikl);
    printf("Razdoblje: od %s do %s\n", datumOd, datumDo);
    if (pronadjeno) {
        printf("Ukupno kupljeno koli?ina: %d kom\n", ukupnaKolicina);
        printf("Ukupno potrošeno novca: %.2f EUR\n", ukupnoNovca);
    }
    else {
        printf("Artikl nije prona?en u zadanom razdoblju.\n");
    }
    printf("-\n");
}

// 2. Izra?un ukupnog prometa (potrošnje) po svim ra?unima
void izracunajUkupanPromet(Position head) {
    float sveukupno = 0.0;
    Position current = head;
    while (current != NULL) {
        PositionArt art = current->artiklNext;
        while (art != NULL) {
            sveukupno += (art->kolicina * art->cijena);
            art = art->artiklNext;
        }
        current = current->next;
    }
    printf("\n[FILTER] Sveukupni promet svih ucitanih racuna iznosi: %.2f EUR\n", sveukupno);
}

// 3. Pronalaženje ra?una s najve?om potrošnjom
void pronadjiNajveciRacun(Position head) {
    if (!head) return;

    Position maxRacun = head;
    float maxIznos = 0.0;

    Position current = head;
    while (current != NULL) {
        float trenutniIznos = 0.0;
        PositionArt art = current->artiklNext;
        while (art != NULL) {
            trenutniIznos += (art->kolicina * art->cijena);
            art = art->artiklNext;
        }

        if (trenutniIznos > maxIznos) {
            maxIznos = trenutniIznos;
            maxRacun = current;
        }
        current = current->next;
    }

    printf("\n[FILTER] Racun s najve?om potrošnjom je od datuma: %s s iznosom od %.2f EUR\n",
        maxRacun->datum, maxIznos);
}

// ?iš?enje memorije (Dealokacija)
void oslobodiMemoriju(Position head) {
    while (head != NULL) {
        Position tempRacun = head;
        head = head->next;

        PositionArt tempArtikl = tempRacun->artiklNext;
        while (tempArtikl != NULL) {
            PositionArt zaBrisanjeArtikla = tempArtikl;
            tempArtikl = tempArtikl->artiklNext;
            free(zaBrisanjeArtikla);
        }
        free(tempRacun);
    }
}

int glaviMeni() {
    printf("\n MENI ZADATKA\n");
    printf("1. Ucitaj racune iz 'racuni.txt'\n");
    printf("2. Ispisi sve racune i artikle\n");
    printf("3. Upit: Pretraga artikla po razdoblju (kolicina i cijena)\n");
    printf("4. Filter: Izracun ukupnog prometa\n");
    printf("5. Filter: Pronadi racun s najve?om potrošnjom\n");
    printf("0. Izlaz\n");
    printf("=\n");
    printf("Odaberite opciju: ");
    return 0;
}

int main() {
    Position glavaRacuna = NULL;
    int izbor;
    char nazivGlavne[50] = "racuni.txt";

    do {
        glaviMeni();
        if (scanf("%d", &izbor) != 1) {
            printf("Krivi unos!\n");
            break;
        }

        switch (izbor) {
        case 1:
            glavaRacuna = ucitajRacune(nazivGlavne);
            if (glavaRacuna) {
                printf("Racuni uspjesno ucitanu i sortirani!\n");
            }
            break;
        case 2:
            ispisiListu(glavaRacuna);
            break;
        case 3: {
            char art[50], dOd[15], dDo[15];
            printf("Unesite naziv artikla: ");
            scanf("%s", art);
            printf("Unesite pocetni datum (YYYY-MM-DD): ");
            scanf("%s", dOd);
            printf("Unesite zavrsni datum (YYYY-MM-DD): ");
            scanf("%s", dDo);
            pretraziArtiklUPeriodu(glavaRacuna, art, dOd, dDo);
            break;
        }
        case 4:
            izracunajUkupanPromet(glavaRacuna);
            break;
        case 5:
            pronadjiNajveciRacun(glavaRacuna);
            break;
        case 0:
            oslobodiMemoriju(glavaRacuna);
            printf("Izlaz iz programa. Memorija ocišcena.\n");
            break;
        default:
            printf("Nepoznata opcija. Pokusajte ponovno.\n");
        }
    } while (izbor != 0);

    return 0;
}