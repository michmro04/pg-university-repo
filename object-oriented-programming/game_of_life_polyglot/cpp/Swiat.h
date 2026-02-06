#pragma once
#include <list>
#include <algorithm>
#include "Organizm.h"
using namespace std;

class Swiat
{
private:
	list<Organizm*> organizmy;		
	int planszaX;
	int planszaY;
	int iloscInfo;
	int tura;

	bool narysowany;

	static Swiat* instance;
	void wyczyscInfo();
	Swiat(int planszaX, int planszaY);
	Organizm* czlowiek;

public:
	static Swiat* getInstance();
	static Swiat* getInstance(int planszaX, int planszaY);
	static Swiat* getInstance(ifstream& plik);	//do wczytywania

	int getPlanszaX();
	int getPlanszaY();
	
	void wykonajTure();
	
	//do rysowania planszy
	void krawedzGoraLubDol();
	void krawedzieBoczne();
	void rysujSwiat();

	void dodajOrganizm(Organizm* dany);
	void populacjaNaStart();

	void dodajInfo(Organizm* dany, string info);
	void usunInfo();

	void zapisz();
	void wczytaj(Swiat* swiat);

	Organizm* getOrganizm(pair<int, int> polozenie);
	Organizm* getCzlowiek();
};
