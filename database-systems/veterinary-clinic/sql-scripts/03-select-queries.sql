--3 scenariusze z laboratorium 2 od osoby 1:

/*================================================================================================================
[Scenariusz 1]:
	Lekarz o id=5 potrzebuje znaleŸæ w³aœcicieli wszystkich psów, które by³y przez niego leczone 
	w pierwszej po³owie grudnia 2024 roku, poniewa¿ w tym czasie w lecznicy by³ obecny lek, 
	który okaza³ siê byæ wadliwy. Lekarz potrzebuje siê skontaktowaæ z w³aœcicielami tych zwierz¹t.
Zapytanie:
	Wyœwietl imiê zwierzêcia oraz imiê, nazwisko i numer telefonu w³aœciciela, których zwierzêta by³y leczone
	przez lekarza o id=5 miêdzy 1 a 15 grudnia 2024 roku.
*/
/*
IF OBJECT_ID('Widok_Wizyty_Lekarze', 'V') IS NOT NULL
DROP VIEW Widok_Wizyty_Lekarze;

GO
CREATE VIEW Widok_Wizyty_Lekarze AS
SELECT 
    Wizyta.Id_wizyty,
    Wizyta.Data AS Data_wizyty,
    Zwierze.Id_zwierzecia,
    Zwierze.Imie AS Imie_zwierzecia,
    Zwierze.Gatunek,
    Zwierze.Plec,
    Wlasciciel.Imie AS Imie_wlasciciela,
    Wlasciciel.Nazwisko AS Nazwisko_wlasciciela,
    Wlasciciel.Numer_telefonu,
    Lekarz.Id_lekarza,
    Lekarz.Imie AS Imie_lekarza,
    Lekarz.Nazwisko AS Nazwisko_lekarza
FROM 
    Wizyta
    INNER JOIN Zwierze ON Wizyta.Id_zwierzecia = Zwierze.Id_zwierzecia
    INNER JOIN Wlasciciel ON Zwierze.Id_wlasciciela = Wlasciciel.Id_wlasciciela
    INNER JOIN Lekarz ON Wizyta.Id_lekarza = Lekarz.Id_lekarza;
GO

SELECT 
    Imie_zwierzecia AS Zwierze, 
    Imie_wlasciciela AS Imie, 
    Nazwisko_wlasciciela AS Nazwisko, 
    Numer_telefonu
FROM 
    Widok_Wizyty_Lekarze
WHERE 
    Data_wizyty BETWEEN '2024-12-01' AND '2024-12-15'
    AND Id_lekarza = 5;
*/


/*================================================================================================================
[Scenariusz 2]:
	Zarz¹d chce sprawdziæ jaka metoda p³atnoœci by³a najczêœciej u¿ywana w grudniu 2024 roku.
Zapytanie:
	Zlicz ile razy by³a wykorzystaywana dane metoda p³atnoœci w grudniu 2024 roku a nastêpnie wyœwietl 
	je w kolejnoœci malej¹cej wraz z iloœci¹ ich u¿ycia.
*/
/*
SELECT Metoda_platnosci, COUNT(*) AS Liczba_platnosci
FROM Platnosc
WHERE Platnosc.Id_wizyty IN (
    SELECT Id_wizyty
    FROM Wizyta
    WHERE Data BETWEEN '2024-12-01' AND '2024-12-31'
)
GROUP BY Metoda_platnosci
ORDER BY Liczba_platnosci DESC;
*/


/*================================================================================================================
[Scenariusz 3]:
	Zarz¹d chce poprawiæ opinie o lecznicy. W tym celu chce przeanalizowaæ skargi nadsy³ane do 
	lecznicy przez w³aœcicieli i sprawdziæ na których lekarzy z³o¿ono najwiêcej skarg.
Zapytanie:
	Zlicz skargi z³o¿one na danego lekarza, a nastêpnie wyœwietl imiê i nazwisko lekarzy 
	zgodnie z malej¹c¹ iloœci¹ skarg na nich z³o¿onych. 
*/
/*
SELECT Lekarz.Imie, Lekarz.Nazwisko, COUNT(Skarga.Id_skargi) AS Liczba_skarg
FROM Lekarz
JOIN Skarga ON Lekarz.Id_lekarza = Skarga.Id_lekarza
GROUP BY Lekarz.Imie, Lekarz.Nazwisko
ORDER BY Liczba_skarg DESC
*/



--3 scenariusze z laboratorium 2 od osoby 2:
/*================================================================================================================
[Scenariusz 4]:
	Administracja chce sprezentowaæ noworoczne premie dla weterynarzy.
Zapytanie:
	ZnajdŸ 5 lekarzy, którzy badali samice w roku 2024 oraz otrzymali najmniej skarg.
*/
/*
SELECT TOP 5 
	Lekarz.Imie, Lekarz.Nazwisko, 
	COUNT(DISTINCT Skarga.Id_skargi) AS Liczba_skarg
FROM Lekarz
JOIN Wizyta ON Lekarz.Id_lekarza = Wizyta.Id_lekarza
JOIN Zwierze ON Wizyta.Id_zwierzecia = Zwierze.Id_zwierzecia
LEFT JOIN Skarga ON Lekarz.Id_lekarza = Skarga.Id_lekarza
WHERE 
    Zwierze.Plec = 'Samica'  
    AND YEAR(Wizyta.Data) = 2024 
GROUP BY Lekarz.Imie, Lekarz.Nazwisko
ORDER BY liczba_skarg ASC 
*/


/*================================================================================================================
[Scenariusz 5]:
	Ksiêgowy potrzebujê stworzyæ zestawienia p³atnoœci w celu op³acenia podatków
Zapytanie:
	ZnajdŸ sumê p³atnoœci zrealizowanych od 10.12.2024 do 20.12.2024, gdzie metod¹ p³atnoœci
	by³a p³atnoœæ kart¹, a badane by³y zwierzêta z gatunku psów.
*/
/*
SELECT SUM(Platnosc.Kwota) AS Suma_platnosci
FROM Platnosc
JOIN Wizyta ON Platnosc.Id_wizyty = Wizyta.Id_wizyty
JOIN Zwierze ON Wizyta.Id_zwierzecia = Zwierze.Id_zwierzecia
WHERE 
    Platnosc.Data BETWEEN '2024-12-10 00:00:00' AND '2024-12-20 23:59:59'
    AND Platnosc.Metoda_platnosci = 'Karta p³atnicza'
    AND Zwierze.Gatunek = 'Pies';
*/


/*================================================================================================================
[Scenariusz 6]:
	Administracja chce wykorzystaæ tañsze materia³y. Potrzebuje znaleŸæ materia³y, które
	generowa³y najwiêksze koszty.
Zapytanie:
	ZnajdŸ 5 materia³ów u¿ywanych w wizytach w grudniu 2024 roku, których ³¹czna cena by³a
	najwiêksza.
*/
/*
SELECT TOP 5 
    Potrzebny_material.Nazwa_materialu, 
    SUM(Potrzebny_material.Wartosc * Potrzebny_material.Ilosc) AS Cena_razem
FROM Wizyta
JOIN Usluga ON Wizyta.Opis = Usluga.Nazwa_uslugi
JOIN Potrzebny_material ON Usluga.Nazwa_uslugi = Potrzebny_material.Nazwa_uslugi
WHERE 
    MONTH(Wizyta.Data) = 12
    AND YEAR(Wizyta.Data) = 2024
GROUP BY Potrzebny_material.Nazwa_materialu
ORDER BY Cena_razem DESC;
*/




--Dodatkowe scenariusze
/*================================================================================================================
[Scenariusz 7]:
	Polskie Stowarzyszenie Lekarzy Weterynarii Ma³ych Zwierz¹t zorganizwo³o konkurs dla lecznic dla zwierz¹t.
	Zwyciêskie miejsca s¹ wy³aniane na podstawie jak najwiêkszej œredniej iloœci przeprowadzancybwizyty na jednego lekarza.
Zapytanie:
	Wyœwietl mi œredni¹ iloœæ wizyt przypadaj¹cych na jednego lekarza.
*/
/*
SELECT AVG(Liczba_wizyt) AS Srednia_wizyt_na_lekarza
FROM (
    SELECT Id_lekarza, COUNT(*) AS Liczba_wizyt
    FROM Wizyta
    GROUP BY Id_lekarza
) Wizyty_na_lekarza;
*/


/*================================================================================================================
[Scenariusz 8]:
	Zarz¹d chce znale¿æ w jakim miesi¹cu najlepiej zorganizowaæ wyjazd integracyjny dla wszystkich pracowników 
	oraz aby z powodu czasowego zamkniêcia lecznicy straciæ jak najmniej pieniêdzy.
Zapytanie:
	Wyœwietl mi tygodnie, które by³y najbardziej dochodowe, w kolejnoœci rosn¹cej.
*/
/*
SELECT 
    CAST(YEAR(Data) AS NVARCHAR) + '-' + CAST(DATEPART(WEEK, Data) AS NVARCHAR) AS Rok_Tydzien, 
    SUM(Kwota) AS Dochod
FROM Platnosc
GROUP BY YEAR(Data), DATEPART(WEEK, Data)
ORDER BY Dochod ASC;
*/


/*================================================================================================================
[Scenariusz 9]:
	Lecznica przygotowywuje kampaniê dla zwierz¹t. Chce dotrzeæ do jak najwiêkszej liczby osób i w zwi¹zku z tym zastanwaia siê 
	czy na plakacie promuj¹cym kampaniê powinno byæ wiêcej elementów dotycz¹cych samców czy samic.
Zapytanie:
	Wyœwietl ile jest zwierz¹t ka¿dej z p³ci w bazie dancyh.	
*/
/*
SELECT Plec, COUNT(*) AS Liczba_zwierzat
FROM Zwierze
GROUP BY Plec;
*/


/*================================================================================================================
[Scenariusz 10]:
	Zarz¹d chce sprawdziæ czy dany miesi¹c mo¿e mieæ wp³yw na iloœæ sk³adanych skarg. Aby ewentualnie wykluczyæ ten czynnik
	sprawdza czyiloœæ skarg w ró¿nych miesi¹cach rozk³ada siê mniej wiêcej równomiernie
Zapytanie:
	Zlicz iloœæ skarg w danym miesi¹cu i wyœwietl ich iloœæ w kolejnoœci malej¹cej.
*/
/*
SELECT MONTH(Data) AS Miesiac, YEAR(Data) AS Rok, COUNT(*) AS Liczba_skarg
FROM Skarga
GROUP BY YEAR(Data), MONTH(Data)
ORDER BY Liczba_skarg DESC;
*/


/*================================================================================================================
[Scenariusz 11]:
	Lecznica planuje zakup leków i w tym celu sprawdza na jakie leki jest najwiêksze zapotrzebowanie.
Zapytanie:
	Wyswietl leki najczêœciej przepisywane w lecznicy.
*/
/*
SELECT Nazwa_leku, COUNT(*) AS Liczba_przepisanych
FROM Recepta 
GROUP BY Nazwa_leku
ORDER BY Liczba_przepisanych DESC;
*/

/*
SET TRANSACTION ISOLATION LEVEL SERIALIZABLE;BEGIN TRANSACTION;

BEGIN TRY
    -- Aktualizacja danych lekarza
    UPDATE Lekarz
    SET Numer_telefonu = '123-456-789',
        Email = 'nowy_email@lecznica.pl'
    WHERE Id_lekarza = 1;

    COMMIT TRANSACTION;

END TRY

BEGIN CATCH
    ROLLBACK TRANSACTION;
    PRINT 'Wyst¹pi³ b³¹d: ' + ERROR_MESSAGE();
END CATCH;


SELECT Numer_telefonu 
FROM Lekarz
WHERE Id_lekarza = 1
*/

SELECT 
    W.Id_wizyty,
    W.Opis AS Opis_wizyty,
    R.Nazwa_leku,
    R.Dawkowanie,
    P.Metoda_platnosci,
    P.Kwota
FROM Wizyta W
LEFT JOIN Recepta R ON W.Id_zwierzecia = R.Id_zwierzecia
LEFT JOIN Platnosc P ON W.Id_wizyty = P.Id_wizyty
WHERE W.Id_wizyty = (SELECT MAX(Id_wizyty) FROM Wizyta);


SET TRANSACTION ISOLATION LEVEL SERIALIZABLE;
BEGIN TRANSACTION;

INSERT INTO Wizyta (Opis, Data, Id_zwierzecia, Id_lekarza)
VALUES ('Badanie kontrolne', '2025-01-28 12:30:00', 4, 3);

UPDATE Wizyta
SET Opis = 'Konsultacja z lekarzem'
WHERE Id_wizyty = (SELECT MAX(Id_wizyty) FROM Wizyta);

INSERT INTO Recepta (Nazwa_leku, Dawkowanie, Data, Id_zwierzecia)
VALUES ('Antybiotyk', '1 tabletka dziennie przez 7 dni', '2025-01-28 12:35:00', 4);

INSERT INTO Platnosc (Data, Metoda_platnosci, Kwota, Id_wizyty)
VALUES ('2025-01-28 12:40:00', 'Gotówka', 250.00, (SELECT MAX(Id_wizyty) FROM Wizyta));

UPDATE Platnosc
SET Kwota = 260.00
WHERE Id_platnosci = (SELECT MAX(Id_platnosci) FROM Platnosc);

COMMIT;

SELECT 
    W.Id_wizyty,
    W.Opis AS Opis_wizyty,
    R.Nazwa_leku,
    R.Dawkowanie,
    P.Metoda_platnosci,
    P.Kwota
FROM Wizyta W
LEFT JOIN Recepta R ON W.Id_zwierzecia = R.Id_zwierzecia
LEFT JOIN Platnosc P ON W.Id_wizyty = P.Id_wizyty
WHERE W.Id_wizyty = (SELECT MAX(Id_wizyty) FROM Wizyta);
