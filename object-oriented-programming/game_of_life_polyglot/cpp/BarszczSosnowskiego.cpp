#include "BarszczSosnowskiego.h"
#include "Swiat.h"
#include "Zwierze.h"

BarszczSosnowskiego::BarszczSosnowskiego(int x, int y):Roslina(USE_EMOJI?u8"🌵":"BS",10,x,y){}

void BarszczSosnowskiego::akcja() {

	for (int i = 0; i < 4; i++) {
		auto sasiad = swiat->getOrganizm({ getPolozenieX() + ruchy[i][0], getPolozenieY() + ruchy[i][1] });
		if (sasiad != nullptr) {
			string nazwa = getInnyOrganizm(sasiad);
			bool isZwierze = dynamic_cast<Zwierze*>(sasiad);
			if (isZwierze) {
				swiat->dodajInfo(this, u8" Zatruł " + nazwa + '.');
				sasiad->zabij();
			}
		}
	}
}

void BarszczSosnowskiego::kolizja(Organizm* inny) {

	string nazwa = getInnyOrganizm(inny);
	swiat->dodajInfo(this, u8" Zatruł " + nazwa);
	inny->zabij();
	zabij();
}

Organizm* BarszczSosnowskiego::dziecko(){
	return new BarszczSosnowskiego(*this);
}
