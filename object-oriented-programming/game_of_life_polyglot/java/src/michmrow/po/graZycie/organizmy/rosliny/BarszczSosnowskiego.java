package michmrow.po.graZycie.organizmy.rosliny;

import java.awt.Point;
import michmrow.po.graZycie.organizmy.Organizm;
import michmrow.po.graZycie.organizmy.zwierzeta.Zwierze;

public class BarszczSosnowskiego extends Roslina{
    public BarszczSosnowskiego(int x, int y) {
        super("Barszcz-Sosn", 10, x, y);
    }

    @Override
    public void akcja() {
        for (int i = 0; i < 4; i++) {
            Point sasiedzi = new Point(getPolozenie().x + ruchy[i][0], getPolozenie().y + ruchy[i][1]);
            Organizm sasiad = swiat.getOrganizm(sasiedzi);
            if (sasiad != null && sasiad instanceof Zwierze) {
                String nazwa = getInnyOrganizm(sasiad);
                swiat.dodajInfo(this, " Zatruł " + nazwa + ".");
                sasiad.zabij();
            }
        }
    }

    @Override
    public void kolizja(Organizm inny) {
        String nazwa = getInnyOrganizm(inny);
        swiat.dodajInfo(this, " Zatruł " + nazwa + ".");
        inny.zabij();
        zabij();
    }

    @Override
    public Organizm dziecko() {
        return new BarszczSosnowskiego(getPolozenie().x, getPolozenie().y);
    }
}
