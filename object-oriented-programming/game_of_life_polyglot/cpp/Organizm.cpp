#include "Organizm.h"
#include "Swiat.h"

Organizm::Organizm(string obrazek,int sila, int inicjatywa, int x, int y) {
	this->swiat = Swiat::getInstance();
	this->obrazek = obrazek;
	this->sila = sila;
	this->inicjatywa = inicjatywa;
	this->polozenie = { x , y };
	this->wiek = 0;
	swiat->dodajOrganizm(this);
}

Organizm::Organizm(const Organizm& dany) {
	this->swiat = dany.swiat;
	this->obrazek = dany.obrazek;
	this->sila = dany.sila;
	this->inicjatywa = dany.inicjatywa;
	this->polozenie = dany.polozenie;
	this->wiek = 0;
	swiat->dodajOrganizm(this);
}

string Organizm::toString() {
	string wyjscie = "";

	wyjscie += typeid(*this).name();
	wyjscie += ";";
	wyjscie += to_string(polozenie.first);
	wyjscie += ";";
	wyjscie += to_string(polozenie.second);
	wyjscie += ";";
	wyjscie += to_string(sila);
	wyjscie += ";";
	wyjscie += to_string(wiek);
	wyjscie += ";";

	return wyjscie;
}

bool Organizm::czyUcieka() {
	return false;
}

void Organizm::rysowanie() {
	cout << "\033[" << polozenie.second + 5 << ";" << polozenie.first * 2 + 3 << "H";
	cout << obrazek;
}

int Organizm::getSila() {
	return sila;
}

int Organizm::getInicjatywa() {
	return inicjatywa;
}

int Organizm::getWiek() {
	return wiek;
}

string Organizm::getObrazek() {
	return obrazek;
}

string Organizm::getInnyOrganizm(Organizm* inny) {
	string dany = typeid(*inny).name();
	dany = inny->getObrazek() + " (" + dany.substr(6, dany.length()) + ")";
	return dany;
}

int Organizm::getPolozenieX() {
	return polozenie.first;
}

int Organizm::getPolozenieY() {
	return polozenie.second;
}

void Organizm::postarz(int lata) {
	wiek += lata;
}

void Organizm::wzmocnij(int ileSily) {
	sila += ileSily;
}

void Organizm::zabij() {
	polozenie = { -1,-1 };
	sila = -1;
	inicjatywa = -1;
}

bool Organizm::ustawPolozenie(pair<int, int> polozenie, bool czyPustePole) {

	//poza plansz¹
	if (polozenie.first < 0 || polozenie.first >= swiat->getPlanszaX() || 
		polozenie.second < 0 || polozenie.second >= swiat->getPlanszaY())
		return false;
	
	//chciane pole jest zajête
	if (czyPustePole && swiat->getOrganizm(polozenie) != nullptr)
		return false;

	zeszlePolozenie = this->polozenie;
	Organizm* inny = swiat->getOrganizm(polozenie);
	this->polozenie = polozenie;
	swiat->dodajInfo(this, " Ruch: [" + to_string(zeszlePolozenie.first) + "," + to_string(zeszlePolozenie.second) + 
							"] --> [" + to_string(polozenie.first) + "," + to_string(polozenie.second) + "].");

	if (inny != nullptr) {
		inny->kolizja(this);
	}
	return true;
}

void Organizm::cofnijRuch() {
	ustawPolozenie(zeszlePolozenie, false);
}

int Organizm::pierwszenstwo(Organizm* a, Organizm* b) {
	if (a->inicjatywa > b->inicjatywa)
		return 1;
	else if (a->inicjatywa < b->inicjatywa)
		return 0;
	else {
		if (a->wiek > b->wiek)
			return 1;
		else
			return 0;
	}
}
