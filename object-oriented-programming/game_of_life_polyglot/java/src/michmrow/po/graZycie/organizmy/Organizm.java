package michmrow.po.graZycie.organizmy;

import java.awt.Point;
import java.awt.Graphics;
import java.awt.Color;
import java.io.Serializable;
import michmrow.po.graZycie.Swiat;
import michmrow.po.graZycie.organizmy.zwierzeta.Zwierze;

public abstract class Organizm implements Serializable {
    private String obrazek;
    private int sila;
    private int inicjatywa;
    private int wiek;
    private boolean czyZyje = true;
    private Point polozenie;
    private Point zeszlePolozenie;
    protected Swiat swiat;
    protected final int[][] ruchy = {{0, 1}, {1, 0}, {0, -1}, {-1, 0}};

    public boolean getCzyZyje(){
        return czyZyje;
    }

    public void setSwiat(Swiat swiat) {
        this.swiat = swiat;
    }

    public Organizm(String obrazek, int sila, int inicjatywa, int x, int y) {
        this.swiat = Swiat.getInstance();
        this.obrazek = obrazek;
        this.sila = sila;
        this.inicjatywa = inicjatywa;
        this.polozenie = new Point(x, y);
        this.wiek = 0;
    }

    public abstract void akcja();

    public abstract void kolizja(Organizm inny);

    public abstract Organizm dziecko();

    public String toString() {
        return getClass().getSimpleName() + ";" + polozenie.x + ";" + polozenie.y + ";" + sila + ";" + wiek + ";";
    }

    public boolean czyUcieka() {
        return false;
    }

    public int getSila() {
        return sila;
    }

    public int getWiek() {
        return wiek;
    }

    public String getObrazek() {
        return obrazek;
    }

    public String getInnyOrganizm(Organizm inny) {
        return inny.getObrazek();
    }

    public Point getPolozenie(){
        return polozenie;
    }

    public void postarz(int lata) {
        wiek+=lata;
    }

    public void wzmocnij(int ileSily) {
        sila += ileSily;
    }

    public void zabij() {
        czyZyje=false;
    }

    public boolean ustawPolozenie(Point pozycja, boolean czyPustePole) {
        // poza planszą
        if (pozycja.x < 0 || pozycja.x >= swiat.getPlanszaX() || pozycja.y < 0 || pozycja.y >= swiat.getPlanszaY())
            return false;

        // chciane pole jest zajęte
        if (czyPustePole && (swiat.getOrganizm(pozycja) != null || swiat.getNowonarodzonyZPola(pozycja)!=null))
            return false;

        zeszlePolozenie = (Point) this.polozenie.clone();
        Organizm inny = swiat.getOrganizm(pozycja);
        this.polozenie = pozycja;
        if(this instanceof Zwierze) {
            swiat.dodajInfo(this, " Ruch: [" + zeszlePolozenie.x + "," + zeszlePolozenie.y +
                    "] --> [" + pozycja.x + "," + pozycja.y + "].");
        }
        if (inny != null) {
            inny.kolizja(this);
        }
        return true;
    }

    public void cofnijRuch() {
        ustawPolozenie(zeszlePolozenie, false);
    }

    public static int pierwszenstwo(Organizm a, Organizm b) {
        if (a.inicjatywa > b.inicjatywa)
            return 1;
        else if (a.inicjatywa < b.inicjatywa)
            return 0;
        else {
            if (a.wiek > b.wiek)
                return 1;
            else
                return 0;
        }
    }

    //funkcja pomocnicza dla dodawania organizmw za pomocą myszki
    static public String[] dodaneKlasy = {
            "zwierzeta.Wilk",
            "zwierzeta.Owca",
            "zwierzeta.Lis",
            "zwierzeta.Zolw",
            "zwierzeta.Antylopa",

            "rosliny.Trawa",
            "rosliny.Guarana",
            "rosliny.WilczeJagody",
            "rosliny.Mlecz",
            "rosliny.BarszczSosnowskiego",
    };

}