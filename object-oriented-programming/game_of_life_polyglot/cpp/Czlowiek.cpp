#include "Czlowiek.h"
#include "Swiat.h"

Czlowiek::Czlowiek(int x, int y) :Zwierze(USE_EMOJI? u8"😎" : "Cz", 5,4,x,y) {
	umiejetnosc = -5;
	kierunek = { 0,0 };
}

void Czlowiek::akcja() {	
	postarz();
	int predkosc = 1;
	if (umiejetnosc > 2)		//aktywowana PRĘDKOŚĆ ANTYLOPY
		predkosc = 2;
	else if (umiejetnosc > 0)	//aktywowana PRĘDKOŚĆ ANTYLOPY po 3 turze
		predkosc = rand() % 2 + 1;		//prawdopodobieństwo 50%
	
	if (umiejetnosc > -5) {		//zmniejszanie umiejętności po każdej turze
		umiejetnosc--;
	}

	ustawPolozenie({ getPolozenieX() + kierunek.first * predkosc,
		getPolozenieY() + kierunek.second * predkosc }, false);
	kierunek = { 0,0 };
}

bool Czlowiek::ustawKierunek(pair<int, int>kierunek) {

	//sprawdzanie przekroczenia planszy
	if ((getPolozenieX() + kierunek.first) < 0 || (getPolozenieX() + kierunek.first) >= swiat->getPlanszaX() ||
		(getPolozenieY() + kierunek.second) < 0 || (getPolozenieY() + kierunek.second) >= swiat->getPlanszaY()) {
		return false;
	}
	this->kierunek = kierunek;
	return true;
}

void Czlowiek::aktywujUmiejetnosc() {

	if (umiejetnosc == -5) {
		swiat->dodajInfo(this, u8" 🔥 Aktywowano PRĘDKOŚĆ ANTYLOPY 🔥");
		umiejetnosc = 5;
	}
}

void Czlowiek::ustawUmiejetnosc(int umiejetnosc) {
	this->umiejetnosc = umiejetnosc;
}

string Czlowiek::toString() {
	string info = Zwierze::toString();
	info += to_string(umiejetnosc) + ";";
	return info;
}

Czlowiek* Czlowiek::dziecko() {
	return nullptr;
}
