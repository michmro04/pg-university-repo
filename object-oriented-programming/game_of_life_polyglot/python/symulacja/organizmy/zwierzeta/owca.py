from pomocnicze.punkt import Punkt
from symulacja.organizmy.zwierze import Zwierze

class Owca(Zwierze):

    SILA = 4
    INICJATYWA = 4

    def __init__(self, polozenie: Punkt):
        super().__init__(polozenie, Owca.SILA, Owca.INICJATYWA)


    def rysowanie(self) -> str:
        return "gray"


    def __str__(self):
        return "OWCA"