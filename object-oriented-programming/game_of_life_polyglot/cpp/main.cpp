//Gra zycie

#include <iostream>
#include <fstream>
#include <conio.h>
#include <windows.h>
#include <time.h>
#include <chrono>
#include "Swiat.h"
#include "Czlowiek.h"
using namespace std;

enum klawisze {
	gora = 'w',
	dol = 's',
	lewo = 'a',
	prawo = 'd',
	umiejetnosc = ' ',
	enter = 13,
    escape = 27,
	zapisz = 'z',
	wczytaj = 'l'
};

int main() {

	srand(time(NULL));
	SetConsoleTitle(L"Micha³ Mrowicki, 197982");
    SetConsoleOutputCP(CP_UTF8);
   
    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cursorInfo);
    ios::sync_with_stdio(false);

    int planszaX, planszaY;
    cout << u8"Wysokoœæ planszy: ";
    cin >>planszaX;
    cout << u8"Szerokoœæ planszy: ";
    cin >> planszaY;

    cout << "\x1B[2J\033[0;0H";
    cursorInfo.bVisible = false;    //niewidoczny kursor
    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cursorInfo);
    Swiat* swiat = Swiat::getInstance(planszaX, planszaY);
    swiat->populacjaNaStart();
    swiat->rysujSwiat();
    char klawisz;
    ifstream lista_plikow;
    ifstream plik;
    string linia;

    while (1) {
        Czlowiek* czlowiek = dynamic_cast<Czlowiek*>(swiat->getCzlowiek());
        klawisz = _getch();
        if (czlowiek != nullptr)
            switch (klawisz) {
            case gora:
                if (!czlowiek->ustawKierunek({ 0,-1 }))
                    continue;
                break;
            case dol:
                if (!czlowiek->ustawKierunek({ 0, 1 }))
                    continue;
                break;
            case lewo:
                if (!czlowiek->ustawKierunek({ -1, 0 }))
                    continue;
                break;
            case prawo:
                if (!czlowiek->ustawKierunek({ 1, 0 }))
                    continue;
                break;
            case umiejetnosc:
                czlowiek->aktywujUmiejetnosc();
                continue;
            case enter:
                break;
            case escape:
                cout << "\033[100;0H"<< endl;      //ustawieie kursora tak, aby niczego nie przes³aniaæ
                return 0;
            case zapisz:
                swiat->zapisz();
                continue;
            case wczytaj:
                swiat->wczytaj(swiat);
                continue;
            default:
                continue;
            }
        if (klawisz != enter)
            continue;
        swiat->wykonajTure();
        swiat->rysujSwiat();
    }
    return 0;
}
