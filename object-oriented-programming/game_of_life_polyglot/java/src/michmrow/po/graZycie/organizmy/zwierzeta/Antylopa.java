package michmrow.po.graZycie.organizmy.zwierzeta;

import michmrow.po.graZycie.organizmy.Organizm;
import java.util.Random;
import java.awt.Point;

public class Antylopa extends Zwierze{
    private final int[][] ruchy = {{0, 2}, {2, 0}, {0, -2}, {-2, 0}, {1, 1}, {1, -1}, {-1, 1}, {-1, -1}};

    public Antylopa(int x, int y) {
        super("Antylopa", 4, 4, x, y);
    }

    @Override
    public void akcja() {
        postarz(1);

        int ruch = new Random().nextInt(8);
        while (!ustawPolozenie(new Point(getPolozenie().x + ruchy[ruch][0], getPolozenie().y + ruchy[ruch][1]), false)) {
            ruch++;
            ruch %= 8;
        }
    }

    @Override
    public boolean czyUcieka() {
        boolean ucieka = new Random().nextBoolean();
        if (ucieka) {
            int ruch = 0;
            while (!ustawPolozenie(new Point(getPolozenie().x + ruchy[ruch][0], getPolozenie().y + ruchy[ruch][1]), true)) {
                ruch++;
                if (ruch == 8) {
                    swiat.dodajInfo(this, "Nie udało się uciec");
                    return false;
                }
            }
            swiat.dodajInfo(this, " Udalo sie uciec.");
            return true;
        }
        return false;
    }

    @Override
    public Antylopa dziecko() {
        return new Antylopa(getPolozenie().x, getPolozenie().y);
    }
}
