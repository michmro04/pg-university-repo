#include "Guarana.h"
#include "Swiat.h"

Guarana::Guarana(int x, int y): Roslina(USE_EMOJI?u8"🥭":"Gu",0,x,y){}

void Guarana::kolizja(Organizm* inny) {

	string wzmocniony = getInnyOrganizm(inny);
	swiat->dodajInfo(this, u8" Wzmocniła " + wzmocniony + '.');
	inny->wzmocnij(3);
	zabij();
}

Organizm* Guarana::dziecko() {
	return new Guarana(*this);
}