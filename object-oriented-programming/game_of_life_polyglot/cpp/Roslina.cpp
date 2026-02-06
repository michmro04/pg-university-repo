#include "Roslina.h"
#include "Swiat.h"

Roslina::Roslina(string obrazek, int sila, int x, int y) : Organizm (obrazek, sila, 0, x, y){}

void Roslina::akcja() {
	bool zasieje = rand() % 100 == 0;	//prawdopodobieństwo na zasiew 1%
	if (zasieje) {
		auto dziecko = dynamic_cast<Roslina*>(this->dziecko());
		int ruch = rand() % 4;

		//sprawdzanie pól dookoła
		while (!dziecko->ustawPolozenie({ getPolozenieX() + ruchy[ruch % 4][0], getPolozenieY() + ruchy[ruch % 4][1] }, true)) {
			ruch++;
			if (ruch > 8) {
				swiat->dodajInfo(this, " Nie ma miejsca na rozsianie.");
				dziecko->zabij();
				return;
			}
		}
		swiat->dodajInfo(this, u8" Rozsiała się.");
	}
}

void Roslina::kolizja(Organizm* inny) {
	string drugi = getInnyOrganizm(inny);

	if (this == inny) {
		return;
	}
	if (getSila() > inny->getSila()) {
		swiat->dodajInfo(this, u8" Zatruł/a napastnika - " + drugi + '.');
		inny->zabij();
	}
	else if (getSila() < inny->getSila()) {
		swiat->dodajInfo(this, u8" Został/a zdeptane przez " + drugi + '.');
		zabij();
	}
	else {
		string pierwszy = getInnyOrganizm(this);
		swiat->dodajInfo(this, u8" Równowaga sił - umiera " + pierwszy + " oraz " + drugi + ".");
		zabij();
		inny->zabij();
	}
}
