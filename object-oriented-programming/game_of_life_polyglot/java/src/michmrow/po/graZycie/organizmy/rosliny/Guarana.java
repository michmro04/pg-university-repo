package michmrow.po.graZycie.organizmy.rosliny;

import michmrow.po.graZycie.organizmy.Organizm;

public class Guarana extends Roslina{
    public Guarana(int x, int y){
        super("Guarana",0,x,y);
    }

    @Override
    public void kolizja(Organizm inny){
        String wzmocniony = getInnyOrganizm(inny);
        swiat.dodajInfo(this, " Wzmocniła " + wzmocniony + ".");
        inny.wzmocnij(3);
        zabij();
    }

    @Override
    public Organizm dziecko() {
        return new Guarana(getPolozenie().x, getPolozenie().y);
    }
}
