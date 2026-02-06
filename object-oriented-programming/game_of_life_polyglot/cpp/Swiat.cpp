#include "Swiat.h"
#include "Organizm.h"
#include "Czlowiek.h"

#include "Wilk.h"
#include "Owca.h"
#include "Lis.h"
#include "Zolw.h"
#include "Antylopa.h"

#include "Trawa.h"
#include "Mlecz.h"
#include "Guarana.h"
#include "WilczeJagody.h"
#include "BarszczSosnowskiego.h"

#include <fstream>
#include <chrono>
#include <time.h>
#include <iomanip>

#define ODSTEP 10
#define CYFRY 10
#define DODANIE_DLA_ODDZIELENIA 70

Organizm* Swiat::getOrganizm(pair<int, int> polozenie) {
	//sprawdzanie przekroczenia planszy
	if (polozenie.first < 0 || polozenie.first >= planszaX || polozenie.second < 0 || polozenie.second >= planszaY)
		return nullptr;
	for (Organizm* o : organizmy) {
		if (o->getPolozenieX() == polozenie.first && o->getPolozenieY() == polozenie.second) {
			return o;
		}
	}
	return nullptr;
}

void Swiat::dodajInfo(Organizm* zrodlo, string tekst) {	//wyswietlanie wszystkich akcji w turze
	string nazwa = typeid(*zrodlo).name();
	nazwa = zrodlo->getObrazek() + " (" + nazwa.substr(6, nazwa.length()) + ")";
	iloscInfo++;
	//cout << "\033[3;" << planszaX * 2 + 10 << "H";
	//cout << "AKCJE:" << endl;
	cout << "\033[" << iloscInfo + 3 << ";" << planszaX * 2 + 10 << "H";
	cout << nazwa << tekst;
}

void Swiat::usunInfo() {
	cout << "\x1B[2J";	//czyszczenie ekranu
	iloscInfo = 0;
}

Organizm* Swiat::getCzlowiek() {
	return czlowiek;
}

void Swiat::zapisz() {
	ofstream plik;
	string nazwa = "save" + to_string(rand()) + ".csv";	//nazwa z losow¹ liczb¹
	
	plik.open(nazwa);
	plik << tura << ";" << planszaX << ";" << planszaY <<";" << endl;
	for (Organizm* o : organizmy) {
		if (o->getSila() > -1) {
			plik << o->toString() << endl;
		}
	}
	plik.close();

	time_t czas = time(NULL);
	tm czasLokalny;
	localtime_s(&czasLokalny, &czas);

	string czasTekst = to_string(czasLokalny.tm_year + 1900) + "-" + to_string(czasLokalny.tm_mon) + "-" + to_string(czasLokalny.tm_mday) + " " + to_string(czasLokalny.tm_hour) + ":" + to_string(czasLokalny.tm_min) + ":" + to_string(czasLokalny.tm_sec) + ".";

	ofstream lista_plikow;
	lista_plikow.open("saves.csv", ios::app);
	lista_plikow << czasTekst << ";" << nazwa << endl;
	lista_plikow.close();
	dodajInfo(czlowiek, " Zapisano stan gry");
}

void Swiat::wczytaj(Swiat* swiat) {
	ifstream plik;
	ifstream lista_plikow;
	string linia;
	cout << "\x1B[2J\033[0;0H";		//czyszczenie ekranu i ustawienie kursora na pocz¹tek
	lista_plikow.open("saves.csv");
	while (getline(lista_plikow, linia, ';')) {
		cout << linia << " - ";
		getline(lista_plikow, linia);
		cout << linia << endl;
	}
	cout << u8"Podaj nr pliku do wczytania (0 = anuluj): ";
	int numer;
	cin >> numer;
	plik = ifstream("save" + to_string(numer) + ".csv");

	if (plik.is_open()) {
		swiat = Swiat::getInstance(plik);
	}
	cout << "\x1B[2J\033[0;0H";	//czyszczenie ekranu i ustawienie kursora na pocz¹tek
	swiat->rysujSwiat();
	
	plik.close();
	lista_plikow.close();
}

void Swiat::dodajOrganizm(Organizm* organizm) {
	organizmy.push_back(organizm);
}

Swiat::Swiat(int planszaX, int planszaY) {
	this->planszaX = planszaX;
	this->planszaY = planszaY;

	narysowany = false;
	iloscInfo = 0;
	tura = 0;
	czlowiek = nullptr;
}

Swiat* Swiat::instance = nullptr;

Swiat* Swiat::getInstance() {
	return instance;
}

Swiat* Swiat::getInstance(int planszaX, int planszaY) {
	if (instance != nullptr)
		delete instance;
	instance = new Swiat(planszaX, planszaY);
	return instance;
}

Swiat* Swiat::getInstance(ifstream& plik) {	

	delete instance;
	long long tura, planszaX, planszaY;
	string linia;

	getline(plik, linia, ';');
	tura = stoll(linia);

	getline(plik, linia, ';');
	planszaX = stoll(linia);

	getline(plik, linia);
	planszaY = stoll(linia);

	instance = new Swiat(planszaX, planszaY);
	instance->tura = tura;

	while (getline(plik, linia, ';')) {
		Organizm* objekt = nullptr;
		if (linia.size() < 2)
			continue;
		string nazwa = linia.substr(linia.find(' ') + 1, linia.length());

		getline(plik, linia, ';');
		int x = stoll(linia);

		getline(plik, linia, ';');
		int y = stoll(linia);

		getline(plik, linia, ';');
		int sila = stoll(linia);

		getline(plik, linia, ';');
		int wiek = stoll(linia);

		if (nazwa == "Czlowiek") {
			objekt = new Czlowiek(x, y);
			instance->czlowiek = objekt;
			getline(plik, linia, ';');
			int umiejetnosc = stoll(linia);
			((Czlowiek*)objekt)->ustawUmiejetnosc(umiejetnosc);
		}
		else if (nazwa == "Wilk")
			objekt = new Wilk(x, y);
		else if (nazwa == "Owca")
			objekt = new Owca(x, y);
		else if (nazwa == "Lis")
			objekt = new Lis(x, y);
		else if (nazwa == "Zolw")
			objekt = new Zolw(x, y);
		else if (nazwa == "Antylopa")
			objekt = new Antylopa(x, y);

		else if (nazwa == "Trawa")
			objekt = new Trawa(x, y);
		else if (nazwa == "Mlecz")
			objekt = new Mlecz(x, y);
		else if (nazwa == "Guarana")
			objekt = new Guarana(x, y);
		else if (nazwa == "WilczeJagody")
			objekt = new WilczeJagody(x, y);
		else if (nazwa == "BarszczSosnowskiego")
			objekt = new BarszczSosnowskiego(x, y);

		objekt->wzmocnij(sila - objekt->getSila());
		objekt->postarz(wiek);
	}
	return instance;
}

void Swiat::populacjaNaStart() {

	czlowiek = new Czlowiek(rand() % planszaX, rand() % planszaY);
	new Wilk(rand() % planszaX, rand() % planszaY);
	new Wilk(rand() % planszaX, rand() % planszaY);
	new Owca(rand() % planszaX, rand() % planszaY);
	new Owca(rand() % planszaX, rand() % planszaY);
	new Lis(rand() % planszaX, rand() % planszaY);
	new Lis(rand() % planszaX, rand() % planszaY);
	new Zolw(rand() % planszaX, rand() % planszaY);
	new Zolw(rand() % planszaX, rand() % planszaY);
	new Antylopa(rand() % planszaX, rand() % planszaY);
	new Antylopa(rand() % planszaX, rand() % planszaY);
	new Trawa(rand() % planszaX, rand() % planszaY);
	new Mlecz(rand() % planszaX, rand() % planszaY);
	new Guarana(rand() % planszaX, rand() % planszaY);
	new WilczeJagody(rand() % planszaX, rand() % planszaY);
	new BarszczSosnowskiego(rand() % planszaX, rand() % planszaY);
}

void Swiat::wykonajTure() {
	wyczyscInfo();
	tura++;
	organizmy.sort(Organizm::pierwszenstwo);
	for (Organizm* o : organizmy) {
		if (o->getSila() > -1)
			o->akcja();
		else
			break;
	}
}

void Swiat::wyczyscInfo() {
	cout << "\x1B[2J";
	iloscInfo = 0;
}

void Swiat::krawedzGoraLubDol() {
	cout << "XX";
	for (int i = 0; i < planszaX; i++) {
		if (i < CYFRY)
			cout << '.' << i;
		else
			cout << i;
	}
	cout << "XX";
	cout << endl;
}

void Swiat::krawedzieBoczne() {
	for (int i = 0; i < planszaY; i++) {
		if (i < CYFRY)
			cout << '.' << i;
		else
			cout << i;

		for (int j = 0; j < planszaX * 2; j++) {
			cout << " ";
		}
		if (i < CYFRY)
			cout << i << '.' << endl;
		else
			cout << i << endl;
	}
}

void Swiat::rysujSwiat() {
	cout << "\033[2;0H";
	for (int i = 0; i < planszaX * 2 + DODANIE_DLA_ODDZIELENIA; i++) cout << "=";
	cout << endl;
	cout << "TURA: " << tura << endl;

	krawedzGoraLubDol();
	krawedzieBoczne();
	krawedzGoraLubDol();
	cout << u8"\nWASD,\nENTER-tura,\nz-zapisz,\nl-wczytaj\nesc-zakoñcz. " << endl;
	for (Organizm* o : organizmy) {
		if (o->getSila() > -1)
			o->rysowanie();
	}
	cout << "\033[3;" << planszaX * 2 + ODSTEP << "H";
	cout << "AKCJE:" << endl;
}

int Swiat::getPlanszaX() {
	return planszaX;
}

int Swiat::getPlanszaY() {
	return planszaY;
}
