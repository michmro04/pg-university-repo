//KALKULATOR ODWROTNEJ NOTACJI POLSKIEJ

#include <iostream>
#include <initializer_list>
#include <string.h>
#include <cmath>
#define CYFRY_INTA 11 //max ilosc cyfr w incie

using namespace std;

enum Operatory {
	NawiasL, NawiasP,
	MIN, MAX,
	Negacja,
	IF,
	Mnozenie, Dzielenie,
	Dodawanie, Odejmowanie,
	Przecinek,
	Liczba,
	Kropka,
};

struct Operator {
	Operatory typ;
	int value;		
};

std::ostream& operator<<(std::ostream& ostr, Operator& o) {	//przeciazenie operatora wypisywania << dla wypisywania Operatora
	if (o.typ == Liczba)
		ostr << o.value;
	else if (o.typ == Dodawanie)
		ostr << "+";
	else if (o.typ == Odejmowanie)
		ostr << "-";
	else if (o.typ == Mnozenie)
		ostr << "*";
	else if (o.typ == Dzielenie)
		ostr << "/";
	else if (o.typ == MIN)
		ostr << "MIN" << o.value;
	else if (o.typ == MAX)
		ostr << "MAX" << o.value;
	else if (o.typ == IF)
		ostr << "IF";
	else if (o.typ == Negacja)
		ostr << "N";
	return ostr;
}

//====================IMPLEMENTACJA LISTY (stosu i kolejki) I JEJ METOD====================
struct Node {
	Operator number;
	Node* next_ptr;
	Node* prev_ptr;
};

class Lista {
	Node* head = nullptr;
	Node* tail = nullptr;

public:
	Lista() : head(nullptr), tail(nullptr) {};

	void pushStack(Operator value) {
		Node* current = new Node;
		current->number = value;
		current->next_ptr = nullptr;
		current->prev_ptr = nullptr;
		if (head == nullptr && tail == nullptr) {
			head = current;
			tail = current;
		}
		else {
			current->next_ptr = head;
			head->prev_ptr = current;
			head = current;
		}
	}

	void pushQueue(Operator value) {
		Node* current = new Node;
		current->number = value;
		current->next_ptr = nullptr;
		current->prev_ptr = nullptr;
		if (head == nullptr && tail == nullptr) {
			head = current;
			tail = current;
		}
		else {
			current->prev_ptr = tail;
			tail->next_ptr = current;
			tail = current;
		}
	}

	Operator pop() {
		if (head != nullptr) {
			Operator removed = head->number;
			Node* toRemove = head;
			head = head->next_ptr;
			delete toRemove;
			if (head == nullptr) tail = nullptr;	//przy sciaganiu ostatniej rzeczy ze stosu
			return removed;
		}
		else {
			cout << "Input error.";
			exit(1);
		}
	}

	Operator& peek() {
		return head->number;
	}

	bool isEmpty() const{
		return(head == nullptr);
	}

	void display() const{		
		Node* begin = head;
		while (begin != nullptr) {
			cout << " " << begin->number;
			begin = begin->next_ptr;
		}
		cout << endl;
	}

	~Lista() {
		if (head != nullptr)
		{
			while (head->next_ptr != nullptr) {
				head = head->next_ptr;
				delete head->prev_ptr;
			}
			delete head;
		}
	}
};

int zliczajLiczbe(char* bufor) {
	int result = 0;
	int ileMiejsc = 0;
	while (bufor[ileMiejsc] != '\0') {
		result = result * 10 + (bufor[ileMiejsc] - '0');
		ileMiejsc++;
	}
	return result;
}

Operator zwrocOperartor(char* bufor) {
	if (!strcmp(bufor, ",")) return { Przecinek, 0 };
	if (!strcmp(bufor, "(")) return { NawiasL, 4 };
	if (!strcmp(bufor, ")")) return { NawiasP, 4 };
	if (!strcmp(bufor, "+")) return { Dodawanie,1 };
	if (!strcmp(bufor, "-")) return { Odejmowanie,1 };
	if (!strcmp(bufor, "*")) return { Mnozenie,2 };
	if (!strcmp(bufor, "/")) return { Dzielenie,2 };
	if (!strcmp(bufor, "N")) return { Negacja, 3 };	//jedynie negacja jest right-associative		
	if (!strcmp(bufor, "IF")) return { IF, 3 };		
	if (!strcmp(bufor, "MIN")) return { MIN, 1 };
	if (!strcmp(bufor, "MAX")) return { MAX, 1 };
	if (!strcmp(bufor, ".")) return { Kropka, 0 };
	else { return { Liczba, zliczajLiczbe(bufor) };
	}
}

//=====================FUNKCJE DO ZAMIANY NA POSTFIX====================
bool sporadzCzyFunkcja(Operatory o) {
	if (o == MAX || o == MIN || o == IF)
		return true;
	else
		return false;
}

void postfixDlaFunkcji(Lista& stos, Lista& stosFun, Operator& dany) {
	stos.pushStack(dany);
	stosFun.pushStack(dany);
}

void postfixDlaDzialan(Lista& stos, Lista& kolejka, Operator& dany) {
	while (!stos.isEmpty() && stos.peek().typ != NawiasL && (dany.value < stos.peek().value || (dany.value == stos.peek().value && dany.typ != Negacja))) {
		kolejka.pushQueue(stos.pop());
	}
	stos.pushStack(dany);
}

void wszystkoPrzedNawiasLnaWyjscie(Lista& stos, Lista& kolejka) {
	while (stos.peek().typ != NawiasL) {
		kolejka.pushQueue(stos.pop());
	}
}

void postfixDlaNawiasP(Lista& stos, Lista& kolejka, Lista& stosFun) {
	wszystkoPrzedNawiasLnaWyjscie(stos, kolejka);

	stos.pop();  //odrzycenie nawiasL

	if (stos.isEmpty() == false && sporadzCzyFunkcja(stos.peek().typ)) {
		stos.pop();
		kolejka.pushQueue(stosFun.pop());
	}
}

void zamienNaPostfix(Lista& stos, Lista& kolejka, Lista& stosFun) {
    char bufor[CYFRY_INTA];  

    do {
        cin >> bufor;  //podanie liczby, operatora lub funkcji

        Operator o = zwrocOperartor(bufor);

        switch (o.typ) {
            case Liczba: {
                kolejka.pushQueue(o);
                break;
            }
            case MAX:
            case MIN:
            case IF: {
				postfixDlaFunkcji(stos, stosFun, o);
                break;
            }
            case Negacja:
            case Dodawanie:
            case Odejmowanie:
            case Mnozenie:
            case Dzielenie: {
				postfixDlaDzialan(stos, kolejka, o);
                break;
            }
            case Przecinek: {
				wszystkoPrzedNawiasLnaWyjscie(stos, kolejka);
                stosFun.peek().value++;
                break;
            }

            case NawiasL:
                stos.pushStack(o);
                break;
            case NawiasP: {
				postfixDlaNawiasP(stos, kolejka, stosFun);
            }
        }
    } while (bufor[0] != '.');  
	
	while (stos.isEmpty() == false) {
		kolejka.pushQueue(stos.pop());
	}
}

//====================FUNKCJE DO ZICZANIA WYNIKU KONCOWEGO=====================
void dodawanie(Lista& stosOperandow) {
	int b = stosOperandow.pop().value;
	int a = stosOperandow.pop().value;
	int wynik = a + b;
	stosOperandow.pushStack({ Liczba, wynik });
}

void odejmowanie(Lista& stosOperandow) {
	int b = stosOperandow.pop().value;
	int a = stosOperandow.pop().value;
	int wynik = a - b;
	stosOperandow.pushStack({ Liczba, wynik });
}

void mnozenie(Lista& stosOperandow) {
	int b = stosOperandow.pop().value;
	int a = stosOperandow.pop().value;
	int wynik = a * b;
	stosOperandow.pushStack({ Liczba, wynik });
}

void dzielenie(Lista& stosOperandow, bool& przezZero) {
	int b = stosOperandow.pop().value;
	int a = stosOperandow.pop().value;
	if (b == 0) {	
		cout << "ERROR";		//ERROR dla dzielenia przez 0
		przezZero = true;
	}
	else {
		int wynik = a / b;
		stosOperandow.pushStack({ Liczba, wynik });
	}
}

void minWartosc(Lista& stosOperandow, Operator& dany) {
	int ile = dany.value;
	int najmniejsza = stosOperandow.pop().value;

	for (int i = 0; i < ile - 1; i++) {
		int zdjeta = stosOperandow.pop().value;
		if (zdjeta < najmniejsza)
			najmniejsza = zdjeta;
	}
	stosOperandow.pushStack({ Liczba, najmniejsza });
}

void maxWartosc(Lista& stosOperandow, Operator& dany) {
	int ile = dany.value;
	int najwieksza = stosOperandow.pop().value;

	for (int i = 0; i < ile - 1; i++) {
		int zdjeta = stosOperandow.pop().value;
		if (zdjeta > najwieksza)
			najwieksza = zdjeta;
	}
	stosOperandow.pushStack({ Liczba, najwieksza });
}

void implikacja(Lista& stosOperandow) {
	int c = stosOperandow.pop().value;
	int b = stosOperandow.pop().value;
	int a = stosOperandow.pop().value;

	if (a > 0) stosOperandow.pushStack({ Liczba, b });
	else stosOperandow.pushStack({ Liczba, c });
}

void negacja(Lista& stosOperandow) {
	int a = stosOperandow.pop().value;
	stosOperandow.pushStack({ Liczba, -a });
}

void wyswietlDzialania(Lista& stosOperandow, Operator& dany) {
	if (dany.typ != Liczba) {
		cout << dany;
		stosOperandow.display();
	}
}

void liczenie(Lista& kolejka, Lista& stosOperandow, bool& przezZero) {
	przezZero = false;
	while (!kolejka.isEmpty() && !przezZero) {
		Operator n = kolejka.pop();

		wyswietlDzialania(stosOperandow, n);

		switch (n.typ) {
			case Liczba: stosOperandow.pushStack(n); break;
			case Dodawanie: {
				dodawanie(stosOperandow);
				break;
			}
			case Odejmowanie: {
				odejmowanie(stosOperandow);
				break;
			}
			case Mnozenie: {
				mnozenie(stosOperandow);
				break;
			}
			case Dzielenie: {
				dzielenie(stosOperandow, przezZero);
				break;
			}
			case (MIN): {
				minWartosc(stosOperandow, n);
				break;
			}
			case (MAX): {
				maxWartosc(stosOperandow, n);
				break;
			}
			case IF: {
				implikacja(stosOperandow);
				break;
			}
			case Negacja: {
				negacja(stosOperandow);
				break;
			}
		}
	}
}


//==============================MAIN==============================
int main() {
	int iloscWierszy;
	cin >> iloscWierszy;

	for (int i = 0l; i < iloscWierszy; i++) {
		Lista stos, kolejka, stosFun, stosOperandow;
		zamienNaPostfix(stos, kolejka, stosFun);

		kolejka.display();
		bool przezZero;

		liczenie(kolejka, stosOperandow, przezZero);
		if (!przezZero) stosOperandow.display();
	}
    return 0;
}