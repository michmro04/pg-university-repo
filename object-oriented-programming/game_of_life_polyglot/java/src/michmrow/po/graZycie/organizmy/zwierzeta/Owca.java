package michmrow.po.graZycie.organizmy.zwierzeta;

public class Owca extends Zwierze{
    public Owca(int x, int y){
        super("Owca",4,4,x,y);
    }

    @Override
    public Owca dziecko(){
        return new Owca(getPolozenie().x,getPolozenie().y);
    }
}
