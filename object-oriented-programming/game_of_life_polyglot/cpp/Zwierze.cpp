#include "Zwierze.h"
#include "Swiat.h"
#include <iostream>
#include <conio.h>
#include <stdlib.h>
#include <string>
using namespace std;

Zwierze::Zwierze(string obrazek, int sila, int inicjatywa, int x, int y) : 
	Organizm(obrazek,sila, inicjatywa, x, y) {}

void Zwierze::akcja() {
	postarz();
	int ruch = rand() % 4;
	while (!ustawPolozenie({ getPolozenieX() + ruchy[ruch][0],getPolozenieY() + ruchy[ruch][1] }, false)) {
		ruch++;
		ruch %= 4;
	}
}

void Zwierze::kolizja(Organizm* inny) {
		string drugi = getInnyOrganizm(inny);	
	if (this == inny) {
		return;
	}
	if (typeid(*this) == typeid(*inny)) {
		if (getWiek() < 2 || inny->getWiek() < 2) {
			return;
		}
		swiat->dodajInfo(this, u8" Rozmna¿anie");
		auto dziecko = dynamic_cast<Zwierze*>(this->dziecko());
		int ruch = rand() % 4;

		//sprawdzanie pól dooko³a
		while (!dziecko->ustawPolozenie({ getPolozenieX() + ruchy[ruch % 4][0], 
			getPolozenieY() + ruchy[ruch%4][1] }, true)) {
			ruch++;
			if (ruch > 8) {	
				swiat->dodajInfo(this, u8" Brak miejsca do rozmna¿ania.");
				dziecko->zabij();
				return;
			}
		}
	}
	else if (czyUcieka() || inny->czyUcieka()) {
		return;
	}
	else if (getSila() > inny->getSila()) {
		swiat->dodajInfo(this, u8" Wygra³/a pojedynek z " + drugi + ".");
		inny->zabij();
	}
	else if (getSila() < inny->getSila()) {
		swiat->dodajInfo(this, u8" Przegra³/a pojedynek z " + drugi + ".");
		zabij();
	}
	else {
		string pierwszy = getInnyOrganizm(this);
		swiat->dodajInfo(this, u8" Równowaga si³ - umiera " + pierwszy + " oraz " + drugi + ".");
		zabij();
		inny->zabij();
	}
}
