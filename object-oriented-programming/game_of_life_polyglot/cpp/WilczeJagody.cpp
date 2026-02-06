#include "WilczeJagody.h"
#include "Swiat.h"

WilczeJagody::WilczeJagody(int x, int y):Roslina(USE_EMOJI?u8"🍇":"WJ",99,x,y){}

void WilczeJagody::kolizja(Organizm* inny) {
	string nazwa = getInnyOrganizm(inny);
	swiat->dodajInfo(this, u8" Zatruły " + nazwa + ".");
	inny->zabij();
	zabij();
}

Organizm* WilczeJagody::dziecko() {
	return new WilczeJagody(*this);
}
