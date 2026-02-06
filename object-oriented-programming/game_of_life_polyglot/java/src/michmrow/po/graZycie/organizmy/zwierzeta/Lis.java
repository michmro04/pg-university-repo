package michmrow.po.graZycie.organizmy.zwierzeta;

import java.util.Random;
import java.awt.Point;

public class Lis extends Zwierze{
    public Lis(int x, int y){
        super("Lis",3,7,x,y);
    }

    @Override
    public void akcja() {
        postarz(1);
        Random random = new Random();
        int ruch = random.nextInt(4);
        while (ruch <= 8) {
            int nowePolozenieX = getPolozenie().x + ruchy[ruch % 4][0];
            int nowePolozenieY = getPolozenie().y + ruchy[ruch % 4][1];
            if (swiat.getOrganizm(new Point(nowePolozenieX, nowePolozenieY)) == null) {
                if (ustawPolozenie(new Point(nowePolozenieX, nowePolozenieY), false))
                    break;
            } else if (swiat.getOrganizm(new Point(nowePolozenieX, nowePolozenieY)).getSila() <= getSila()) {
                if (ustawPolozenie(new Point(nowePolozenieX, nowePolozenieY), false))
                    break;
            }
            ruch++;
        }
    }

    @Override
    public Lis dziecko() {
        return new Lis(getPolozenie().x, getPolozenie().y);
    }
}
