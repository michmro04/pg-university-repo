package michmrow.po.graZycie.organizmy.rosliny;

import michmrow.po.graZycie.organizmy.Organizm;
import java.awt.Point;
import java.util.Random;

public abstract class Roslina extends Organizm {

    public Roslina(String obrazek, int sila, int x, int y){
        super(obrazek, sila, 0, x, y);
    }

    @Override
    public void akcja(){
        boolean zasieje = new Random().nextInt(10) == 0; // prawdopodobieństwo na zasiew 10%
        if (zasieje) {
            Roslina dziecko = (Roslina) this.dziecko();
            int ruch = new Random().nextInt(4);

            // sprawdzanie pól dookoła
            while (!dziecko.ustawPolozenie(new Point(getPolozenie().x + ruchy[ruch % 4][0], getPolozenie().y + ruchy[ruch % 4][1]), true)) {
                ruch++;
                if (ruch > 8) {
                    swiat.dodajInfo(this, " Nie ma miejsca na rozsianie.");
                    dziecko.zabij();
                    return;
                }
            }
            swiat.dodajOrganizm(dziecko);
            swiat.dodajInfo(this, " Rozsiała się.");
        }
    }

    @Override
    public void kolizja(Organizm inny){
        String drugi = getInnyOrganizm(inny);

        if (this == inny) {
            return;
        }
        if (getSila() > inny.getSila()) {
            swiat.dodajInfo(this, " Zatruł/a napastnika - " + drugi + ".");
            inny.zabij();
        } else if (getSila() < inny.getSila()) {
            swiat.dodajInfo(this, " Został/a zdeptane przez " + drugi + ".");
            zabij();
        } else {
            String pierwszy = getInnyOrganizm(this);
            swiat.dodajInfo(this, " Równowaga sił - umiera " + pierwszy + " oraz " + drugi + ".");
            zabij();
            inny.zabij();
        }
    }
    @Override
    public abstract Organizm dziecko();
}
