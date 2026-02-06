#include "Zwierze.h"
#pragma once

class Czlowiek:
	public Zwierze
{
private:
	pair<int, int> kierunek;
	int umiejetnosc;

public:
	Czlowiek(int x, int y);
	void akcja();
	bool ustawKierunek(pair<int, int> kierunek);
	void aktywujUmiejetnosc();
	void ustawUmiejetnosc(int umiejetnosc);
	string toString();		//do zapisu do pliku
	Czlowiek* dziecko();
};
