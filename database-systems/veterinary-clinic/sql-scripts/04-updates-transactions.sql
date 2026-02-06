--dane przed zmianami
SELECT * FROM Usluga;
SELECT * FROM Potrzebny_material;

--kaskadowa aktualizacja
UPDATE Usluga
SET Nazwa_uslugi = 'Szczepienie na wœciekliznê (nowa)'
WHERE Nazwa_uslugi = 'Szczepienie na wœciekliznê';

--dane po aktualizacji
SELECT * FROM Usluga;
SELECT * FROM Potrzebny_material;

