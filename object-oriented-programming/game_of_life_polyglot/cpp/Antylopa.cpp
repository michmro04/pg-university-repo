#include "Antylopa.h"
#include "Swiat.h"

Antylopa::Antylopa(int x, int y): Zwierze(USE_EMOJI?u8"🦌":"An", 4,4,x,y){}

void Antylopa::akcja() {
	postarz(1);

	int ruch = rand() % 8;
	while (!ustawPolozenie({ getPolozenieX() + ruchy[ruch][0],getPolozenieY() + ruchy[ruch][1] }, false)) {
		ruch++;
		ruch %= 8;
	}
}

bool Antylopa::czyUcieka() {
	bool ucieka = rand() % 2;
	if (ucieka) {
		int ruch = 0;
		while (!ustawPolozenie({ getPolozenieX() + ruchy[ruch][0],getPolozenieY() + ruchy[ruch][1] }, true)) {
			ruch++;
			if (ruch == 8) {
				swiat->dodajInfo(this, "Nie udało się uciec");
				return false;
			}
		}
		swiat->dodajInfo(this, " Udalo sie uciec.");
		return true;
	}
	return false;
}

Antylopa* Antylopa::dziecko() {
	return new Antylopa(*this);
}
