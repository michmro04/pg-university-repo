#define _USE_MATH_DEFINES
#include<math.h>
#include<stdio.h>
#include<string.h>

extern "C" {
#include"./SDL2-2.0.10/include/SDL.h"
#include"./SDL2-2.0.10/include/SDL_main.h"
}
//EKRAN (px):
#define SCREEN_WIDTH	640
#define SCREEN_HEIGHT	480
//TEKST:
#define TEXT 128 // int
#define MARGINES 10 //px
#define PADDING 110 //px
#define ROZNICA 19 //px
#define ODSTEP_TYTULU 30 //px
#define TYTUL_POLOWA_Y 88.5 //px
//KOLORY (hex):
#define CZARNY 0x000000
#define NIEBIESKI 0x0049C7
#define ZIELONY 0x00AD3F
#define ZOLTY 0xD4B100
#define BORDOWY 0xBA4545
#define CZERWONY 0xEB0000
#define BIALY 0xFFFFFFF
#define SZARY 0x404040
//WYMIARY ELEMENTOW, WSPOLRZEDNE MIEJSC, RUCH (px):
#define POZIOM_I_NAD 60
#define POZIOM_ZERO 430 
#define POZIOM_JEDEN 370
#define POZIOM_DWA 310
#define POZIOM_TRZY 250
#define POZIOM_CZTERY 190
#define POZIOM_PIEC 130
#define SZEROKOSC_POZIOMU 30
#define SZEROKOSC_PODSTAWY 50
#define RUCH 150
#define POLOWA_POSTACI 10
#define POLOWA_DRABINY_X 15
#define POLOWA_DRABINY_Y 30
#define POLOWA_FLAGI_Y 25
#define POLOWA_TROFEUM 8
#define THE_END_X_POCZ 600
#define THE_END_X_KONC 620
#define THE_END_Y POZIOM_PIEC-POLOWA_POSTACI
#define START_X 570
#define START_Y POZIOM_ZERO-POLOWA_POSTACI
//ILOSCI (int):
#define PUNKTY_TROFEUM 50
#define PUNKTY_MAPA 100
#define ILOSC_POZIOMOW 6
#define ILOSC_DRABIN_W_GRZE 7
#define TROFEA_NA_MAPE 2
#define ILOSC_MAP 3
//CZAS (double)
#define SEKUNDY_MIEDZY_ODSWIERZENIAMI 0.5
#define WSPOLCZYNNIK_ODSWIERZENIA 1/SEKUNDY_MIEDZY_ODSWIERZENIAMI
//BLEDY (px):
#define BLAD_PIETRA 1
#define BLAD_FLAGI 10
//PLANSZA Z INFORMACJAMI ROZGRYWKI (px):
#define WYSOKOSC_INFO 52
#define INFO_LINIA_JEDEN 10
#define INFO_LINIA_DWA 26
#define INFO_LINIA_TRZY 42
//PLANSZA WYSWIETLANA NA KONIEC GRY (px):
#define KONIEC_X 195
#define KONIEC_Y 260
#define KONIEC_SZEROKOSC 250
#define KONIEC_WYSOKOSC 100
#define THE_END_Y_BITMAPA 200
#define KONIEC_ROZNICA 20
#define KONIEC_LINIA_JEDEN 270
#define KONIEC_LINIA_DWA KONIEC_LINIA_JEDEN+KONIEC_ROZNICA
#define KONIEC_LINIA_TRZY KONIEC_LINIA_DWA+KONIEC_ROZNICA
#define KONIEC_LINIA_CZTERY KONIEC_LINIA_TRZY+KONIEC_ROZNICA
#define WSPOLCZYNNIK_PREMII 1000 //int
//Stale poszczegolnych elementow planszy danej mapy. 
//Najpierw okreslamy mape, potem element, ktorego indeks jest liczony od dolu i od lewej strony. (px):
 #define PODSTAWA 0
// MAPA 1:
#define MAPA_JEDEN_PLATF_JEDEN_POCZ 150
#define MAPA_JEDEN_PLATF_JEDEN_DLUG 250
#define MAPA_JEDEN_DRABINA_JEDEN_X 415
#define MAPA_JEDEN_TROFEUM_JEDEN_X 160
#define MAPA_JEDEN_PLATF_DWA_POCZ 530
#define MAPA_JEDEN_PLATF_DWA_DLUG 110
#define MAPA_JEDEN_PLATF_TRZY_POCZ 60
#define MAPA_JEDEN_PLATF_TRZY_DLUG 110
#define MAPA_JEDEN_DRABINA_DWA_X 185
#define MAPA_JEDEN_PLATF_CZTERY_POCZ 260
#define MAPA_JEDEN_PLATF_CZTERY_DLUG 110
#define MAPA_JEDEN_PLATF_PIEC_POCZ 470
#define MAPA_JEDEN_PLATF_PIEC_DLUG 110
#define MAPA_JEDEN_PLATF_SZESC_POCZ 0
#define MAPA_JEDEN_PLATF_SZESC_DLUG 90
#define MAPA_JEDEN_DRABINA_TRZY_X 105
#define MAPA_JEDEN_PLATF_SIEDEM_POCZ 180
#define MAPA_JEDEN_PLATF_SIEDEM_DLUG 250
#define MAPA_JEDEN_PLATF_OSIEM_POCZ 550
#define MAPA_JEDEN_PLATF_OSIEM_DLUG 90
#define MAPA_JEDEN_TROFEUM_DWA_X 600
#define MAPA_JEDEN_PLATF_OSIEM_POCZ 550
#define MAPA_JEDEN_PLATF_OSIEM_DLUG 90
#define MAPA_JEDEN_DRABINA_CZTERY_X 15
#define MAPA_JEDEN_PLATF_DZIEWIEC_POCZ 30
#define MAPA_JEDEN_PLATF_DZIEWIEC_DLUG 220
#define MAPA_JEDEN_DRABINA_PIEC_X 265
#define MAPA_JEDEN_PLATF_DZIESIEC_POCZ 340
#define MAPA_JEDEN_PLATF_DZIESIEC_DLUG 220
#define MAPA_JEDEN_PLATF_JEDENASCIE_POCZ 0
#define MAPA_JEDEN_PLATF_JEDENASCIE_DLUG 120
#define MAPA_JEDEN_DRABINA_SZESC_X 135
#define MAPA_JEDEN_PLATF_DWANASCIE_POCZ 210
#define MAPA_JEDEN_PLATF_DWANASCIE_DLUG 150
#define MAPA_JEDEN_PLATF_TRZYNASCIE_POCZ 490
#define MAPA_JEDEN_PLATF_TRZYNASCIE_DLUG 150
#define MAPA_JEDEN_DRABINA_SIEDEM_X 475
#define MAPA_JEDEN_FLAGA_X 40
//MAPA 2:
#define MAPA_DWA_PLATF_JEDEN_POCZ 0
#define MAPA_DWA_PLATF_JEDEN_DLUG 50
#define MAPA_DWA_DRABINA_JEDEN_X 65
#define MAPA_DWA_TROFEUM_JEDEN_X 30
#define MAPA_DWA_PLATF_DWA_POCZ 80
#define MAPA_DWA_PLATF_DWA_DLUG 180
#define MAPA_DWA_PLATF_TRZY_POCZ 380
#define MAPA_DWA_PLATF_TRZY_DLUG 180
#define MAPA_DWA_PLATF_CZTERY_POCZ 590
#define MAPA_DWA_PLATF_CZTERY_DLUG 50
#define MAPA_DWA_PLATF_PIEC_POCZ 0
#define MAPA_DWA_PLATF_PIEC_DLUG 150
#define MAPA_DWA_PLATF_SZESC_POCZ 220
#define MAPA_DWA_PLATF_SZESC_DLUG 200
#define MAPA_DWA_DRABINA_DWA_X 575
#define MAPA_DWA_DRABINA_TRZY_X 435
#define MAPA_DWA_PLATF_SIEDEM_POCZ 450
#define MAPA_DWA_PLATF_SIEDEM_DLUG 140
#define MAPA_DWA_DRABINA_CZTERY_X 15
#define MAPA_DWA_PLATF_OSIEM_POCZ 30
#define MAPA_DWA_PLATF_OSIEM_DLUG 50
#define MAPA_DWA_PLATF_DZIEWIEC_POCZ 160
#define MAPA_DWA_PLATF_DZIEWIEC_DLUG 200
#define MAPA_DWA_TROFEUM_DWA_X 320
#define MAPA_DWA_DRABINA_PIEC_X 375
#define MAPA_DWA_PLATF_DZIESIEC_POCZ 390
#define MAPA_DWA_PLATF_DZIESIEC_DLUG 90
#define MAPA_DWA_PLATF_JEDENASCIE_POCZ 550
#define MAPA_DWA_PLATF_JEDENASCIE_DLUG 90
#define MAPA_DWA_PLATF_DWANASCIE_POCZ 0
#define MAPA_DWA_PLATF_DWANASCIE_DLUG 40
#define MAPA_DWA_PLATF_TRZYNASCIE_POCZ 100
#define MAPA_DWA_PLATF_TRZYNASCIE_DLUG 130
#define MAPA_DWA_DRABINA_SZESC_X 245
#define MAPA_DWA_PLATF_CZTERNASCIE_POCZ 260
#define MAPA_DWA_PLATF_CZTERNASCIE_DLUG 300
#define MAPA_DWA_PLATF_PIETNASCIE_POCZ 0
#define MAPA_DWA_PLATF_PIETNASCIE_DLUG 140
#define MAPA_DWA_DRABINA_SIEDEM_X 155
#define MAPA_DWA_PLATF_SZESNASCIE_POCZ 170
#define MAPA_DWA_PLATF_SZESNASCIE_DLUG 140
#define MAPA_DWA_PLATF_SIEDEMNASCIE_POCZ 400
#define MAPA_DWA_PLATF_SIEDEMNASCIE_DLUG 240
#define MAPA_DWA_FLAGA_X 40
//MAPA 3:
#define MAPA_TRZY_PLATF_JEDEN_POCZ 0
#define MAPA_TRZY_PLATF_JEDEN_DLUG 200
#define MAPA_TRZY_DRABINA_JEDEN_X 215
#define MAPA_TRZY_TROFEUM_JEDEN_X 320
#define MAPA_TRZY_PLATF_JEDEN_POCZ 0
#define MAPA_TRZY_PLATF_JEDEN_DLUG 200
#define MAPA_TRZY_PLATF_DWA_POCZ 230
#define MAPA_TRZY_PLATF_DWA_DLUG 180
#define MAPA_TRZY_DRABINA_DWA_X 425
#define MAPA_TRZY_PLATF_TRZY_POCZ 440
#define MAPA_TRZY_PLATF_TRZY_DLUG 200
#define MAPA_TRZY_PLATF_CZTERY_POCZ 0
#define MAPA_TRZY_PLATF_CZTERY_DLUG 100
#define MAPA_TRZY_DRABINA_TRZY_X 115
#define MAPA_TRZY_PLATF_PIEC_POCZ 130
#define MAPA_TRZY_PLATF_PIEC_DLUG 120
#define MAPA_TRZY_PLATF_SZESC_POCZ 390
#define MAPA_TRZY_PLATF_SZESC_DLUG 120
#define MAPA_TRZY_DRABINA_CZTERY_X 525
#define MAPA_TRZY_PLATF_SIEDEM_POCZ 540
#define MAPA_TRZY_PLATF_SIEDEM_DLUG 100
#define MAPA_TRZY_PLATF_OSIEM_POCZ 65
#define MAPA_TRZY_PLATF_OSIEM_DLUG 130
#define MAPA_TRZY_DRABINA_PIEC_X 430
#define MAPA_TRZY_PLATF_DZIEWIEC_POCZ 445
#define MAPA_TRZY_PLATF_DZIEWIEC_DLUG 130
#define MAPA_TRZY_PLATF_DZIESIEC_POCZ 0
#define MAPA_TRZY_PLATF_DZIESIEC_DLUG 130
#define MAPA_TRZY_TROFEUM_DWA_X 50
#define MAPA_TRZY_PLATF_JEDENASCIE_POCZ 280
#define MAPA_TRZY_PLATF_JEDENASCIE_DLUG 245
#define MAPA_TRZY_TROFEUM_TRZY_X 540
#define MAPA_TRZY_PLATF_DWANASCIE_POCZ 555
#define MAPA_TRZY_PLATF_DWANASCIE_DLUG 45
#define MAPA_TRZY_PLATF_TRZYNASCIE_POCZ 615
#define MAPA_TRZY_PLATF_TRZYNASCIE_DLUG 25
#define MAPA_TRZY_DRABINA_SZESC_X 385
#define MAPA_TRZY_PLATF_CZTERNASCIE_POCZ 400
#define MAPA_TRZY_PLATF_CZTERNASCIE_DLUG 240
#define MAPA_TRZY_FLAGA_X 600

struct deklaracjeSDLi {
	SDL_Event event;
	SDL_Surface* screen, * charset;
	SDL_Surface* flaga_jeden, * flaga_dwa, * flaga_trzy;
	SDL_Surface* ludzik, * tytul, * the_end;
	SDL_Texture* scrtex;
	SDL_Window* window;
	SDL_Renderer* renderer;
}SDL;

struct Postac {
	double polo_x = START_X;
	double polo_y = START_Y;
	double poziom = POZIOM_ZERO;
}osoba;

struct drabina_tab {
	SDL_Surface* drabina;
	double x[ILOSC_DRABIN_W_GRZE];
	double y[ILOSC_DRABIN_W_GRZE];
}drabina;

struct trofeum_tab {
	SDL_Surface* trofeum;
	double x[ILOSC_MAP][TROFEA_NA_MAPE];
	double y[ILOSC_MAP][TROFEA_NA_MAPE];
	bool zebrane [ILOSC_MAP][TROFEA_NA_MAPE];
}trofeum;

struct zmienne {
	int t1, t2, quit, frames, przerwij, rc;
	int mapa = 0;
	double delta, fpsTimer, fps, distance, worldTime, punkty, premia, wynik;
	bool koniec = false;
	bool stop = false;
	char text[TEXT];
}zmienne;

struct klawisze {
	bool gora;
	bool dol;
	bool lewo;
	bool prawo;
}klawisze;

int wczytywanie(struct deklaracjeSDLi* SDL) {
	SDL->charset = SDL_LoadBMP("./cs8x8.bmp");// wczytanie obrazka cs8x8.bmp
	if (SDL->charset == NULL) {
		printf("SDL_LoadBMP(cs8x8.bmp) error: %s\n", SDL_GetError());
		SDL_FreeSurface(SDL->screen);
		SDL_DestroyTexture(SDL->scrtex);
		SDL_DestroyWindow(SDL->window);
		SDL_DestroyRenderer(SDL->renderer);
		SDL_Quit();
		return 1;
	};
	SDL_SetColorKey(SDL->charset, true, 0x000000);

	drabina.drabina = SDL_LoadBMP("./drabina.bmp");//drabina
	if (drabina.drabina == NULL) {
		printf("SDL_LoadBMP(drabina.bmp) error: %s\n", SDL_GetError());
		SDL_FreeSurface(SDL->charset);
		SDL_FreeSurface(SDL->screen);
		SDL_DestroyTexture(SDL->scrtex);
		SDL_DestroyWindow(SDL->window);
		SDL_DestroyRenderer(SDL->renderer);
		SDL_Quit();
		return 1;
	};

	SDL->flaga_jeden = SDL_LoadBMP("./flaga1.bmp");//flaga1
	if (SDL->flaga_jeden == NULL) {
		printf("SDL_LoadBMP(flaga1.bmp) error: %s\n", SDL_GetError());
		SDL_FreeSurface(SDL->charset);
		SDL_FreeSurface(SDL->screen);
		SDL_DestroyTexture(SDL->scrtex);
		SDL_DestroyWindow(SDL->window);
		SDL_DestroyRenderer(SDL->renderer);
		SDL_Quit();
		return 1;
	};

	SDL->flaga_dwa = SDL_LoadBMP("./flaga2.bmp");//flaga2
	if (SDL->flaga_dwa == NULL) {
		printf("SDL_LoadBMP(flaga2.bmp) error: %s\n", SDL_GetError());
		SDL_FreeSurface(SDL->charset);
		SDL_FreeSurface(SDL->screen);
		SDL_DestroyTexture(SDL->scrtex);
		SDL_DestroyWindow(SDL->window);
		SDL_DestroyRenderer(SDL->renderer);
		SDL_Quit();
		return 1;
	};

	SDL->flaga_trzy = SDL_LoadBMP("./flaga3.bmp");//flaga2
	if (SDL->flaga_trzy == NULL) {
		printf("SDL_LoadBMP(flaga3.bmp) error: %s\n", SDL_GetError());
		SDL_FreeSurface(SDL->charset);
		SDL_FreeSurface(SDL->screen);
		SDL_DestroyTexture(SDL->scrtex);
		SDL_DestroyWindow(SDL->window);
		SDL_DestroyRenderer(SDL->renderer);
		SDL_Quit();
		return 1;
	};

	SDL->ludzik = SDL_LoadBMP("./ludzik.bmp");//ludzik
	if (SDL->ludzik == NULL) {
		printf("SDL_LoadBMP(ludzik.bmp) error: %s\n", SDL_GetError());
		SDL_FreeSurface(SDL->charset);
		SDL_FreeSurface(SDL->screen);
		SDL_DestroyTexture(SDL->scrtex);
		SDL_DestroyWindow(SDL->window);
		SDL_DestroyRenderer(SDL->renderer);
		SDL_Quit();
		return 1;
	};

	trofeum.trofeum = SDL_LoadBMP("./trofeum.bmp");//trofeum
	if (trofeum.trofeum == NULL) {
		printf("SDL_LoadBMP(trofeum.bmp) error: %s\n", SDL_GetError());
		SDL_FreeSurface(SDL->charset);
		SDL_FreeSurface(SDL->screen);
		SDL_DestroyTexture(SDL->scrtex);
		SDL_DestroyWindow(SDL->window);
		SDL_DestroyRenderer(SDL->renderer);
		SDL_Quit();
		return 1;
	};

	SDL->tytul = SDL_LoadBMP("./tytul.bmp");//napis w menu
	if (SDL->tytul == NULL) {
		printf("SDL_LoadBMP(tytul.bmp) error: %s\n", SDL_GetError());
		SDL_FreeSurface(SDL->charset);
		SDL_FreeSurface(SDL->screen);
		SDL_DestroyTexture(SDL->scrtex);
		SDL_DestroyWindow(SDL->window);
		SDL_DestroyRenderer(SDL->renderer);
		SDL_Quit();
		return 1;
	};

	SDL->the_end = SDL_LoadBMP("./the_end.bmp"); //napis na koniec
	if (SDL->the_end == NULL) {
		printf("SDL_LoadBMP(the_end.bmp) error: %s\n", SDL_GetError());
		SDL_FreeSurface(SDL->charset);
		SDL_FreeSurface(SDL->screen);
		SDL_DestroyTexture(SDL->scrtex);
		SDL_DestroyWindow(SDL->window);
		SDL_DestroyRenderer(SDL->renderer);
		SDL_Quit();
		return 1;
	};
}
void DrawString(SDL_Surface* screen, int x, int y, const char* text, SDL_Surface* charset) {
	int px, py, c;
	SDL_Rect s, d;
	s.w = 8;
	s.h = 8;
	d.w = 8;
	d.h = 8;
	while (*text) {
		c = *text & 255;
		px = (c % 16) * 8;
		py = (c / 16) * 8;
		s.x = px;
		s.y = py;
		d.x = x;
		d.y = y;
		SDL_BlitSurface(charset, &s, screen, &d);
		x += 8;
		text++;
	};
};
void DrawSurface(SDL_Surface* screen, SDL_Surface* sprite, int x, int y) {
	SDL_Rect dest;
	dest.x = x - sprite->w / 2;
	dest.y = y - sprite->h / 2;
	dest.w = sprite->w;
	dest.h = sprite->h;
	SDL_BlitSurface(sprite, NULL, screen, &dest);
};
void DrawPixel(SDL_Surface* surface, int x, int y, Uint32 color) {
	int bpp = surface->format->BytesPerPixel;
	Uint8* p = (Uint8*)surface->pixels + y * surface->pitch + x * bpp;
	*(Uint32*)p = color;
};
void DrawLine(SDL_Surface* screen, int x, int y, int l, int dx, int dy, Uint32 color) {
	for (int i = 0; i < l; i++) {
		DrawPixel(screen, x, y, color);
		x += dx;
		y += dy;
	};
};
void DrawRectangle(SDL_Surface* screen, int x, int y, int l, int k, Uint32 outlineColor, Uint32 fillColor) {
	int i;
	DrawLine(screen, x, y, k, 0, 1, outlineColor);
	DrawLine(screen, x + l - 1, y, k, 0, 1, outlineColor);
	DrawLine(screen, x, y, l, 1, 0, outlineColor);
	DrawLine(screen, x, y + k - 1, l, 1, 0, outlineColor);
	for (i = y + 1; i < y + k - 1; i++)
		DrawLine(screen, x + 1, i, l - 2, 1, 0, fillColor);
};

void timer(struct zmienne* zmienne) {
	if (zmienne->koniec == false)
		zmienne->t2 = SDL_GetTicks();
	
	zmienne->delta = (zmienne->t2 - zmienne->t1) * 0.001; 
	zmienne->t1 = zmienne->t2;
	zmienne->worldTime += zmienne->delta;

	zmienne->fpsTimer += zmienne->delta;
	if (zmienne->fpsTimer > SEKUNDY_MIEDZY_ODSWIERZENIAMI) {
		zmienne->fps = zmienne->frames * WSPOLCZYNNIK_ODSWIERZENIA;
		zmienne->frames = 0;
		zmienne->fpsTimer -= SEKUNDY_MIEDZY_ODSWIERZENIAMI;
	};
}

//RUCHY
bool mozliwoscRuchuPoDrabinieGora(struct drabina_tab drabina, struct Postac* osoba) {
	bool czy_mozna = false;

	for (int i = 0; i < ILOSC_DRABIN_W_GRZE; i++) {
		if (osoba->polo_x <= drabina.x[i] + (POLOWA_DRABINY_X - POLOWA_POSTACI) && osoba->polo_x >= drabina.x[i] - (POLOWA_DRABINY_X - POLOWA_POSTACI)) {
			if (osoba->polo_y <= drabina.y[i] + (POLOWA_DRABINY_Y + POLOWA_POSTACI) && osoba->polo_y > drabina.y[i] - (POLOWA_DRABINY_Y + POLOWA_POSTACI))
				czy_mozna = true;
			break;
		}
	}
	return czy_mozna;

}

bool mozliwoscRuchuPoDrabinieDol(struct drabina_tab drabina, struct Postac* osoba) {
	bool czy_mozna = false;

	for (int i = 0; i < ILOSC_DRABIN_W_GRZE; i++) {
		if (osoba->polo_x <= drabina.x[i] + (POLOWA_DRABINY_X - POLOWA_POSTACI) && osoba->polo_x >= drabina.x[i] - (POLOWA_DRABINY_X - POLOWA_POSTACI)) {
			if (osoba->polo_y < drabina.y[i] + (POLOWA_DRABINY_Y - POLOWA_POSTACI) && osoba->polo_y >= drabina.y[i] - (POLOWA_DRABINY_Y + POLOWA_POSTACI))
				czy_mozna = true;
			break;
		}
	}
	return czy_mozna;

}

void ruchGora(struct Postac* ktos, struct drabina_tab drabina) {
	
	if (mozliwoscRuchuPoDrabinieGora(drabina, &osoba)) { //sprawdzanie przekroczenia okna
		double i = ktos->polo_y;
		ktos->polo_y -= RUCH * zmienne.delta;
		for (int j = 0; j < ILOSC_POZIOMOW; j++) {
			if (i + POLOWA_POSTACI > POZIOM_ZERO-j*POZIOM_I_NAD && ktos->polo_y + POLOWA_POSTACI < POZIOM_ZERO - j * POZIOM_I_NAD) {
				ktos->polo_y = POZIOM_ZERO - j * POZIOM_I_NAD - POLOWA_POSTACI;
			}
		}
	}
}

void ruchDol(struct Postac* ktos, struct drabina_tab drabina) {
	
	if (mozliwoscRuchuPoDrabinieDol(drabina, &osoba)) {  //sprawdzanie przekroczenia okna
		double i = ktos->polo_y;
		ktos->polo_y += RUCH * zmienne.delta;
		for (int j = 0; j < ILOSC_POZIOMOW; j++) {
			if (i + POLOWA_POSTACI < POZIOM_ZERO - j * POZIOM_I_NAD && ktos->polo_y + POLOWA_POSTACI > POZIOM_ZERO - j * POZIOM_I_NAD) {
				ktos->polo_y = POZIOM_ZERO - j * POZIOM_I_NAD - POLOWA_POSTACI;
			}
		}
	}
}

bool ruchNaDanymPietrze(struct Postac* ktos) {
	bool mozna = false;
	for (int i = 0; i < ILOSC_POZIOMOW; i++) {
		if (ktos->polo_y <= SCREEN_HEIGHT - (SZEROKOSC_PODSTAWY + POLOWA_POSTACI + POZIOM_I_NAD * i) + BLAD_PIETRA &&
			ktos->polo_y >= SCREEN_HEIGHT - (SZEROKOSC_PODSTAWY + POLOWA_POSTACI + POZIOM_I_NAD * i) - BLAD_PIETRA)
			mozna = true;
	}
	return mozna;
}

void ruchLewo(struct Postac* ktos) {
	if (ruchNaDanymPietrze(&osoba) && ktos->polo_x - RUCH*zmienne.delta >= 0 + POLOWA_POSTACI)//sprawdzanie przekroczenia okna
		ktos->polo_x -= RUCH * zmienne.delta;
}

void ruchPrawo(struct Postac* ktos) {
	if (ruchNaDanymPietrze(&osoba) && ktos->polo_x + RUCH*zmienne.delta <= SCREEN_WIDTH - POLOWA_POSTACI)//sprawdzanie przekroczenia okna
		ktos->polo_x += RUCH * zmienne.delta;
}

void danyPoziom(struct Postac* osoba) {
	if (osoba->polo_y == POZIOM_ZERO - POLOWA_POSTACI)
		osoba->poziom = osoba->polo_y;
	else if (osoba->polo_y == POZIOM_JEDEN - POLOWA_POSTACI)
		osoba->poziom = osoba->polo_y;
	else if (osoba->polo_y == POZIOM_DWA - POLOWA_POSTACI)
		osoba->poziom = osoba->polo_y;
	else if (osoba->polo_y == POZIOM_TRZY - POLOWA_POSTACI)
		osoba->poziom = osoba->polo_y;
	else if (osoba->polo_y == POZIOM_CZTERY - POLOWA_POSTACI)
		osoba->poziom = osoba->polo_y;
}

void skok(struct Postac* osoba, struct drabina_tab drabina) {
	danyPoziom(osoba);
	if (osoba->polo_y == osoba->poziom) {
		for (int i = 0; i < ILOSC_DRABIN_W_GRZE; i++) {
			if (osoba->polo_x <= drabina.x[i] + (POLOWA_DRABINY_X - POLOWA_POSTACI) && osoba->polo_x >= drabina.x[i] - (POLOWA_DRABINY_X - POLOWA_POSTACI)) {
				return;
			}
		}
		osoba->polo_y -= POZIOM_I_NAD;
	}
}

//FUNKCJE GRY
void polozenieStartowe(struct Postac* ktos) {
	ktos->polo_x = START_X;
	ktos->polo_y = START_Y;
}
void nowaGra(struct zmienne* zmienne, struct trofeum_tab* trofeum) {
	zmienne->koniec = false;
	zmienne->mapa = 1;
	zmienne->punkty = 0;
	zmienne->wynik = 0;
	zmienne->premia = 0;
	zmienne->worldTime = 0;
	zmienne->t1 = SDL_GetTicks();
	int j = 0;
	for (int i = 0; i < TROFEA_NA_MAPE; i++) {
		trofeum->zebrane[j][i] = false;
	}
	zmienne->stop = false;
}

void nastepnaMapa(struct zmienne* zmienne, struct Postac* osoba, struct trofeum_tab* trofeum) {
	zmienne->mapa++;
	zmienne->punkty += PUNKTY_MAPA;
	int j = zmienne->mapa-1;
	for (int i = 0; i < TROFEA_NA_MAPE; i++) {
		trofeum->zebrane[j][i] = false;
	}
	polozenieStartowe(osoba);
}

//TROFEA
bool czyDodajemyPunkty(struct Postac* osoba, struct trofeum_tab* trofeum) {
	bool dodaj = false;

	int j = zmienne.mapa-1;
		for (int i = 0; i < TROFEA_NA_MAPE; i++) {
			if (osoba->polo_x >= trofeum->x[j][i] - POLOWA_TROFEUM && osoba->polo_x <= trofeum->x[j][i] + POLOWA_TROFEUM &&
				osoba->polo_y == trofeum->y[j][i] - (POLOWA_POSTACI - POLOWA_TROFEUM) && trofeum->zebrane[j][i] == false) {
					trofeum->x[j][i] += 700;
					trofeum->zebrane[j][i] = true;
				dodaj = true;
				break;
			}
	}
	return dodaj;
}

void dodajTrofeum(struct zmienne* zmienne, struct Postac* osoba) {
	if (czyDodajemyPunkty(osoba, &trofeum) && zmienne->stop == false) {
		zmienne->punkty += PUNKTY_TROFEUM;
	}
}

//RESZTA FUNKCJI Z SZABLONU:
void zwolnieniePowierzchniIWyjscie(struct deklaracjeSDLi* SDL) {
	SDL_FreeSurface(SDL->charset);
	SDL_FreeSurface(SDL->screen);
	SDL_DestroyTexture(SDL->scrtex);
	SDL_DestroyRenderer(SDL->renderer);
	SDL_DestroyWindow(SDL->window);
	SDL_Quit();
}
int wyjscieDoKonsoli() {
	printf("Wyjscie printfa trafia do tego okienka:\n");

	if (SDL_Init(SDL_INIT_EVERYTHING) != 0) {
		printf("SDL_Init error: %s\n", SDL_GetError());
		return 1;
	}
}
int trybyEkranu(struct deklaracjeSDLi* SDL, struct zmienne* zmienne) {
	//tryb pelnoekranowy
	//rc = SDL_CreateWindowAndRenderer(0, 0, SDL_WINDOW_FULLSCREEN_DESKTOP, &window, &renderer);
	zmienne->rc = SDL_CreateWindowAndRenderer(SCREEN_WIDTH, SCREEN_HEIGHT, 0,
		&SDL->window, &SDL->renderer);
	if (zmienne->rc != 0) {
		SDL_Quit();
		printf("SDL_CreateWindowAndRenderer error: %s\n", SDL_GetError());
		return 1;
	};
}
void daneEkranu(struct deklaracjeSDLi* SDL) {
	SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "linear");
	SDL_RenderSetLogicalSize(SDL->renderer, SCREEN_WIDTH, SCREEN_HEIGHT);
	SDL_SetRenderDrawColor(SDL->renderer, 0, 0, 0, 255);

	SDL_SetWindowTitle(SDL->window, "King Donkey, Michal Mrowicki - s197982");

	SDL->screen = SDL_CreateRGBSurface(0, SCREEN_WIDTH, SCREEN_HEIGHT, 32,
		0x00FF0000, 0x0000FF00, 0x000000FF, 0xFF000000);

	SDL->scrtex = SDL_CreateTexture(SDL->renderer, SDL_PIXELFORMAT_ARGB8888,
		SDL_TEXTUREACCESS_STREAMING,
		SCREEN_WIDTH, SCREEN_HEIGHT);
}

//PLANSZE Z NAPISAMI:
void start() {
	wczytywanie(&SDL);
	wyjscieDoKonsoli();
	trybyEkranu(&SDL, &zmienne);
	daneEkranu(&SDL);
	SDL_ShowCursor(SDL_DISABLE);
	zmienne.t1 = SDL_GetTicks();
}

void menu() {
	DrawRectangle(SDL.screen, MARGINES, MARGINES, SCREEN_WIDTH - MARGINES * 2, SCREEN_HEIGHT - MARGINES * 2, CZERWONY, NIEBIESKI);	// tekst informacyjny / info text
	DrawSurface(SDL.screen, SDL.tytul, SCREEN_WIDTH / 2, TYTUL_POLOWA_Y + ODSTEP_TYTULU);

	sprintf(zmienne.text, "-  M  E  N  U  -");
	DrawString(SDL.screen, SDL.screen->w / 2 - strlen(zmienne.text) * 8 / 2, PADDING * 2, zmienne.text, SDL.charset);
	sprintf(zmienne.text, "Wybierz mape:");
	DrawString(SDL.screen, SDL.screen->w / 2 - strlen(zmienne.text) * 8 / 2, PADDING * 2 + ROZNICA, zmienne.text, SDL.charset);
	sprintf(zmienne.text, "1 - czarna");
	DrawString(SDL.screen, SDL.screen->w / 2 - strlen(zmienne.text) * 8 / 2, PADDING * 2 + ROZNICA * 2, zmienne.text, SDL.charset);
	sprintf(zmienne.text, "2 - zielona");
	DrawString(SDL.screen, SDL.screen->w / 2 - strlen(zmienne.text) * 8 / 2, PADDING * 2 + ROZNICA * 3, zmienne.text, SDL.charset);
	sprintf(zmienne.text, "3 - niebieska");
	DrawString(SDL.screen, SDL.screen->w / 2 - strlen(zmienne.text) * 8 / 2, PADDING * 2 + ROZNICA * 4, zmienne.text, SDL.charset);
	sprintf(zmienne.text, "Esc - wyjscie");
	DrawString(SDL.screen, SDL.screen->w / 2 - strlen(zmienne.text) * 8 / 2, PADDING * 2 + ROZNICA * 5, zmienne.text, SDL.charset);

	SDL_UpdateTexture(SDL.scrtex, NULL, SDL.screen->pixels, SDL.screen->pitch);
	SDL_RenderCopy(SDL.renderer, SDL.scrtex, NULL, NULL);//	SDL_RenderClear(renderer);
	SDL_RenderPresent(SDL.renderer);
}

void info() {
	DrawRectangle(SDL.screen, 4, 4, SCREEN_WIDTH - 8, WYSOKOSC_INFO, CZARNY, SZARY);// tekst informacyjny / info text
	sprintf(zmienne.text, "King Donkey, czas = %.1lf s  %.0lf klatek / s, punkty = %.0lf", zmienne.worldTime, zmienne.fps, zmienne.punkty);
	DrawString(SDL.screen, SDL.screen->w / 2 - strlen(zmienne.text) * 8 / 2, INFO_LINIA_JEDEN, zmienne.text, SDL.charset);
	sprintf(zmienne.text, "Esc - wyjscie, \033 prawo, \032 lewo, \030 gora, \031 dol, spacja - skok, n - nowa gra");
	DrawString(SDL.screen, SDL.screen->w / 2 - strlen(zmienne.text) * 8 / 2, INFO_LINIA_DWA, zmienne.text, SDL.charset);
	sprintf(zmienne.text, "Zrealizowano: 1, 2, 3, 4, A, B, D(a,g), F                 m - menu");
	DrawString(SDL.screen, SDL.screen->w / 2 - strlen(zmienne.text) * 8 / 2, INFO_LINIA_TRZY, zmienne.text, SDL.charset);

	SDL_UpdateTexture(SDL.scrtex, NULL, SDL.screen->pixels, SDL.screen->pitch);
	SDL_RenderCopy(SDL.renderer, SDL.scrtex, NULL, NULL);		//	SDL_RenderClear(renderer);
	SDL_RenderPresent(SDL.renderer);
}

void koniec(struct Postac* osoba, struct zmienne* zmienne) {
	if (osoba->polo_x >= THE_END_X_POCZ && osoba->polo_x <= THE_END_X_KONC && osoba->polo_y == THE_END_Y) {

		zmienne->koniec = true;
		DrawSurface(SDL.screen, SDL.the_end, SCREEN_WIDTH / 2, THE_END_Y_BITMAPA);
		zmienne->premia = WSPOLCZYNNIK_PREMII / zmienne->worldTime;
		zmienne->wynik = zmienne->punkty + zmienne->premia;
		DrawRectangle(SDL.screen, KONIEC_X, KONIEC_Y, KONIEC_SZEROKOSC, KONIEC_WYSOKOSC, CZARNY, SZARY);	// tekst informacyjny / info text
		sprintf(zmienne->text, "Czas = %.1lf  Punkty = %.0lf", zmienne->worldTime, zmienne->punkty);
		DrawString(SDL.screen, SDL.screen->w / 2 - strlen(zmienne->text) * 8 / 2, KONIEC_LINIA_JEDEN, zmienne->text, SDL.charset);
		sprintf(zmienne->text, "Premia (%d:czas) = %.0lf", WSPOLCZYNNIK_PREMII,zmienne->premia);
		DrawString(SDL.screen, SDL.screen->w / 2 - strlen(zmienne->text) * 8 / 2, KONIEC_LINIA_DWA, zmienne->text, SDL.charset);
		sprintf(zmienne->text, "Wynik (premia+punkty) = %.0lf ", zmienne->wynik);
		DrawString(SDL.screen, SDL.screen->w / 2 - strlen(zmienne->text) * 8 / 2, KONIEC_LINIA_TRZY, zmienne->text, SDL.charset);
		sprintf(zmienne->text, "Esc - wyjscie, n - nowa gra");
		DrawString(SDL.screen, SDL.screen->w / 2 - strlen(zmienne->text) * 8 / 2, KONIEC_LINIA_CZTERY, zmienne->text, SDL.charset);
	}
}

//MAPA 1:
void spadekJedenMapaJeden(struct Postac* ktos) {
	if (ktos->polo_x >= MAPA_JEDEN_PLATF_JEDEN_POCZ-MAPA_JEDEN_PLATF_JEDEN_POCZ + POLOWA_POSTACI 
		&& ktos->polo_x <= MAPA_JEDEN_PLATF_JEDEN_POCZ - POLOWA_POSTACI 
		&& ktos->polo_y == POZIOM_JEDEN - POLOWA_POSTACI) {
		ktos->polo_y += POZIOM_I_NAD;
	}
	else if (ktos->polo_x >= MAPA_JEDEN_DRABINA_JEDEN_X+POLOWA_DRABINY_X + POLOWA_POSTACI 
		&& ktos->polo_x <= MAPA_JEDEN_PLATF_DWA_POCZ - POLOWA_POSTACI 
		&& ktos->polo_y == POZIOM_JEDEN - POLOWA_POSTACI) {
		ktos->polo_y += POZIOM_I_NAD;
	}
}
void spadekDwaMapaJeden(struct Postac* ktos) {
	if (ktos->polo_x >= 0 + POLOWA_POSTACI 
		&& ktos->polo_x <= MAPA_JEDEN_PLATF_TRZY_POCZ - POLOWA_POSTACI 
		&& ktos->polo_y == POZIOM_DWA - POLOWA_POSTACI) {
		ktos->polo_y += POZIOM_I_NAD;
	}
	else if (ktos->polo_x >= MAPA_JEDEN_DRABINA_DWA_X+POLOWA_DRABINY_X + POLOWA_POSTACI 
		&& ktos->polo_x <= MAPA_JEDEN_PLATF_CZTERY_POCZ - POLOWA_POSTACI 
		&& ktos->polo_y == POZIOM_DWA - POLOWA_POSTACI) {
		ktos->polo_y += POZIOM_I_NAD;
	}
	else if (ktos->polo_x >= MAPA_JEDEN_PLATF_CZTERY_POCZ+ MAPA_JEDEN_PLATF_CZTERY_DLUG + POLOWA_POSTACI 
		&& ktos->polo_x <= MAPA_JEDEN_PLATF_PIEC_POCZ - POLOWA_POSTACI 
		&& ktos->polo_y == POZIOM_DWA - POLOWA_POSTACI) {
		ktos->polo_y += POZIOM_I_NAD;
	}
	else if (ktos->polo_x >= MAPA_JEDEN_PLATF_PIEC_POCZ + MAPA_JEDEN_PLATF_PIEC_DLUG + POLOWA_POSTACI
		&& ktos->polo_y == POZIOM_DWA - POLOWA_POSTACI) {
		ktos->polo_y += POZIOM_I_NAD;
	}
}
void spadekTrzyMapaJeden(struct Postac* ktos) {
	if (ktos->polo_x >= MAPA_JEDEN_DRABINA_TRZY_X + POLOWA_POSTACI 
		&& ktos->polo_x <= MAPA_JEDEN_PLATF_SIEDEM_POCZ - POLOWA_POSTACI 
		&& ktos->polo_y == POZIOM_TRZY - POLOWA_POSTACI) {
		ktos->polo_y += POZIOM_I_NAD;
	}
	else if (ktos->polo_x >= MAPA_JEDEN_PLATF_SIEDEM_POCZ + MAPA_JEDEN_PLATF_SIEDEM_DLUG + POLOWA_POSTACI 
		&& ktos->polo_x <= MAPA_JEDEN_PLATF_OSIEM_POCZ - POLOWA_POSTACI 
		&& ktos->polo_y == POZIOM_TRZY - POLOWA_POSTACI) {
		ktos->polo_y += POZIOM_I_NAD;
	}
}
void spadekCzteryMapaJeden(struct Postac* ktos) {
	if (ktos->polo_x >= MAPA_JEDEN_PLATF_DZIEWIEC_POCZ + MAPA_JEDEN_PLATF_DZIEWIEC_DLUG + POLOWA_DRABINY_X*2 + POLOWA_POSTACI 
		&& ktos->polo_x <= MAPA_JEDEN_PLATF_DZIESIEC_POCZ - POLOWA_POSTACI
		&& ktos->polo_y == POZIOM_CZTERY - POLOWA_POSTACI) {
		ktos->polo_y += POZIOM_I_NAD;
	}
	else if (ktos->polo_x >= MAPA_JEDEN_PLATF_DZIESIEC_POCZ +MAPA_JEDEN_PLATF_DZIESIEC_DLUG + POLOWA_POSTACI 
		&& ktos->polo_y == POZIOM_CZTERY - POLOWA_POSTACI) {
		ktos->polo_y += POZIOM_I_NAD;
	}
}
void spadekPiecMapaJeden(struct Postac* ktos) {
	if (ktos->polo_x >= MAPA_JEDEN_DRABINA_SZESC_X+POLOWA_DRABINY_X + POLOWA_POSTACI 
		&& ktos->polo_x <= MAPA_JEDEN_PLATF_DWANASCIE_POCZ - POLOWA_POSTACI && ktos->polo_y == POZIOM_PIEC - POLOWA_POSTACI) {
		ktos->polo_y += POZIOM_I_NAD;
	}
	else if (ktos->polo_x >= MAPA_JEDEN_PLATF_DWANASCIE_POCZ + MAPA_JEDEN_PLATF_DWANASCIE_DLUG + POLOWA_POSTACI 
		&& ktos->polo_x <= MAPA_JEDEN_DRABINA_SIEDEM_X-POLOWA_DRABINY_X && ktos->polo_y == POZIOM_PIEC - POLOWA_POSTACI) {
		ktos->polo_y += POZIOM_I_NAD;
	}
}
void poziomZeroIJedenMapaJeden(SDL_Surface* screen, struct drabina_tab* drabina, struct trofeum_tab* trofeum, 
	SDL_Surface* flaga_jeden, SDL_Surface* ludzik, struct Postac* ktos, int ramka, int wnetrze, int tlo) {
	SDL_FillRect(screen, NULL, tlo);
	DrawRectangle(screen, PODSTAWA, POZIOM_ZERO, SCREEN_WIDTH, SZEROKOSC_PODSTAWY, ramka, wnetrze);//podstawa

	DrawRectangle(screen, MAPA_JEDEN_PLATF_JEDEN_POCZ, POZIOM_JEDEN, MAPA_JEDEN_PLATF_JEDEN_DLUG, SZEROKOSC_POZIOMU, ramka, wnetrze);
	if (trofeum->zebrane[0][0] == false) {
		DrawSurface(screen, trofeum->trofeum, MAPA_JEDEN_TROFEUM_JEDEN_X, POZIOM_JEDEN - POLOWA_TROFEUM);//trofeum
		trofeum->x[0][0] = MAPA_JEDEN_TROFEUM_JEDEN_X;
		trofeum->y[0][0] = POZIOM_JEDEN - POLOWA_TROFEUM;
	}
	DrawSurface(screen, drabina->drabina, MAPA_JEDEN_DRABINA_JEDEN_X, POZIOM_JEDEN + POLOWA_DRABINY_Y);//drabina
	drabina->x[0] = MAPA_JEDEN_DRABINA_JEDEN_X;
	drabina->y[0] = POZIOM_JEDEN + POLOWA_DRABINY_Y;
	DrawRectangle(screen, MAPA_JEDEN_PLATF_DWA_POCZ, POZIOM_JEDEN, MAPA_JEDEN_PLATF_DWA_DLUG, SZEROKOSC_POZIOMU, ramka, wnetrze);
	spadekJedenMapaJeden(&osoba);
}

void poziomDwaITrzyMapaJeden(SDL_Surface* screen, struct drabina_tab* drabina, struct trofeum_tab* trofeum, 
	SDL_Surface* flaga_jeden, SDL_Surface* ludzik, struct Postac* ktos, int ramka, int wnetrze, int tlo) {

	DrawRectangle(screen, MAPA_JEDEN_PLATF_TRZY_POCZ, POZIOM_DWA, MAPA_JEDEN_PLATF_TRZY_DLUG, SZEROKOSC_POZIOMU, ramka, wnetrze);
	DrawSurface(screen, drabina->drabina, MAPA_JEDEN_DRABINA_DWA_X, POZIOM_DWA + POLOWA_DRABINY_Y);//drabina
	drabina->x[1] = MAPA_JEDEN_DRABINA_DWA_X;
	drabina->y[1] = POZIOM_DWA + POLOWA_DRABINY_Y;
	DrawRectangle(screen, MAPA_JEDEN_PLATF_CZTERY_POCZ, POZIOM_DWA, MAPA_JEDEN_PLATF_CZTERY_DLUG, SZEROKOSC_POZIOMU, ramka, wnetrze);
	DrawRectangle(screen, MAPA_JEDEN_PLATF_PIEC_POCZ, POZIOM_DWA, MAPA_JEDEN_PLATF_PIEC_DLUG, SZEROKOSC_POZIOMU, ramka, wnetrze);

	DrawRectangle(screen, MAPA_JEDEN_PLATF_SZESC_POCZ, POZIOM_TRZY, MAPA_JEDEN_PLATF_SZESC_DLUG, SZEROKOSC_POZIOMU, ramka, wnetrze);
	DrawSurface(screen, drabina->drabina, MAPA_JEDEN_DRABINA_TRZY_X, POZIOM_TRZY + POLOWA_DRABINY_Y);//drabina
	drabina->x[2] = MAPA_JEDEN_DRABINA_TRZY_X;
	drabina->y[2] = POZIOM_TRZY + POLOWA_DRABINY_Y;
	DrawRectangle(screen, MAPA_JEDEN_PLATF_SIEDEM_POCZ, POZIOM_TRZY, MAPA_JEDEN_PLATF_SIEDEM_DLUG, SZEROKOSC_POZIOMU, ramka, wnetrze);
	DrawRectangle(screen, MAPA_JEDEN_PLATF_OSIEM_POCZ, POZIOM_TRZY, MAPA_JEDEN_PLATF_OSIEM_DLUG, SZEROKOSC_POZIOMU, ramka, wnetrze);
	if (trofeum->zebrane[0][1] == false) {//trofeum
		DrawSurface(screen, trofeum->trofeum, MAPA_JEDEN_TROFEUM_DWA_X, POZIOM_TRZY - POLOWA_TROFEUM);
		trofeum->x[0][1] = MAPA_JEDEN_TROFEUM_DWA_X;
		trofeum->y[0][1] = POZIOM_TRZY - POLOWA_TROFEUM;
	}
	spadekDwaMapaJeden(&osoba);
	spadekTrzyMapaJeden(&osoba);

}
void poziomCzteryIPiecMapaJeden(SDL_Surface* screen, struct drabina_tab* drabina, struct trofeum_tab* trofeum, 
	SDL_Surface* flaga_jeden, SDL_Surface* ludzik, struct Postac* ktos, int ramka, int wnetrze, int tlo) {
	DrawSurface(screen, drabina->drabina, MAPA_JEDEN_DRABINA_CZTERY_X, POZIOM_CZTERY + POLOWA_DRABINY_Y);//drabina
	drabina->x[3] = MAPA_JEDEN_DRABINA_CZTERY_X;
	drabina->y[3] = POZIOM_CZTERY + POLOWA_DRABINY_Y;
	DrawRectangle(screen, MAPA_JEDEN_PLATF_DZIEWIEC_POCZ, POZIOM_CZTERY, MAPA_JEDEN_PLATF_DZIEWIEC_DLUG, SZEROKOSC_POZIOMU, ramka, wnetrze);
	DrawSurface(screen, drabina->drabina, MAPA_JEDEN_DRABINA_PIEC_X, POZIOM_CZTERY + POLOWA_DRABINY_Y);//drabina
	drabina->x[4] = MAPA_JEDEN_DRABINA_PIEC_X;
	drabina->y[4] = POZIOM_CZTERY + POLOWA_DRABINY_Y;
	DrawRectangle(screen, MAPA_JEDEN_PLATF_DZIESIEC_POCZ, POZIOM_CZTERY, MAPA_JEDEN_PLATF_DZIESIEC_DLUG, SZEROKOSC_POZIOMU, ramka, wnetrze);

	DrawRectangle(screen, MAPA_JEDEN_PLATF_JEDENASCIE_POCZ, POZIOM_PIEC, MAPA_JEDEN_PLATF_JEDENASCIE_DLUG, SZEROKOSC_POZIOMU, ramka, wnetrze);
	DrawSurface(screen, drabina->drabina, MAPA_JEDEN_DRABINA_SZESC_X, POZIOM_PIEC + POLOWA_DRABINY_Y);//drabina
	drabina->x[5] = MAPA_JEDEN_DRABINA_SZESC_X;
	drabina->y[5] = POZIOM_PIEC + POLOWA_DRABINY_Y;
	DrawRectangle(screen, MAPA_JEDEN_PLATF_DWANASCIE_POCZ, POZIOM_PIEC, MAPA_JEDEN_PLATF_DWANASCIE_DLUG, SZEROKOSC_POZIOMU, ramka, wnetrze);
	DrawRectangle(screen, MAPA_JEDEN_PLATF_TRZYNASCIE_POCZ, POZIOM_PIEC, MAPA_JEDEN_PLATF_TRZYNASCIE_DLUG, SZEROKOSC_POZIOMU, ramka, wnetrze);
	DrawSurface(screen, drabina->drabina, MAPA_JEDEN_DRABINA_SIEDEM_X, POZIOM_PIEC + POLOWA_DRABINY_Y);//drabina
	drabina->x[6] = MAPA_JEDEN_DRABINA_SIEDEM_X;
	drabina->y[6] = POZIOM_PIEC + POLOWA_DRABINY_Y;
	DrawSurface(screen, flaga_jeden, MAPA_JEDEN_FLAGA_X, POZIOM_PIEC - POLOWA_FLAGI_Y);//flaga_jeden
	spadekCzteryMapaJeden(&osoba);//spadek 4
	spadekPiecMapaJeden(&osoba);//spadek 5
}

void rysujMapePierwsza(SDL_Surface* screen, struct drabina_tab* drabina, struct trofeum_tab* trofeum, 
	SDL_Surface* flaga_jeden, SDL_Surface* ludzik, struct Postac* ktos, int ramka, int wnetrze, int tlo) {

	poziomZeroIJedenMapaJeden(screen, drabina, trofeum, flaga_jeden, ludzik, &osoba, ramka, wnetrze, tlo);
	poziomDwaITrzyMapaJeden(screen, drabina, trofeum, flaga_jeden, ludzik, &osoba, ramka, wnetrze, tlo);
	poziomCzteryIPiecMapaJeden(screen, drabina, trofeum, flaga_jeden, ludzik, &osoba, ramka, wnetrze, tlo);
	DrawSurface(screen, ludzik, ktos->polo_x, ktos->polo_y);
	dodajTrofeum(&zmienne, &osoba);
}

//MAPA 2:
void spadekJedenMapaDwa(struct Postac* ktos) {
	if (ktos->polo_x >= MAPA_DWA_PLATF_DWA_POCZ+ MAPA_DWA_PLATF_DWA_DLUG  + POLOWA_DRABINY_X
		&& ktos->polo_x <= MAPA_DWA_PLATF_TRZY_POCZ - POLOWA_DRABINY_X
		&& ktos->polo_y == POZIOM_JEDEN - POLOWA_POSTACI) {
		ktos->polo_y += POZIOM_I_NAD;
	}
}
void spadekDwaMapaDwa(struct Postac* ktos) {
	if (ktos->polo_x >= MAPA_DWA_PLATF_PIEC_POCZ+MAPA_DWA_PLATF_PIEC_DLUG + POLOWA_POSTACI 
		&& ktos->polo_x <= MAPA_DWA_PLATF_SZESC_POCZ - POLOWA_POSTACI
		&& ktos->polo_y == POZIOM_DWA - POLOWA_POSTACI) {
		ktos->polo_y += POZIOM_I_NAD;
	}
	else if (ktos->polo_x >= MAPA_DWA_PLATF_SIEDEM_POCZ+ MAPA_DWA_PLATF_SIEDEM_DLUG + POLOWA_POSTACI
		&& ktos->polo_y == POZIOM_DWA - POLOWA_POSTACI) {
		ktos->polo_y += POZIOM_I_NAD;
	}
}
void spadekTrzyMapaDwa(struct Postac* ktos) {
	if (ktos->polo_x >= MAPA_DWA_PLATF_OSIEM_POCZ + MAPA_DWA_PLATF_OSIEM_DLUG + POLOWA_POSTACI
		&& ktos->polo_x <= MAPA_DWA_PLATF_DZIEWIEC_POCZ-POLOWA_POSTACI
		&& ktos->polo_y == POZIOM_TRZY - POLOWA_POSTACI) {
		ktos->polo_y += POZIOM_I_NAD;
	}
	else if (ktos->polo_x >= MAPA_DWA_PLATF_DZIESIEC_POCZ + MAPA_DWA_PLATF_DZIESIEC_DLUG + POLOWA_POSTACI 
		&& ktos->polo_x <= MAPA_DWA_PLATF_JEDENASCIE_POCZ-POLOWA_POSTACI && ktos->polo_y == POZIOM_TRZY - POLOWA_POSTACI) {
		ktos->polo_y += POZIOM_I_NAD;
	}
}
void spadekCzteryMapaDwa(struct Postac* ktos) {
	if (ktos->polo_x >= MAPA_DWA_PLATF_DWANASCIE_POCZ+ MAPA_DWA_PLATF_DWANASCIE_DLUG+POLOWA_POSTACI
		&& ktos->polo_x <= MAPA_DWA_PLATF_TRZYNASCIE_POCZ-POLOWA_POSTACI
		&& ktos->polo_y == POZIOM_CZTERY - POLOWA_POSTACI) {
		ktos->polo_y += POZIOM_I_NAD;
	}
	else if (ktos->polo_x >= MAPA_DWA_PLATF_CZTERNASCIE_POCZ + MAPA_DWA_PLATF_CZTERNASCIE_DLUG + POLOWA_POSTACI
		&& ktos->polo_y == POZIOM_CZTERY - POLOWA_POSTACI) {
		ktos->polo_y += POZIOM_I_NAD;
	}
}
void spadekPiecMapaDwa(struct Postac* ktos) {
	if (ktos->polo_x >= MAPA_DWA_PLATF_SZESNASCIE_POCZ+ MAPA_DWA_PLATF_SZESNASCIE_DLUG + POLOWA_POSTACI 
		&& ktos->polo_x <= MAPA_DWA_PLATF_SIEDEMNASCIE_POCZ - POLOWA_POSTACI
		&& ktos->polo_y == POZIOM_PIEC - POLOWA_POSTACI) {
		ktos->polo_y += POZIOM_I_NAD;
	}
}


void poziomZeroIJedenMapaDwa(SDL_Surface* screen, struct drabina_tab* drabina, struct trofeum_tab* trofeum, 
	SDL_Surface* flaga_dwa, SDL_Surface* ludzik, struct Postac* ktos, int ramka, int wnetrze, int tlo) {
	
	SDL_FillRect(screen, NULL, tlo);
	DrawRectangle(screen, PODSTAWA, POZIOM_ZERO, SCREEN_WIDTH, SZEROKOSC_PODSTAWY, ramka, wnetrze);//podloga

	DrawRectangle(screen, MAPA_DWA_PLATF_JEDEN_POCZ, POZIOM_JEDEN, MAPA_DWA_PLATF_JEDEN_DLUG, SZEROKOSC_POZIOMU, ramka, wnetrze);
	if (trofeum->zebrane[1][0] == false) {
		DrawSurface(screen, trofeum->trofeum, MAPA_DWA_TROFEUM_JEDEN_X, POZIOM_JEDEN - POLOWA_TROFEUM);//trofeum
		trofeum->x[1][0] = MAPA_DWA_TROFEUM_JEDEN_X;
		trofeum->y[1][0] = POZIOM_JEDEN - POLOWA_TROFEUM;
	}
	DrawSurface(screen, drabina->drabina, MAPA_DWA_DRABINA_JEDEN_X, POZIOM_JEDEN + POLOWA_DRABINY_Y);//drabina
	drabina->x[0] = MAPA_DWA_DRABINA_JEDEN_X;
	drabina->y[0] = POZIOM_JEDEN + POLOWA_DRABINY_Y;
	DrawRectangle(screen, MAPA_DWA_PLATF_DWA_POCZ, POZIOM_JEDEN, MAPA_DWA_PLATF_DWA_DLUG, SZEROKOSC_POZIOMU, ramka, wnetrze);
	DrawRectangle(screen, MAPA_DWA_PLATF_TRZY_POCZ, POZIOM_JEDEN, MAPA_DWA_PLATF_TRZY_DLUG, SZEROKOSC_POZIOMU, ramka, wnetrze);
	DrawRectangle(screen, MAPA_DWA_PLATF_CZTERY_POCZ, POZIOM_JEDEN, MAPA_DWA_PLATF_CZTERY_DLUG, SZEROKOSC_POZIOMU, ramka, wnetrze);
	DrawSurface(screen, drabina->drabina, MAPA_DWA_DRABINA_DWA_X, POZIOM_JEDEN + POLOWA_DRABINY_Y);//drabina2
	drabina->x[1] = MAPA_DWA_DRABINA_DWA_X;
	drabina->y[1] = POZIOM_JEDEN + POLOWA_DRABINY_Y;
	spadekJedenMapaDwa(&osoba);
}

void poziomDwaITrzyMapaDwa(SDL_Surface* screen, struct drabina_tab* drabina, struct trofeum_tab* trofeum, 
	SDL_Surface* flaga_dwa, SDL_Surface* ludzik, struct Postac* ktos, int ramka, int wnetrze, int tlo) {
	
	DrawRectangle(screen, MAPA_DWA_PLATF_PIEC_POCZ, POZIOM_DWA, MAPA_DWA_PLATF_PIEC_DLUG, SZEROKOSC_POZIOMU, ramka, wnetrze);
	spadekDwaMapaDwa(&osoba);
	DrawRectangle(screen, MAPA_DWA_PLATF_SZESC_POCZ, POZIOM_DWA, MAPA_DWA_PLATF_SZESC_DLUG, SZEROKOSC_POZIOMU, ramka, wnetrze);
	DrawSurface(screen, drabina->drabina, MAPA_DWA_DRABINA_TRZY_X, POZIOM_DWA + POLOWA_DRABINY_Y);//drabina
	drabina->x[2] = MAPA_DWA_DRABINA_TRZY_X;
	drabina->y[2] = POZIOM_DWA + POLOWA_DRABINY_Y;
	DrawRectangle(screen, MAPA_DWA_PLATF_SIEDEM_POCZ, POZIOM_DWA, MAPA_DWA_PLATF_SIEDEM_DLUG, SZEROKOSC_POZIOMU, ramka, wnetrze);

	DrawSurface(screen, drabina->drabina, MAPA_DWA_DRABINA_CZTERY_X, POZIOM_TRZY + POLOWA_DRABINY_Y);//drabina
	drabina->x[3] = MAPA_DWA_DRABINA_CZTERY_X;
	drabina->y[3] = POZIOM_TRZY + POLOWA_DRABINY_Y;
	DrawRectangle(screen, MAPA_DWA_PLATF_OSIEM_POCZ, POZIOM_TRZY, MAPA_DWA_PLATF_OSIEM_DLUG, SZEROKOSC_POZIOMU, ramka, wnetrze);
	spadekTrzyMapaDwa(&osoba);
	DrawRectangle(screen, MAPA_DWA_PLATF_DZIEWIEC_POCZ, POZIOM_TRZY, MAPA_DWA_PLATF_DZIEWIEC_DLUG, SZEROKOSC_POZIOMU, ramka, wnetrze);
	if (trofeum->zebrane[1][1] == false) {
		DrawSurface(screen, trofeum->trofeum, MAPA_DWA_TROFEUM_DWA_X, POZIOM_TRZY - POLOWA_TROFEUM);//trofeum
		trofeum->x[1][1] = MAPA_DWA_TROFEUM_DWA_X;
		trofeum->y[1][1] = POZIOM_TRZY - POLOWA_TROFEUM;
	}
	DrawSurface(screen, drabina->drabina, MAPA_DWA_DRABINA_PIEC_X, POZIOM_TRZY + POLOWA_DRABINY_Y);//drabina
	drabina->x[4] = MAPA_DWA_DRABINA_PIEC_X;
	drabina->y[4] = POZIOM_TRZY + POLOWA_DRABINY_Y;
	DrawRectangle(screen, MAPA_DWA_PLATF_DZIESIEC_POCZ, POZIOM_TRZY, MAPA_DWA_PLATF_DZIESIEC_DLUG, SZEROKOSC_POZIOMU, ramka, wnetrze);
	DrawRectangle(screen, MAPA_DWA_PLATF_JEDENASCIE_POCZ, POZIOM_TRZY, MAPA_DWA_PLATF_JEDENASCIE_DLUG, SZEROKOSC_POZIOMU, ramka, wnetrze);
	spadekTrzyMapaDwa(&osoba);
}

void poziomCzteryIPiecMapaDwa(SDL_Surface* screen, struct drabina_tab* drabina, struct trofeum_tab* trofeum, 
	SDL_Surface* flaga_dwa, SDL_Surface* ludzik, struct Postac* ktos, int ramka, int wnetrze, int tlo) {

	DrawRectangle(screen, MAPA_DWA_PLATF_DWANASCIE_POCZ, POZIOM_CZTERY, MAPA_DWA_PLATF_DWANASCIE_DLUG, SZEROKOSC_POZIOMU, ramka, wnetrze);
	DrawRectangle(screen, MAPA_DWA_PLATF_TRZYNASCIE_POCZ, POZIOM_CZTERY, MAPA_DWA_PLATF_TRZYNASCIE_DLUG, SZEROKOSC_POZIOMU, ramka, wnetrze);
	DrawSurface(screen, drabina->drabina, MAPA_DWA_DRABINA_SZESC_X, POZIOM_CZTERY + POLOWA_DRABINY_Y);//drabina
	drabina->x[5] = MAPA_DWA_DRABINA_SZESC_X;
	drabina->y[5] = POZIOM_CZTERY + POLOWA_DRABINY_Y;
	DrawRectangle(screen, MAPA_DWA_PLATF_CZTERNASCIE_POCZ, POZIOM_CZTERY, MAPA_DWA_PLATF_CZTERNASCIE_DLUG, SZEROKOSC_POZIOMU, ramka, wnetrze);

	DrawRectangle(screen, MAPA_DWA_PLATF_PIETNASCIE_POCZ, POZIOM_PIEC, MAPA_DWA_PLATF_PIETNASCIE_DLUG, SZEROKOSC_POZIOMU, ramka, wnetrze);
	DrawSurface(screen, drabina->drabina, MAPA_DWA_DRABINA_SIEDEM_X, POZIOM_PIEC + POLOWA_DRABINY_Y);//drabina
	drabina->x[6] = MAPA_DWA_DRABINA_SIEDEM_X;
	drabina->y[6] = POZIOM_PIEC + POLOWA_DRABINY_Y;
	DrawRectangle(screen, MAPA_DWA_PLATF_SZESNASCIE_POCZ, POZIOM_PIEC, MAPA_DWA_PLATF_SZESNASCIE_DLUG, SZEROKOSC_POZIOMU, ramka, wnetrze);
	DrawRectangle(screen, MAPA_DWA_PLATF_SIEDEMNASCIE_POCZ, POZIOM_PIEC, MAPA_DWA_PLATF_SIEDEMNASCIE_DLUG, SZEROKOSC_POZIOMU, ramka, wnetrze);
	DrawSurface(screen, flaga_dwa, MAPA_DWA_FLAGA_X, POZIOM_PIEC - POLOWA_FLAGI_Y);//flaga
	spadekCzteryMapaDwa(&osoba);
	spadekPiecMapaDwa(&osoba);
}

void rysujMapeDruga(SDL_Surface* screen, struct drabina_tab* drabina, struct trofeum_tab* trofeum, SDL_Surface* flaga_dwa, SDL_Surface* ludzik, 
	struct Postac* ktos, int ramka, int wnetrze, int tlo) {

	poziomZeroIJedenMapaDwa(screen, drabina, trofeum, flaga_dwa, ludzik, &osoba, ramka, wnetrze, tlo);
	poziomDwaITrzyMapaDwa(screen, drabina, trofeum, flaga_dwa, ludzik, &osoba, ramka, wnetrze, tlo);
	poziomCzteryIPiecMapaDwa(screen, drabina, trofeum, flaga_dwa, ludzik, &osoba, ramka, wnetrze, tlo);
	DrawSurface(screen, ludzik, ktos->polo_x, ktos->polo_y);
	dodajTrofeum(&zmienne, &osoba);
}

//MAPA 3:
void spadekDwaMapaTrzy(struct Postac* ktos) {
	if (ktos->polo_x >= MAPA_TRZY_PLATF_PIEC_POCZ+ MAPA_TRZY_PLATF_PIEC_DLUG + POLOWA_POSTACI 
		&& ktos->polo_x <= MAPA_TRZY_PLATF_SZESC_POCZ - POLOWA_POSTACI 
		&& ktos->polo_y == POZIOM_DWA - POLOWA_POSTACI) {
		ktos->polo_y += POZIOM_I_NAD;
	}
}
void spadekTrzyMapaTrzy(struct Postac* ktos) {
	if (ktos->polo_x >= 0 + POLOWA_POSTACI 
		&& ktos->polo_x <= MAPA_TRZY_PLATF_OSIEM_POCZ - POLOWA_POSTACI
		&& ktos->polo_y == POZIOM_TRZY - POLOWA_POSTACI) {
		ktos->polo_y += POZIOM_I_NAD;
	}
	else if (ktos->polo_x >= MAPA_TRZY_PLATF_OSIEM_POCZ + MAPA_TRZY_PLATF_OSIEM_DLUG + POLOWA_POSTACI
		&& ktos->polo_x <= MAPA_TRZY_DRABINA_PIEC_X - POLOWA_DRABINY_X - POLOWA_POSTACI 
		&& ktos->polo_y == POZIOM_TRZY - POLOWA_POSTACI) {
		ktos->polo_y += POZIOM_I_NAD;
	}
	else if (ktos->polo_x >= MAPA_TRZY_PLATF_DZIEWIEC_POCZ + MAPA_TRZY_PLATF_DZIEWIEC_DLUG + POLOWA_POSTACI
		&& ktos->polo_x <= SCREEN_WIDTH - POLOWA_POSTACI 
		&& ktos->polo_y == POZIOM_TRZY - POLOWA_POSTACI) {
		ktos->polo_y += POZIOM_I_NAD;
	}
}
void spadekCzteryMapaTrzy(struct Postac* ktos) {
	if (ktos->polo_x >= MAPA_TRZY_PLATF_DZIESIEC_DLUG + POLOWA_POSTACI 
		&& ktos->polo_x <= MAPA_TRZY_PLATF_JEDENASCIE_POCZ - POLOWA_POSTACI
		&& ktos->polo_y == POZIOM_CZTERY - POLOWA_POSTACI) {
		ktos->polo_y += POZIOM_I_NAD;
	}
}
void spadekPiecMapaTrzy(struct Postac* ktos) {
	if (ktos->polo_x >= 0 + POLOWA_POSTACI 
		&& ktos->polo_x <= MAPA_TRZY_DRABINA_SZESC_X-POLOWA_DRABINY_X - POLOWA_POSTACI
		&& ktos->polo_y == POZIOM_PIEC - POLOWA_POSTACI) {
		ktos->polo_y += POZIOM_I_NAD;
	}
}

void poziomZeroIJedenMapaTrzy(SDL_Surface* screen, struct drabina_tab* drabina, struct trofeum_tab* trofeum, 
	SDL_Surface* flaga_trzy, SDL_Surface* ludzik, struct Postac* ktos, int ramka, int wnetrze, int tlo) {
	SDL_FillRect(screen, NULL, tlo);
	DrawRectangle(screen, PODSTAWA, POZIOM_ZERO, SCREEN_WIDTH, SZEROKOSC_PODSTAWY, ramka, wnetrze);

	DrawRectangle(screen, MAPA_TRZY_PLATF_JEDEN_POCZ, POZIOM_JEDEN, MAPA_TRZY_PLATF_JEDEN_DLUG, SZEROKOSC_POZIOMU, ramka, wnetrze);
	DrawSurface(screen, drabina->drabina, MAPA_TRZY_DRABINA_JEDEN_X, POZIOM_JEDEN + POLOWA_DRABINY_Y);//drabina
	drabina->x[0] = MAPA_TRZY_DRABINA_JEDEN_X;
	drabina->y[0] = POZIOM_JEDEN + POLOWA_DRABINY_Y;
	if (trofeum->zebrane[2][0] == false) {
		DrawSurface(screen, trofeum->trofeum, MAPA_TRZY_TROFEUM_JEDEN_X, POZIOM_JEDEN - POLOWA_TROFEUM);//trofeum
		trofeum->x[2][0] = MAPA_TRZY_TROFEUM_JEDEN_X;
		trofeum->y[2][0] = POZIOM_JEDEN - POLOWA_TROFEUM;
	}
	DrawRectangle(screen, MAPA_TRZY_PLATF_DWA_POCZ, POZIOM_JEDEN, MAPA_TRZY_PLATF_DWA_DLUG, SZEROKOSC_POZIOMU, ramka, wnetrze);
	DrawSurface(screen, drabina->drabina, MAPA_TRZY_DRABINA_DWA_X, POZIOM_JEDEN + POLOWA_DRABINY_Y);//drabina
	drabina->x[1] = MAPA_TRZY_DRABINA_DWA_X;
	drabina->y[1] = POZIOM_JEDEN + POLOWA_DRABINY_Y;
	DrawRectangle(screen, MAPA_TRZY_PLATF_TRZY_POCZ, POZIOM_JEDEN, MAPA_TRZY_PLATF_TRZY_DLUG, SZEROKOSC_POZIOMU, ramka, wnetrze);
}

void poziomDwaITrzyMapaTrzy(SDL_Surface* screen, struct drabina_tab* drabina, struct trofeum_tab* trofeum, 
	SDL_Surface* flaga_trzy, SDL_Surface* ludzik, struct Postac* ktos, int ramka, int wnetrze, int tlo) {

	DrawRectangle(screen, MAPA_TRZY_PLATF_CZTERY_POCZ, POZIOM_DWA, MAPA_TRZY_PLATF_CZTERY_DLUG, SZEROKOSC_POZIOMU, ramka, wnetrze);
	DrawSurface(screen, drabina->drabina, MAPA_TRZY_DRABINA_TRZY_X, POZIOM_DWA + POLOWA_DRABINY_Y);//drabina
	drabina->x[2] = MAPA_TRZY_DRABINA_TRZY_X;
	drabina->y[2] = POZIOM_DWA + POLOWA_DRABINY_Y;
	DrawRectangle(screen, MAPA_TRZY_PLATF_PIEC_POCZ, POZIOM_DWA, MAPA_TRZY_PLATF_PIEC_DLUG, SZEROKOSC_POZIOMU, ramka, wnetrze);
	DrawRectangle(screen, MAPA_TRZY_PLATF_SZESC_POCZ, POZIOM_DWA, MAPA_TRZY_PLATF_SZESC_DLUG, SZEROKOSC_POZIOMU, ramka, wnetrze);
	DrawSurface(screen, drabina->drabina, MAPA_TRZY_DRABINA_CZTERY_X, POZIOM_DWA + POLOWA_DRABINY_Y);//drabina
	drabina->x[3] = MAPA_TRZY_DRABINA_CZTERY_X;
	drabina->y[3] = POZIOM_DWA + POLOWA_DRABINY_Y;
	DrawRectangle(screen, MAPA_TRZY_PLATF_SIEDEM_POCZ, POZIOM_DWA, MAPA_TRZY_PLATF_SIEDEM_DLUG, SZEROKOSC_POZIOMU, ramka, wnetrze);

	DrawRectangle(screen, MAPA_TRZY_PLATF_OSIEM_POCZ, POZIOM_TRZY, MAPA_TRZY_PLATF_OSIEM_DLUG, SZEROKOSC_POZIOMU, ramka, wnetrze);
	DrawSurface(screen, drabina->drabina, MAPA_TRZY_DRABINA_PIEC_X, POZIOM_TRZY + POLOWA_DRABINY_Y);//drabina
	drabina->x[4] = MAPA_TRZY_DRABINA_PIEC_X;
	drabina->y[4] = POZIOM_TRZY + POLOWA_DRABINY_Y;
	DrawRectangle(screen, MAPA_TRZY_PLATF_DZIEWIEC_POCZ, POZIOM_TRZY, MAPA_TRZY_PLATF_DZIEWIEC_DLUG, SZEROKOSC_POZIOMU, ramka, wnetrze);
	spadekDwaMapaTrzy(&osoba);
	spadekTrzyMapaTrzy(&osoba);

}

void poziomCzteryIPiecMapaTrzy(SDL_Surface* screen, struct drabina_tab* drabina, struct trofeum_tab* trofeum, 
	SDL_Surface* flaga_trzy, SDL_Surface* ludzik, struct Postac* ktos, int ramka, int wnetrze, int tlo) {

	DrawRectangle(screen, MAPA_TRZY_PLATF_DZIESIEC_POCZ, POZIOM_CZTERY, MAPA_TRZY_PLATF_DZIESIEC_DLUG, SZEROKOSC_POZIOMU, ramka, wnetrze);
	if (trofeum->zebrane[2][1] == false) {
		DrawSurface(screen, trofeum->trofeum, MAPA_TRZY_TROFEUM_DWA_X, POZIOM_CZTERY - POLOWA_TROFEUM);//trofeum
		trofeum->x[2][1] = MAPA_TRZY_TROFEUM_DWA_X;
		trofeum->y[2][1] = POZIOM_CZTERY - POLOWA_TROFEUM;
	}
	DrawRectangle(screen, MAPA_TRZY_PLATF_JEDENASCIE_POCZ, POZIOM_CZTERY, MAPA_TRZY_PLATF_JEDENASCIE_DLUG, SZEROKOSC_POZIOMU, ramka, wnetrze);
	DrawSurface(screen, drabina->drabina, MAPA_TRZY_TROFEUM_TRZY_X, POZIOM_CZTERY + POLOWA_DRABINY_Y);//drabina
	drabina->x[5] = MAPA_TRZY_TROFEUM_TRZY_X;
	drabina->y[5] = POZIOM_CZTERY + POLOWA_DRABINY_Y;
	DrawRectangle(screen, MAPA_TRZY_PLATF_DWANASCIE_POCZ, POZIOM_CZTERY, MAPA_TRZY_PLATF_DWANASCIE_DLUG, SZEROKOSC_POZIOMU, ramka, wnetrze);
	DrawRectangle(screen, MAPA_TRZY_PLATF_TRZYNASCIE_POCZ, POZIOM_CZTERY, MAPA_TRZY_PLATF_TRZYNASCIE_DLUG, SZEROKOSC_POZIOMU, ramka, wnetrze);

	DrawSurface(screen, drabina->drabina, MAPA_TRZY_DRABINA_SZESC_X, POZIOM_PIEC + POLOWA_DRABINY_Y);//drabina
	drabina->x[6] = MAPA_TRZY_DRABINA_SZESC_X;
	drabina->y[6] = POZIOM_PIEC + POLOWA_DRABINY_Y;
	DrawRectangle(screen, MAPA_TRZY_PLATF_CZTERNASCIE_POCZ, POZIOM_PIEC, MAPA_TRZY_PLATF_CZTERNASCIE_DLUG, SZEROKOSC_POZIOMU, ramka, wnetrze);
	DrawSurface(screen, flaga_trzy, MAPA_TRZY_FLAGA_X, POZIOM_PIEC - POLOWA_FLAGI_Y);//flaga
	spadekCzteryMapaTrzy(&osoba);
	spadekPiecMapaTrzy(&osoba);
}

void rysujMapeTrzecia(SDL_Surface* screen, struct drabina_tab* drabina, struct trofeum_tab* trofeum, 
	SDL_Surface* flaga_trzy, SDL_Surface* ludzik, struct Postac* ktos, int ramka, int wnetrze, int tlo) {

	poziomZeroIJedenMapaTrzy(screen, drabina, trofeum, flaga_trzy, ludzik, &osoba, ramka, wnetrze, tlo);
	poziomDwaITrzyMapaTrzy(screen, drabina, trofeum, flaga_trzy, ludzik, &osoba, ramka, wnetrze, tlo);
	poziomCzteryIPiecMapaTrzy(screen, drabina, trofeum, flaga_trzy, ludzik, &osoba, ramka, wnetrze, tlo);
	DrawSurface(screen, ludzik, ktos->polo_x, ktos->polo_y);
	dodajTrofeum(&zmienne, &osoba);
	koniec(&osoba, &zmienne);
}

void zerujTrofea(struct trofeum_tab* trofeum, struct zmienne* zmienne) {
	int j = zmienne->mapa - 1;
	for (int i = 0; i < TROFEA_NA_MAPE; i++) {
		trofeum->zebrane[j][i] = false;
	}
}
//STEROWANIE
void keyDown() {
	if (SDL.event.key.keysym.sym == SDLK_RIGHT) klawisze.prawo=true;
	else if (SDL.event.key.keysym.sym == SDLK_LEFT) klawisze.lewo = true;
	else if (SDL.event.key.keysym.sym == SDLK_UP) klawisze.gora = true;
	else if (SDL.event.key.keysym.sym == SDLK_DOWN) klawisze.dol = true;
	else if (SDL.event.key.keysym.sym == SDLK_1) {
		zmienne.worldTime = 0;
		zmienne.mapa = 1;
		zmienne.punkty = 0;
		zerujTrofea(&trofeum,&zmienne);
		polozenieStartowe(&osoba);
	}
	else if (SDL.event.key.keysym.sym == SDLK_2) {
		zmienne.worldTime = 0;
		zmienne.mapa = 2;
		zmienne.punkty = 0;
		zerujTrofea(&trofeum, &zmienne);
		polozenieStartowe(&osoba);
	}
	else if (SDL.event.key.keysym.sym == SDLK_3) {
		zmienne.mapa = 3;
		zmienne.punkty = 0;
		zerujTrofea(&trofeum, &zmienne);
		zmienne.worldTime = 0;
		polozenieStartowe(&osoba);
	}
	else if (SDL.event.key.keysym.sym == SDLK_m) {
		zmienne.worldTime = 0;
		zmienne.mapa = 0;
	}
	else if (SDL.event.key.keysym.sym == SDLK_SPACE) skok(&osoba, drabina);
}

void sterowanie(struct zmienne* zmienne) {

	switch (SDL.event.type) {
	case SDL_KEYDOWN:
		if (SDL.event.key.keysym.sym == SDLK_ESCAPE) zmienne->quit = 1;
		else if (SDL.event.key.keysym.sym == SDLK_n) {
			polozenieStartowe(&osoba);
			nowaGra(zmienne, &trofeum);
		}
		else if (zmienne->koniec == false) {
			keyDown();
		}
		break;

	case SDL_KEYUP:
		if (SDL.event.key.keysym.sym == SDLK_RIGHT) klawisze.prawo = false;
		else if (SDL.event.key.keysym.sym == SDLK_LEFT) klawisze.lewo = false;
		else if (SDL.event.key.keysym.sym == SDLK_UP) klawisze.gora = false;
		else if (SDL.event.key.keysym.sym == SDLK_DOWN) klawisze.dol = false;
		break;

	case SDL_QUIT:
		zmienne->quit = 1;
		break;
	};
};

// main
#ifdef __cplusplus
extern "C"
#endif
int main(int argc, char** argv) {

	start();
	while (!zmienne.quit) {

		if (klawisze.gora == true) ruchGora(&osoba, drabina);
		else if (klawisze.dol == true) ruchDol(&osoba, drabina);
		else if (klawisze.lewo == true) ruchLewo(&osoba);
		else if (klawisze.prawo == true) ruchPrawo(&osoba);

		timer(&zmienne);
		if (zmienne.mapa == 0) {
			menu();
		}

		if (zmienne.mapa == 1) {
			rysujMapePierwsza(SDL.screen, &drabina, &trofeum, SDL.flaga_jeden, SDL.ludzik, &osoba, BIALY, BORDOWY, CZARNY);
			if (osoba.polo_x <= MAPA_JEDEN_FLAGA_X && osoba.polo_x>= MAPA_JEDEN_FLAGA_X - BLAD_FLAGI && osoba.polo_y == POZIOM_PIEC - POLOWA_POSTACI) {
				nastepnaMapa(&zmienne, &osoba, &trofeum);
			}
		}
		else if (zmienne.mapa == 2) {
			rysujMapeDruga(SDL.screen, &drabina, &trofeum, SDL.flaga_dwa, SDL.ludzik, &osoba, CZARNY, ZOLTY, ZIELONY);
			if (osoba.polo_x <= MAPA_DWA_FLAGA_X && osoba.polo_x >= MAPA_DWA_FLAGA_X - BLAD_FLAGI && osoba.polo_y == POZIOM_PIEC - POLOWA_POSTACI) {
				nastepnaMapa(&zmienne, &osoba, &trofeum);
			}
		}
		else if (zmienne.mapa == 3) {
			rysujMapeTrzecia(SDL.screen, &drabina, &trofeum, SDL.flaga_trzy, SDL.ludzik, &osoba, CZARNY, CZERWONY, NIEBIESKI);
			if (osoba.polo_x <= MAPA_TRZY_FLAGA_X && osoba.polo_x >= MAPA_TRZY_FLAGA_X - BLAD_FLAGI && osoba.polo_y == POZIOM_PIEC - POLOWA_POSTACI) {
				if (zmienne.stop == false) {//stopujemy naliczanie punktow na mecie
					zmienne.punkty += PUNKTY_MAPA;
					zmienne.stop = true;
				}
			}
		}

		if (zmienne.mapa != 0) {
			info();
		}
		while (SDL_PollEvent(&SDL.event)) {
			sterowanie(&zmienne);
			zmienne.frames++;
		}
	};

	zwolnieniePowierzchniIWyjscie(&SDL);// zwolnienie powierzchni 
	return 0;
};
