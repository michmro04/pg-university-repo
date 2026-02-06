from random import random
from pomocnicze.punkt import Punkt
from symulacja.organizmy.zwierze import Zwierze

class Antylopa(Zwierze):

    SILA = 4
    INICJATYWA = 4
    ZASIEG = 2
    P_UCIECZKI = 0.5

    def __init__(self, polozenie: Punkt):
        super().__init__(polozenie, Antylopa.SILA, Antylopa.INICJATYWA)


    def akcja(self):
        self._losowyRuch(Antylopa.ZASIEG)

    def czyUciekl(self) -> bool:
        return random() < Antylopa.P_UCIECZKI


    def rysowanie(self) -> str:
        return "#964B00"


    def __str__(self):
        return "ANTYLOPA"