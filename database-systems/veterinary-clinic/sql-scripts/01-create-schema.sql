CREATE TABLE Wlasciciel (
    Id_wlasciciela INT PRIMARY KEY IDENTITY(1,1),
    Imie NVARCHAR(32) NOT NULL,
    Nazwisko NVARCHAR(64) NOT NULL,
    Numer_telefonu NVARCHAR(16) NOT NULL UNIQUE,
    Email NVARCHAR(64) NOT NULL UNIQUE
);

CREATE TABLE Zwierze (
    Id_zwierzecia INT PRIMARY KEY IDENTITY(1,1),
    Imie NVARCHAR(32) NOT NULL,
    Gatunek NVARCHAR(32) NOT NULL,
    Plec NVARCHAR(10) NOT NULL CHECK (Plec IN ('Samiec', 'Samica')),
    Rasa NVARCHAR(64) NOT NULL,
    Data_urodzenia DATE NOT NULL,
    Id_wlasciciela INT NOT NULL FOREIGN KEY REFERENCES Wlasciciel
        ON UPDATE CASCADE
        ON DELETE CASCADE
);

CREATE TABLE Dana_specjalizacja (
    Nazwa NVARCHAR(50) PRIMARY KEY CHECK (Nazwa IN ('Chirurgia', 'Kardiologia', 'Dermatologia', 'Onkologia', 'Neurologia', 'Inne'))
);

CREATE TABLE Lekarz (
    Id_lekarza INT PRIMARY KEY IDENTITY(1,1),
    Imie NVARCHAR(32) NOT NULL,
    Nazwisko NVARCHAR(64) NOT NULL,
    Numer_telefonu NVARCHAR(16) NOT NULL UNIQUE,
    Email NVARCHAR(64) NOT NULL UNIQUE,
    Specjalizacja NVARCHAR(50) NOT NULL FOREIGN KEY REFERENCES Dana_specjalizacja (Nazwa)
        ON UPDATE CASCADE
        ON DELETE CASCADE,
    Data_urodzenia DATE NOT NULL
);


CREATE TABLE Wizyta (
    Id_wizyty INT PRIMARY KEY IDENTITY(1,1),
    Opis NVARCHAR(MAX) NOT NULL,
    Data DATETIME NOT NULL,
    Id_zwierzecia INT NOT NULL FOREIGN KEY REFERENCES Zwierze
        ON UPDATE CASCADE
        ON DELETE CASCADE,
    Id_lekarza INT NOT NULL FOREIGN KEY REFERENCES Lekarz
        ON UPDATE CASCADE
        ON DELETE CASCADE
);

CREATE TABLE MetodaPlatnosci (
    Nazwa NVARCHAR(32) PRIMARY KEY CHECK (Nazwa IN ('Gotówka', 'Karta p³atnicza', 'BLIK', 'Voucher/Karta podarunkowa', 'Google Pay/Apple Pay'))
);

CREATE TABLE Platnosc (
    Id_platnosci INT PRIMARY KEY IDENTITY(1,1),
    Data DATETIME NOT NULL,
    Metoda_platnosci NVARCHAR(32) NOT NULL FOREIGN KEY REFERENCES MetodaPlatnosci (Nazwa)
        ON UPDATE CASCADE
        ON DELETE CASCADE,
    Kwota DECIMAL(10, 2) NOT NULL,
    Id_wizyty INT NOT NULL FOREIGN KEY REFERENCES Wizyta
        ON UPDATE CASCADE
        ON DELETE CASCADE
);

CREATE TABLE Usluga (
    Nazwa_uslugi NVARCHAR(128) PRIMARY KEY,
    Opis NVARCHAR(MAX) NOT NULL,
    Cena DECIMAL(10, 2) NOT NULL
);

CREATE TABLE Potrzebny_material (
    Nazwa_materialu NVARCHAR(128) PRIMARY KEY,
    Nazwa_uslugi NVARCHAR(128) NOT NULL FOREIGN KEY REFERENCES Usluga
        ON UPDATE CASCADE
        ON DELETE CASCADE,
    Ilosc INT NOT NULL,
    Wartosc DECIMAL(10, 2) NOT NULL
);

CREATE TABLE Recepta (
    Id_recepty INT PRIMARY KEY IDENTITY(1,1),
    Nazwa_leku NVARCHAR(64) NOT NULL,
    Dawkowanie NVARCHAR(64) NOT NULL,
    Data DATETIME NOT NULL,
    Id_zwierzecia INT NOT NULL FOREIGN KEY REFERENCES Zwierze
        ON UPDATE CASCADE
        ON DELETE CASCADE
);

CREATE TABLE Skarga (
    Id_skargi INT PRIMARY KEY IDENTITY(1,1),
    Opis NVARCHAR(MAX) NOT NULL,
    Data DATETIME NOT NULL,
    Id_wlasciciela INT NOT NULL FOREIGN KEY REFERENCES Wlasciciel
        ON UPDATE CASCADE
        ON DELETE CASCADE,
    Id_lekarza INT NOT NULL FOREIGN KEY REFERENCES Lekarz
        ON UPDATE CASCADE
        ON DELETE CASCADE
);
