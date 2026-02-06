from pomocnicze.punkt import Punkt
from symulacja.organizmy.zwierze import Zwierze

class Wilk(Zwierze):

    SILA = 9
    INICJATYWA = 5

    def __init__(self, polozenie: Punkt):
        super().__init__(polozenie, Wilk.SILA, Wilk.INICJATYWA)


    def rysowanie(self) -> str:

        return "red"


    def __str__(self):
        return "WILK"