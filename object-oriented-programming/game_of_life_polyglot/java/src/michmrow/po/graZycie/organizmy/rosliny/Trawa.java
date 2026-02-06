package michmrow.po.graZycie.organizmy.rosliny;

import michmrow.po.graZycie.organizmy.Organizm;

public class Trawa extends Roslina {
    public Trawa(int x, int y){
        super("Trawa", 0,x,y);
    }

    @Override
    public Organizm dziecko(){
        return new Trawa(getPolozenie().x,getPolozenie().y);
    }
}
