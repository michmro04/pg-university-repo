package michmrow.po.graZycie.organizmy.rosliny;

import michmrow.po.graZycie.organizmy.Organizm;

public class Mlecz extends Roslina {
    public Mlecz(int x, int y) {
        super("Mlecz", 0, x, y);
    }

    @Override
    public void akcja() {
        for (int i = 0; i < 3; i++) {
            super.akcja();
        }
    }

    @Override
    public Organizm dziecko() {
        return new Mlecz(getPolozenie().x, getPolozenie().y);
    }
}
