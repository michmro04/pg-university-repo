package michmrow.po.graZycie.organizmy.zwierzeta;

import michmrow.po.graZycie.organizmy.Organizm;
import java.util.Random;

public class Zolw extends Zwierze{
    public Zolw(int x, int y){
        super("Zółw", 2,1,x,y);
    }

    @Override
    public void akcja() {
        boolean czyRobiRuch = new Random().nextInt(100) >= 75;
        if (czyRobiRuch)
            super.akcja();
        else
            postarz(1);
    }

    @Override
    public void kolizja(Organizm inny) {
        if (inny.getSila() < 5 && !this.getClass().equals(inny.getClass())) {
            swiat.dodajInfo(this, "Odparł atak " + inny.getObrazek() + ".");
            inny.cofnijRuch();
        } else {
            super.kolizja(inny);
        }
    }

    @Override
    public Zolw dziecko() {
        return new Zolw(getPolozenie().x, getPolozenie().y);
    }






}
