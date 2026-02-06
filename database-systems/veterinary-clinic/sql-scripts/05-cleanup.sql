-- Sprawdzanie i usuwanie tabel w odpowiedniej kolejnoœci
IF OBJECT_ID(N'dbo.Potrzebny_material', N'U') IS NOT NULL DROP TABLE Potrzebny_material;
IF OBJECT_ID(N'dbo.Recepta', N'U') IS NOT NULL DROP TABLE Recepta;
IF OBJECT_ID(N'dbo.Platnosc', N'U') IS NOT NULL DROP TABLE Platnosc;
IF OBJECT_ID(N'dbo.MetodaPlatnosci', N'U') IS NOT NULL DROP TABLE MetodaPlatnosci;
IF OBJECT_ID(N'dbo.Skarga', N'U') IS NOT NULL DROP TABLE Skarga;
IF OBJECT_ID(N'dbo.Wizyta', N'U') IS NOT NULL DROP TABLE Wizyta;
IF OBJECT_ID(N'dbo.Zwierze', N'U') IS NOT NULL DROP TABLE Zwierze;
IF OBJECT_ID(N'dbo.Lekarz', N'U') IS NOT NULL DROP TABLE Lekarz;
IF OBJECT_ID(N'dbo.Dana_specjalizacja', N'U') IS NOT NULL DROP TABLE Dana_specjalizacja;
IF OBJECT_ID(N'dbo.Wlasciciel', N'U') IS NOT NULL DROP TABLE Wlasciciel;
IF OBJECT_ID(N'dbo.Usluga', N'U') IS NOT NULL DROP TABLE Usluga;
