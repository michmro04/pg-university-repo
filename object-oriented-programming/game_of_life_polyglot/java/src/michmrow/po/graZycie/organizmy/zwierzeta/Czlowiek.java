package michmrow.po.graZycie.organizmy.zwierzeta;

import java.util.Random;
import java.awt.Point;

public class Czlowiek extends Zwierze {
    private Point kierunek;
    private int umiejetnosc;

    public Czlowiek(int x, int y){
        super("Człowiek",5,4,x,y);
        umiejetnosc=-5;
        kierunek=new Point(0,0);
    }

    @Override
    public void akcja(){
        postarz(1);
        int predkosc=1;
        if (umiejetnosc > 2) // aktywowana PRĘDKOŚĆ ANTYLOPY
            predkosc = 2;
        else if (umiejetnosc > 0) // aktywowana PRĘDKOŚĆ ANTYLOPY po 3 turze
            predkosc = new Random().nextInt(2) + 1; // prawdopodobieństwo 50%

        if (umiejetnosc > -5) // zmniejszanie umiejętności po każdej turze
            umiejetnosc--;

        ustawPolozenie(new Point(getPolozenie().x + kierunek.x * predkosc,
                getPolozenie().y + kierunek.y * predkosc), false);
        kierunek.setLocation(0, 0);
    }


    public boolean ustawKierunek(Point kierunek) {
        int noweX = getPolozenie().x + kierunek.x;
        int noweY = getPolozenie().y + kierunek.y;

        //sprawdzenie czy nowo obrany kierunek miesci się w obrebie planszy
        if (noweX < 0 || noweX >= swiat.getPlanszaX() ||
                noweY < 0 || noweY >= swiat.getPlanszaY()) {
            return false;
        }

        this.kierunek = kierunek;
        return true;
    }

    public void aktywujUmiejetnosc() {
        if (umiejetnosc == -5 && getCzyZyje()) {
            swiat.dodajInfo(this, " Aktywowano PRĘDKOŚĆ ANTYLOPY ");
            umiejetnosc = 5;
        }
    }

    @Override
    public String toString() {
        String info = super.toString();
        info += umiejetnosc + ";";
        return info;
    }

    @Override
    public Czlowiek dziecko() {
        return null;
    }
}
