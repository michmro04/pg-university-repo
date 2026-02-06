package michmrow.po.graZycie.organizmy.rosliny;

import michmrow.po.graZycie.organizmy.Organizm;

public class WilczeJagody extends Roslina {
    public WilczeJagody(int x, int y){
        super("Wilcze\nJagody", 99, x,y);
    }

    @Override
    public void kolizja(Organizm inny) {
        String nazwa = getInnyOrganizm(inny);
        swiat.dodajInfo(this, " Zatruły " + nazwa + ".");
        inny.zabij();
        zabij();
    }

    @Override
    public Organizm dziecko() {
        return new WilczeJagody(getPolozenie().x, getPolozenie().y);
    }
}
