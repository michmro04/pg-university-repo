from pomocnicze.punkt import Punkt
from symulacja.organizmy.roslina import Roslina


class Trawa(Roslina):


    SILA = 0

    def __init__(self, polozenie: Punkt):
        super().__init__(polozenie, Trawa.SILA)


    def rysowanie(self) -> str:

        return "green"


    def __str__(self):

        return "TRAWA"