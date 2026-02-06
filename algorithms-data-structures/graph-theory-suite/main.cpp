//Grafy
#include<iostream>
using namespace std;

#define POJEMNOSC_START 10

//Dynamiczna lista jednokierunkowa
class Lista {
private:
	int* numer;
	int pojemnosc;
	int rozmiar;

	//zmiana pojemnoœci Listy
	void zwieksz_pojemnosc() {
		pojemnosc *= 2;
		int* newData = new int[pojemnosc];
		for (int i = 0; i < rozmiar; ++i) {
			newData[i] = numer[i];
		}
		delete[] numer;
		numer = newData;
	}

public:
	//konstruktor
	Lista() : pojemnosc(POJEMNOSC_START), rozmiar(0) {
		numer = new int[pojemnosc];
	}
	
	//konstruktor kopiuj¹cy
	Lista(const Lista& other) : pojemnosc(other.pojemnosc), rozmiar(other.rozmiar) {
		numer = new int[pojemnosc];
		for (int i = 0; i < rozmiar; ++i) {
			numer[i] = other.numer[i];
		}
	}

	//operator przypisania
	Lista& operator=(const Lista& other) {
		if (this == &other) {
			return *this;
		}
		delete[] numer;

		pojemnosc = other.pojemnosc;
		rozmiar = other.rozmiar;
		numer = new int[pojemnosc];
		for (int i = 0; i < rozmiar; ++i) {
			numer[i] = other.numer[i];
		}
		return *this;
	}

	//destruktor
	~Lista() {
		delete[] numer;
	}
	
	//dodawanie na koniec listy
	void pushBack(int value) {
		if (rozmiar == pojemnosc) {
			zwieksz_pojemnosc();
		}
		numer[rozmiar++] = value;
	}

	//zwracanie elementu pod danym indeksem
	int& at(int index) {
		if (index >= 0 && index < rozmiar) {
			return numer[index];
		}
		else {
			throw out_of_range("Index out of range");
		}
	}

	int size() const {
		return rozmiar;
	}
};

//Reprezentacja grafu
struct Graf {
	int wierzcholki; //iloœæ wierzcho³ków
	Lista* sasiedzi; //tablica s¹siadów dla danego wierzcho³ka

	//konstruktor
	explicit Graf(int v)  {
		wierzcholki = v;
		sasiedzi = new Lista[wierzcholki];
	}

	//konstruktor kopiuj¹cy
	Graf(const Graf& other) : wierzcholki(other.wierzcholki) {
		sasiedzi = new Lista[wierzcholki];
		for (int i = 0; i < wierzcholki; ++i) {
			sasiedzi[i] = other.sasiedzi[i];
		}
	}

	//operator przypisania
	Graf& operator=(const Graf& other) {
		if (this == &other) {
			return *this;
		}
		delete[] sasiedzi;

		wierzcholki = other.wierzcholki;
		sasiedzi = new Lista[wierzcholki];
		for (int i = 0; i < wierzcholki; ++i) {
			sasiedzi[i] = other.sasiedzi[i];
		}
		return *this;
	}

	~Graf() {
		delete[] sasiedzi;
	}

	//Dodawanie krawêdzi do grafu nieskierowanego
	void dodajKrawedz(int v, int w) {
		sasiedzi[v].pushBack(w-1);  //tablica zaczyna siê od 0 dlatego odejmujemy 1
	}

	void static merge(Lista& arr, int left, int mid, int right) {
		
		//Tymczasowe podtablice - lewa i prawa
		Lista L, R;		

		//rozmiary dla podtablic
		int rozmiarL = mid - left + 1;	
		int rozmiarR = right - mid;

		//kopiowanie danych do lewej i prawej podtablicy
		for (int i = 0; i < rozmiarL; i++)
			L.pushBack(arr.at(left + i));
		for (int i = 0; i < rozmiarR; i++)
			R.pushBack(arr.at(mid + 1 + i));	

		//inicjalizacja wskaŸników do podtablic lewej i prawej oraz do wynikowej tablicy arr
		int l = 0, r = 0, w = left;		

		//Scalanie danych z L i R z powrotem do arr
		while (l < rozmiarL && r < rozmiarR) {
			//Jeœli bie¿¹cy element w L jest wiêkszy lub równy bie¿¹cemu elementowi umieœæ element z L do arr
			//w przeciwnym razie umieœæ element z R do arr + przesuñ wskaŸnik odpowiednbiej podtablicy oraz wskaŸnik oryginalnej tablicy
			if (L.at(l) >= R.at(r)) {	
				arr.at(w) = L.at(l);	
				l++;					
			}
			else {
				arr.at(w) = R.at(r);
				r++;
			}
			w++;	
		}

		//Kopiowanie pozosta³ych elementów z L i R do arr, jeœli istniej¹
		{
			while (l < rozmiarL) {
				arr.at(w) = L.at(l);
				l++;
				w++;
			}

			while (r < rozmiarR) {
				arr.at(w) = R.at(r);
				r++;
				w++;
			}
		}
	}

	void mergeSort(Lista& arr, int left, int right) {
		if (left < right) {
			int mid = (left + right) / 2;
			mergeSort(arr, left, mid);
			mergeSort(arr, mid + 1, right);
			merge(arr, left, mid, right);
		}
	}

	//==============================CI¥G STOPNIOWY==============================
	void ciagStopniowy() {
		//tymczasowa podtablica stopni
		Lista stopnie;

		for (int i = 0; i < wierzcholki; i++) {
			stopnie.pushBack(sasiedzi[i].size());
		}

		//sortowanie
		mergeSort(stopnie, 0, stopnie.size() - 1);

		//wypisywanie
		for (int i = 0; i < stopnie.size(); i++) {
			cout << stopnie.at(i) << ' ';
		}
		cout << endl;
	}


	//==============================LICZBA SK£ADOWYCH SPÓJNOŒCI==============================
	void liczbaSkladowychSpojnosci() {
		int liczbaSkladowych = 0;

		//tymczasowa tablica odwiedzonych wierzcholków
		Lista odwiedzone;

		//ka¿dy wierzcholek ustawiamy na nieodwiedzony
		for (int i = 0; i < wierzcholki; i++) {
			odwiedzone.pushBack(0);
		}

		//dfs dla ka¿dego wierzcholka - je¿eli liczbaSkladowych bêdzie wiêksza od 1 to oznacza, ¿e musieliœmy 'wyjœæ' jakby z jednej sk³adowej 
		// i wejœæ w inn¹, poniewa¿ nie przeszliœmy przez wszystkiego wierzcholki grafu 'jednym' wywo³aniem algorytmu dfs
		for (int i = 0; i < wierzcholki; i++) {
			if (odwiedzone.at(i) == 0) {
				dfs(i, odwiedzone);
				liczbaSkladowych++;
			}
		}

		//wypisywanie
		cout << liczbaSkladowych << endl;
	}

	//Depth-first search
	void dfs(int v, Lista& odwiedzone) {
		odwiedzone.at(v) = 1;	//wierzchiolek na którym jesteœmy ustawiamy na odwiedzony

		for (int i = 0; i < sasiedzi[v].size(); ++i) {	
			int sasiad = sasiedzi[v].at(i);
			if (odwiedzone.at(sasiad) == 0) {	//wykonujemy dfs dla ka¿dego s¹siada danego wierzcholka, je¿eli nie by³ on wczeœniej odwiedzony
				dfs(sasiad, odwiedzone);
			}
		}
	}
	//==============================DOPE£NIENIE GRAFU==============================
	void dopelnienieGrafu() {
		//obliczamy ile jest wszystkich mo¿liwych krawêdzi o danej liczbie wierzcholków ze wzoru n*(n-1)*(1/2), gdzie n to liczba wierzcholków
		long long krawedzieAll = ((long long)wierzcholki * ((long long)wierzcholki - 1) / 2);
		
		//iloœæ krawêdzi wystêpuj¹cych w danym grafie
		long long krawedzie = 0;

		for (int i = 0; i < wierzcholki; i++) {
			krawedzie += sasiedzi[i].size();
		}

		//zamiana grafu skierowanego na graf prosty
		krawedzie /= 2;

		long long dopelnienie = krawedzieAll - krawedzie;

		cout << dopelnienie << endl;
	}

	//==============================KOLOROWANIE 6.1==============================
	void kolorowanie() {
		
		//Lista kolorów - przyjmuj¹ wartoœci liczb naturalnych
		Lista kolory;

		//wszystkie wierzcholki dostaj¹ kolor 0
		for (int i = 0; i < wierzcholki; i++) {
			kolory.pushBack(0);
		}

		//pierwszy wierzcholek dostaje kolor 1
		kolory.at(0) = 1;

		//dla pozosta³ych wierzchoków obliczamy odpowiedni kolor
		for (int i = 1; i < wierzcholki; i++) {
			kolory.at(i) = obliczKolorWierzcholka(kolory, i);
		}

		//wypisywanie
		for (int i = 0; i < wierzcholki; i++) {
			cout << kolory.at(i) << ' ';
		}
		cout << endl;
	}

	bool czyWolnyKolor(Lista& kolory, int wierzcholek, int kolorStartowy) {
		//sprawdzanie wszystkich s¹siadów dnego wierzcholka
		for (int i = 0; i < sasiedzi[wierzcholek].size(); ++i) {
			int sasiad = sasiedzi[wierzcholek].at(i);
			if (kolory.at(sasiad) == kolorStartowy) {	//kolor jest zajêty
				return false;
			}
		}
		return true;
	}

	int obliczKolorWierzcholka(Lista& kolory, int danyWierzchlek) {
		int kolor = 1;

		//znajdujê pierwszy wolny kolor dla danego wierzcholka
		while (!czyWolnyKolor(kolory, danyWierzchlek, kolor)) {		
			kolor++;
		}
		return kolor;
	}

	//==============================KOLOROWANIE 6.2==============================
	void algorytmLF() {
		Lista wierzcholkiAll;
		Lista kolory;

		//wszystkim wierzcho³kom nadajemy kolor 0
		for (int i = 0; i < wierzcholki; i++) {
			wierzcholkiAll.pushBack(i);
			kolory.pushBack(0);
		}

		//sortujemy wierzcholki wed³ug liczby s¹siadów w kolejnoœci malej¹cej
		mergeSortKolor(wierzcholkiAll, 0, wierzcholkiAll.size() - 1);

		//nadajemy kolor 1 pierwszemu wierzcholkowi w posortowanej liœcie
		kolory.at(wierzcholkiAll.at(0)) = 1;

		//przypisujemy kolory pozosta³ym wierzcholkom
		for (int i = 1; i < wierzcholkiAll.size(); i++) {
			kolory.at(wierzcholkiAll.at(i)) = obliczKolorWierzcholka(kolory, wierzcholkiAll.at(i));
		}

		//wypisywanie
		for (int i = 0; i < wierzcholki; i++) {
			cout << kolory.at(i) << ' ';
		}
		cout << endl;
	}

	void mergeKolor(Lista& arr, int left, int mid, int right) {
		
		//podtablice tymczasowe
		Lista L, R;
		
		//rozmiary dla odtablic
		int rozmiarL = mid - left + 1;
		int rozmiarR = right - mid;

		//kopiowanie danych do tablic tymczasowych
		for (int i = 0; i < rozmiarL; i++)
			L.pushBack(arr.at(left + i));
		for (int i = 0; i < rozmiarR; i++)
			R.pushBack(arr.at(mid + 1 + i));

		//inicjalizacja wskaŸników do podtablic lewej i prawej oraz do wynikowej tablicy arr
		int l = 0, r = 0, w = left;

		//Scalanie danych z L i R z powrotem do arr
		while (l < rozmiarL && r < rozmiarR) {
			//Jeœli bie¿¹cy element w L jest wiêkszy lub równy bie¿¹cemu elementowi w R umieœæ element z L do arr
			//w przeciwnym razie umieœæ element z R do arr + przesuñ wskaŸnik odpowiednbiej podtablicy oraz wskaŸnik oryginalnej tablicy
			if (sasiedzi[L.at(l)].size() >= sasiedzi[R.at(r)].size()) {
				arr.at(w) = L.at(l);
				l++;
			}
			else {
				arr.at(w) = R.at(r);
				r++;
			}
			w++;
		}

		//Kopiowanie pozosta³ych elementów z L i R do arr, jeœli istniej¹
		{
			while (l < rozmiarL) {
				arr.at(w) = L.at(l);
				l++;
				w++;
			}

			while (r < rozmiarR) {
				arr.at(w) = R.at(r);
				r++;
				w++;
			}
		}
	}

	void mergeSortKolor(Lista& arr, int left, int right) {
		if (left < right) {
			int mid = (left + right) / 2;
			mergeSortKolor(arr, left, mid);
			mergeSortKolor(arr, mid + 1, right);
			mergeKolor(arr, left, mid, right);
		}
	}
};


//==============================MAIN==============================
int main() {
	int ileGrafow;
	cin >> ileGrafow;

	//wykonywanie poni¿szych operacji dla ka¿dego grafu
	for (int i = 0; i < ileGrafow; i++) {   
		int ileWierzcholkow;
		cin >> ileWierzcholkow;

		//stworzenie grafu o podanej liczbie wierzcholków
		Graf graf(ileWierzcholkow);

		//podanie iloœci s¹siadów, danych s¹siadów dla danego wierzcholka oraz utworzenie odpowienich krawêdzi
		for (int j = 0; j < ileWierzcholkow; j++){
			int ileSasiadow;
			cin >> ileSasiadow;

			for (int k = 0; k < ileSasiadow; k++) {
				int sasiad;
				cin >> sasiad;
				graf.dodajKrawedz(j, sasiad);   
			}
		}

	//wypisywanie wyników dla danych podpunktów:
		graf.ciagStopniowy();
		graf.liczbaSkladowychSpojnosci();
		
		cout << '?' << endl;
		cout << '?' << endl; 
		cout << '?' << endl;
		
		graf.kolorowanie();
		graf.algorytmLF();

		cout << '?' << endl;
		cout << '?' << endl;
		
		graf.dopelnienieGrafu();
	}

	return 0;
}
