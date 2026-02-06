#pragma once
#include "Organizm.h"
class Roslina :
	public Organizm  
{
public:
	Roslina(string obrazek, int sila, int x, int y);
	virtual void akcja();
	virtual void kolizja(Organizm* dany);
};
