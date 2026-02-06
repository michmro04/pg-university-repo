#pragma once
#include <iostream>
#include <string>
#define USE_EMOJI 1
using namespace std;

class Swiat;
class Organizm
{
private:
	string obrazek;
	int sila;
	int inicjatywa;
	int wiek;
	pair<int, int> polozenie;
	pair<int, int> zeszlePolozenie;

protected:
	Swiat* swiat;
	const int ruchy[4][2] = { {0,1} , {1,0} , {0,-1} , {-1,0} };	

public:
	Organizm(string obrazek,int sila, int inicjatywa, int x, int y);	//konstruktor
	Organizm(const Organizm& dany);	//konstruktor kopiuj¹cy

	virtual void akcja() = 0;
	virtual void kolizja(Organizm* inny) = 0;
	virtual Organizm* dziecko() = 0;
	virtual string toString();					//do zapisu organizmu do pliku
	virtual bool czyUcieka();
	void rysowanie();

	int getSila();
	int getInicjatywa();
	int getWiek();
	string getObrazek();						//do wyswietlania w terminalu
	string getInnyOrganizm(Organizm* inny);		//do wyswietlania w terminalu
	int getPolozenieX();
	int getPolozenieY();

	void postarz(int lata=1);
	void wzmocnij(int ileSily);
	void zabij();

	bool ustawPolozenie(pair<int, int> pozycja, bool czyPustePole);
	void cofnijRuch();

	static int pierwszenstwo(Organizm* a, Organizm* b);

};

