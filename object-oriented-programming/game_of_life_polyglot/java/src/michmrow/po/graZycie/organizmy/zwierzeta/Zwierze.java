package michmrow.po.graZycie.organizmy.zwierzeta;

import michmrow.po.graZycie.organizmy.Organizm;
import java.awt.Point;
import java.util.Random;

public abstract class Zwierze extends Organizm {
    public Zwierze(String obrazek, int sila, int inicjatywa, int x, int y){
        super(obrazek, sila, inicjatywa, x, y);
    }

    @Override
    public void akcja(){
        postarz(1);
        Random random = new Random();
        int ruch = random.nextInt(4);

        Point nowePolozenie = new Point(getPolozenie().x + ruchy[ruch][0], getPolozenie().y + ruchy[ruch][1]);
        while (!ustawPolozenie(nowePolozenie, false)) {
            ruch = (ruch + 1) % 4;
            nowePolozenie.setLocation(getPolozenie().x + ruchy[ruch][0], getPolozenie().y + ruchy[ruch][1]);
        }
    }

    @Override
    public void kolizja(Organizm inny){
        String drugi = getInnyOrganizm(inny);
        if(this==inny){
            return;
        }

        if(getClass().equals(inny.getClass())){
            if(getWiek()<2 || inny.getWiek()<2){
                return;
            }
            swiat.dodajInfo(this, "Rozmnażanie");
            Zwierze dziecko = (Zwierze) dziecko();
            int ruch = new Random().nextInt(4);

            while(!dziecko.ustawPolozenie(new Point(getPolozenie().x + ruchy[ruch][0], getPolozenie().y + ruchy[ruch][1]), true)){
                ruch++;
                if(ruch>=4){
                    swiat.dodajInfo(this," Brak miejsca na rozmnażanie.");
                    dziecko.zabij();
                    return;
                }
            }
            swiat.dodajOrganizm(dziecko);
        }
        else if(czyUcieka() || inny.czyUcieka()){
            return;
        }
        else if( getSila()>inny.getSila()){
            swiat.dodajInfo(this, " Wygrał/a pojedynek z " + drugi + ".");
            inny.zabij();
        }
        else if (getSila() < inny.getSila()) {
            swiat.dodajInfo(this, " Przegrał/a pojedynek z " + drugi + ".");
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
