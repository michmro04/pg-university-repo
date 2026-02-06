from pomocnicze.punkt import Punkt
from symulacja.organizmy.organizm import Organizm
from symulacja.organizmy.roslina import Roslina


class WilczeJagody(Roslina):


    SILA = 0

    def __init__(self, polozenie: Punkt):
        super().__init__(polozenie, WilczeJagody.SILA)

    def dodajModyfikator(self, other : Organizm):

        other.smierc()



    def rysowanie(self) -> str:

        return "#31004C"


    def __str__(self):

        return "WILCZE_JAGODY"