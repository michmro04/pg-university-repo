
--dane przed zmianami
SELECT * FROM Usluga;
SELECT * FROM Potrzebny_material;

--kaskadowa usuwanie
DELETE FROM Usluga
WHERE Nazwa_uslugi = 'Konsultacja dermatologiczna';

--dane po obu aktualizacjach	(usuniêcie 'Konsultacja dermatologiczna' z tabeli Usluga oraz usuniêcie 'Testy skórne' z tabeli Potrzebny_material)
SELECT * FROM Usluga;
SELECT * FROM Potrzebny_material;




