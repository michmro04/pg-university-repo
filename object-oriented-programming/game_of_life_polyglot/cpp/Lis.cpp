#include "Lis.h"
#include "Zwierze.h"
#include "Swiat.h"

Lis::Lis(int x, int y) : Zwierze(USE_EMOJI? u8"🦊" : "Li", 3, 7, x, y) {}

void Lis::akcja() {
	postarz(1);
	int ruch = rand() % 4;
	pair<int, int>nowePolozenie;

	while (ruch <= 8) {
		nowePolozenie = { getPolozenieX() + ruchy[ruch % 4][0],getPolozenieY() + ruchy[ruch % 4][1] };
		if (swiat->getOrganizm(nowePolozenie) == nullptr) {
			if (ustawPolozenie(nowePolozenie, false))
				break;
		}
		else if (swiat->getOrganizm(nowePolozenie)->getSila() <= getSila())
			if (ustawPolozenie(nowePolozenie, false))
				break;
		ruch++;
	}
}

Lis* Lis::dziecko() {
	return new Lis(*this);
}
