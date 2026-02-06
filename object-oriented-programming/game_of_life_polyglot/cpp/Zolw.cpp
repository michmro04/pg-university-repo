#include "Zolw.h"
#include "Swiat.h"

Zolw::Zolw(int x,int y) : Zwierze(USE_EMOJI?u8"🐢":"Zo", 2,1,x,y){}

void Zolw::akcja() {
	bool czyRobiRuch = (rand() & 100) >= 75;
	if (czyRobiRuch)
		Zwierze::akcja();
	else
		postarz(1);
}

void Zolw::kolizja(Organizm* inny) {

	string nazwa = typeid(*inny).name();
	nazwa = inny->getObrazek() + " (" + nazwa.substr(6, nazwa.length()) + ")";

	if (inny->getSila() < 5 && typeid(*this) != typeid(*inny)) {
		swiat->dodajInfo(this, u8"Odparł atak " + nazwa + '.');
		inny->cofnijRuch();
	}
	else
		Zwierze::kolizja(inny);
}

Zolw* Zolw::dziecko() {
	return new Zolw(*this);
}
