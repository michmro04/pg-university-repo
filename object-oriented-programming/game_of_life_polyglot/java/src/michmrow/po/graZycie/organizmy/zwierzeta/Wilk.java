package michmrow.po.graZycie.organizmy.zwierzeta;

public class Wilk extends Zwierze {
    public Wilk(int x, int y){
        super("Wilk",9,5,x,y);
    }
    @Override
    public Wilk dziecko(){
        return new Wilk(getPolozenie().x, getPolozenie().y);
    }
}
