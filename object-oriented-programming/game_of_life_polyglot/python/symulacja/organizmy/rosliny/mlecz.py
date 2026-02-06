from pomocnicze.punkt import Punkt
from symulacja.organizmy.roslina import Roslina


class Mlecz(Roslina):


    SILA = 0
    PROBY = 3

    def __init__(self, polozenie: Punkt):
        super().__init__(polozenie, Mlecz.SILA)


    def akcja(self):

        for i in range(Mlecz.PROBY):

            self.rozsiej()






    def rysowanie(self) -> str:

        return "yellow"


    def __str__(self):

        return "MLECZ"