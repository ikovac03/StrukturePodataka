#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_IME 64
#define USPJEH 0
#define PRAZAN_STOG 1
#define GRESKA_ALOKACIJE -1
#define GRESKA_UNOSA -2
#define NIJE_PRONADJENO -3

struct _cvorDir;
typedef struct _cvorDir* PokDir;
typedef struct _cvorDir {
	char naziv[MAX_IME];
	PokDir podDir;
	PokDir sljedeci;
} CvorDir;

struct _cvorStoga;
typedef struct _cvorStoga* PokStog;
typedef struct _cvorStoga {
	PokDir dir;
	PokStog sljedeci;
} CvorStoga;

PokDir napraviDir(const char* naziv);
int ubaciNaStog(PokStog glavaStoga, PokDir dir);
int skiniSaStoga(PokStog glavaStoga, PokDir* uklonjeni);
int dodajPodDir(PokDir nadredjeni, PokDir novi);
int promijeniDir(PokStog glavaStoga, const char* naziv);
void ispisiStablo(PokDir trenutni, int razina);
void obrisiPodStablo(PokDir dir);
void ocistiStog(PokStog glavaStoga);

int main() {
	char opcija = '\0';
	char nazivDir[MAX_IME] = { 0 };

	CvorDir glavaDir = { .naziv = "", .podDir = NULL, .sljedeci = NULL };
	CvorStog glavaStoga = { .dir = NULL, .sljedeci = NULL };

	PokDir korijen = napraviDir("C:");
	if (!korijen) {
		return GRESKA_ALOKACIJE;
	}

	glavaDir.sljedeci = korijen;
	if (ubaciNaStog(&glavaStoga, korijen) != USPJEH) {
		obrisiPodStablo(korijen);
		return GRESKA_ALOKACIJE;
	}

	printf("Izbornik:\n");
	printf("1 - \"md\" (stvori direktorij)\n");
	printf("2 - \"cd dir\" (udi u direktorij)\n");
	printf("3 - \"cd..\" (povratak u prethodni)\n");
	printf("4 - \"dir\" (ispis sadrzaja)\n");
	printf("5 - izlaz\n");

	do {
		printf("\nOdaberi naredbu: ");
		if (scanf(" %c", &opcija) != 1) {
			return GRESKA_UNOSA;
		}

		switch (opcija) {
		case '1': {
			printf("md ");
			if (scanf(" %63s", nazivDir) != 1) {
				return GRESKA_UNOSA;
			}

			PokDir novi = napraviDir(nazivDir);
			if (!novi) {
				return GRESKA_ALOKACIJE;
			}

			PokDir aktivni = glavaStoga.sljedeci->dir;
			dodajPodDir(aktivni, novi);
			printf("Dodan direktorij '%s'.\n", nazivDir);
			break;
		}

		case '2': {
			printf("cd ");
			if (scanf(" %63s", nazivDir) != 1) {
				return GRESKA_UNOSA;
			}

			if (promijeniDir(&glavaStoga, nazivDir) != USPJEH) {
				printf("Nema direktorija '%s' u trenutnom folderu.\n", nazivDir);
			}
			else {
				printf("Trenutni direktorij: %s\n", glavaStoga.sljedeci->dir->naziv);
			}
			break;
		}

		case '3': {
			PokDir stari = NULL;
			int status = skiniSaStoga(&glavaStoga, &stari);
			if (status == PRAZAN_STOG) {
				printf("Vec si u korijenskom direktoriju.\n");
			}
			else {
				printf("Vraceno u direktorij '%s'.\n", glavaStoga.sljedeci->dir->naziv);
			}
			break;
		}

		case '4': {
			PokDir aktivni = glavaStoga.sljedeci->dir;
			printf("Sadrzaj direktorija %s:\n", aktivni->naziv);
			ispisiStablo(aktivni, 1);
			break;
		}

		case '5':
			printf("Kraj rada programa.\n");
			break;

		default:
			printf("Krivi unos, pokusaj ponovno.\n");
			break;
		}

	} while (opcija != '5');

	obrisiPodStablo(glavaDir.sljedeci);
	glavaDir.sljedeci = NULL;
	ocistiStog(&glavaStoga);

	return USPJEH;
}

PokDir napraviDir(const char* naziv) {
	PokDir novi = (PokDir)malloc(sizeof(CvorDir));
	if (!novi) {
		return NULL;
	}

	strcpy(novi->naziv, naziv);
	novi->podDir = NULL;
	novi->sljedeci = NULL;

	return novi;
}

int ubaciNaStog(PokStog glavaStoga, PokDir dir) {
	PokStog noviCv = (PokStog)malloc(sizeof(CvorStoga));
	if (!noviCv) {
		return GRESKA_ALOKACIJE;
	}

	noviCv->dir = dir;
	noviCv->sljedeci = glavaStoga->sljedeci;
	glavaStoga->sljedeci = noviCv;

	return USPJEH;
}

int skiniSaStoga(PokStog glavaStoga, PokDir* uklonjeni) {
	// Zadnji element na stogu je root ("C:"), ne dopustamo da ostane potpuno prazan
	if (glavaStoga->sljedeci == NULL || glavaStoga->sljedeci->sljedeci == NULL) {
		return PRAZAN_STOG;
	}

	PokStog prvi = glavaStoga->sljedeci;
	if (uklonjeni) {
		*uklonjeni = prvi->dir;
	}

	glavaStoga->sljedeci = prvi->sljedeci;
	free(prvi);

	return USPJEH;
}

int dodajPodDir(PokDir nadredjeni, PokDir novi) {
	if (!nadredjeni || !novi) {
		return GRESKA_ALOKACIJE;
	}

	// Ubaci na pocetak liste pod-direktorija
	novi->sljedeci = nadredjeni->podDir;
	nadredjeni->podDir = novi;

	return USPJEH;
}

int promijeniDir(PokStog glavaStoga, const char* naziv) {
	if (!glavaStoga || !glavaStoga->sljedeci) {
		return PRAZAN_STOG;
	}

	PokDir trazenje = glavaStoga->sljedeci->dir->podDir;

	while (trazenje != NULL && strcmp(trazenje->naziv, naziv) != 0) {
		trazenje = trazenje->sljedeci;
	}

	if (trazenje == NULL) {
		return NIJE_PRONADJENO;
	}

	return ubaciNaStog(glavaStoga, trazenje);
}

void ispisiStablo(PokDir trenutni, int razina) {
	if (!trenutni || !trenutni->podDir) {
		return;
	}

	PokDir dijete = trenutni->podDir;
	while (dijete != NULL) {
		for (int i = 0; i < razina; i++) {
			printf("  ");
		}
		printf("- %s\n", dijete->naziv);
		ispisiStablo(dijete, razina + 1);
		dijete = dijete->sljedeci;
	}
}

void obrisiPodStablo(PokDir dir) {
	if (!dir) {
		return;
	}

	obrisiPodStablo(dir->podDir);
	obrisiPodStablo(dir->sljedeci);
	free(dir);
}

void ocistiStog(PokStog glavaStoga) {
	PokStog privremeni = NULL;
	while (glavaStoga->sljedeci != NULL) {
		privremeni = glavaStoga->sljedeci;
		glavaStoga->sljedeci = privremeni->sljedeci;
		free(privremeni);
	}
}