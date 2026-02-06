package michmrow.po.graZycie;

import michmrow.po.graZycie.organizmy.Organizm;
import michmrow.po.graZycie.organizmy.zwierzeta.*;
import michmrow.po.graZycie.organizmy.rosliny.*;

import java.awt.event.MouseAdapter;
import java.awt.event.MouseEvent;
import java.io.Serializable;
import java.io.FileInputStream;
import java.io.FileOutputStream;
import java.io.ObjectInputStream;
import java.io.ObjectOutputStream;
import java.awt.Color;
import java.awt.GridLayout;
import java.awt.Dimension;
import java.awt.Point;
import java.util.ArrayList;
import java.util.Random;
import java.util.List;
import javax.swing.JPanel;
import javax.swing.JLabel;
import javax.swing.SwingUtilities;
import javax.swing.JPopupMenu;
import javax.swing.JMenuItem;
import javax.swing.JOptionPane;

public class Swiat extends JPanel implements Serializable{
    private List<Organizm> organizmy = new ArrayList<>();
    private ArrayList<Organizm> noweOrganizmy = new ArrayList<>();
    private int planszaX;
    private int planszaY;
    private int tura;
    private static Swiat instance;
    private Organizm czlowiek;
    private Main app;
    transient JPanel[][] plansza;
    transient JLabel[][] labels;

    private Swiat(int planszaX, int planszaY, Main app){
        setLayout(new GridLayout(planszaY,planszaX));

        this.app = app;
        this.planszaX = planszaX;
        this.planszaY = planszaY;

        plansza = new JPanel[planszaX][planszaY];
        labels = new JLabel[planszaX][planszaY];

        for (int j = 0; j < planszaY; j++) {
            for (int i = 0; i < planszaX; i++) {
                plansza[i][j] = new JPanel();
                labels[i][j] = new JLabel(".");

                plansza[i][j].add(labels[i][j]);
                add(plansza[i][j]);

                final int x = i;
                final int y = j;

                plansza[i][j].addMouseListener(new MouseAdapter() {
                @Override
                    public void mousePressed(MouseEvent e){
                    if(SwingUtilities.isRightMouseButton(e))
                        pokazPopupMenu(e,x,y);
                }
                });
            }
        }

        tura = 0;
        czlowiek = null;
    }

    //dodawanie organizmów za pomocą myszki
    private void pokazPopupMenu(MouseEvent e, int x, int y){
        JPopupMenu popupMenu = new JPopupMenu();
        for(String nazwa : Organizm.dodaneKlasy){
            String simpleClassName = nazwa.substring(nazwa.lastIndexOf('.')+1);
            JMenuItem menuItem = new JMenuItem(simpleClassName);

            menuItem.addActionListener(event ->{
                try{
                    String fullClassName = "michmrow.po.graZycie.organizmy." + nazwa;
                    Class<?> clazz = Class.forName(fullClassName);
                    Organizm organizm = (Organizm) clazz.getConstructor(int.class,int.class).newInstance(x,y);
                    dodajOrganizmNaPole(organizm);
                }catch (Exception ex){
                    ex.printStackTrace();
                }
            });
            popupMenu.add(menuItem);
        }
        popupMenu.show(e.getComponent(),e.getX(),e.getY());
    }

    // funkcja dla dodawania organizmów za pomocą myszki
    private void dodajOrganizmNaPole(Organizm organizm) {
        dodajOrganizm(organizm);
        aktualizujOrganizmy();
        rysujSwiat();
    }

    public static Swiat getInstance(){
        return instance;
    }

    public static Swiat getInstance(int planszaX, int planszaY, Main app){
        if(instance != null){
            instance=null;
        }
        instance = new Swiat(planszaX, planszaY, app);
        return instance;
    }

    public void zapisz() {
        try(
                FileOutputStream fout = new FileOutputStream("save");
                ObjectOutputStream oos = new ObjectOutputStream(fout)
        ){
            oos.writeObject(this);
        } catch (Exception ex) {
            JOptionPane.showMessageDialog(null, "Nie udało się zapisać gry", "Błąd", JOptionPane.ERROR_MESSAGE);
            return;
        }
        JOptionPane.showMessageDialog(null, "Zapisano grę", "Sukces", JOptionPane.INFORMATION_MESSAGE);
    }

    public void wczytaj(){
        try(
                FileInputStream fin = new FileInputStream("save");
                ObjectInputStream oos = new ObjectInputStream(fin)
        ){
            Swiat wczytany = (Swiat) oos.readObject();
            planszaX= wczytany.planszaX;
            planszaY=wczytany.planszaY;
            tura=wczytany.tura;
            organizmy=wczytany.organizmy;
            czlowiek= wczytany.czlowiek;

            removeAll();
            plansza = new JPanel[planszaX][planszaY];
            labels = new JLabel[planszaX][planszaY];

            for (int j = 0; j < planszaY; j++) {
                for (int i = 0; i < planszaX; i++) {
                    plansza[i][j] = new JPanel();
                    labels[i][j] = new JLabel(".");

                    plansza[i][j].add(labels[i][j]);
                    add(plansza[i][j]);
                }
            }

            for(Organizm o : organizmy){
                o.setSwiat(this);
            }
            rysujSwiat();

        } catch (Exception ex) {
            JOptionPane.showMessageDialog(null, "Nie udało się zapisać gry", "Błąd", JOptionPane.ERROR_MESSAGE);
            return;
        }
        JOptionPane.showMessageDialog(null, "Wczytano grę", "Sukces", JOptionPane.INFORMATION_MESSAGE);

    }

    public void dodajOrganizm(Organizm organizm){
        noweOrganizmy.add(organizm);
    }

    public void populacjaNaStart(){
        Random random = new Random();
        dodajOrganizm(new Czlowiek(random.nextInt(planszaX), random.nextInt(planszaY)));
        czlowiek = (Czlowiek) noweOrganizmy.get(0);

        dodajOrganizm(new Wilk(random.nextInt(planszaX), random.nextInt(planszaY)));
        dodajOrganizm(new Wilk(random.nextInt(planszaX), random.nextInt(planszaY)));
        dodajOrganizm(new Owca(random.nextInt(planszaX), random.nextInt(planszaY)));
        dodajOrganizm(new Owca(random.nextInt(planszaX), random.nextInt(planszaY)));
        dodajOrganizm(new Lis(random.nextInt(planszaX), random.nextInt(planszaY)));
        dodajOrganizm(new Lis(random.nextInt(planszaX), random.nextInt(planszaY)));
        dodajOrganizm(new Zolw(random.nextInt(planszaX), random.nextInt(planszaY)));
        dodajOrganizm(new Zolw(random.nextInt(planszaX), random.nextInt(planszaY)));
        dodajOrganizm(new Antylopa(random.nextInt(planszaX), random.nextInt(planszaY)));
        dodajOrganizm(new Antylopa(random.nextInt(planszaX), random.nextInt(planszaY)));
        dodajOrganizm(new Trawa(random.nextInt(planszaX), random.nextInt(planszaY)));
        dodajOrganizm(new Mlecz(random.nextInt(planszaX), random.nextInt(planszaY)));
        dodajOrganizm(new Guarana(random.nextInt(planszaX), random.nextInt(planszaY)));
        dodajOrganizm(new WilczeJagody(random.nextInt(planszaX), random.nextInt(planszaY)));
        dodajOrganizm(new BarszczSosnowskiego(random.nextInt(planszaX), random.nextInt(planszaY)));

        aktualizujOrganizmy();
    }

    //unkcja aktualizująca organizmy na planszy - dodanie nowonarodzonych i usunięcie zmarłych
    public void aktualizujOrganizmy(){
        organizmy.addAll(noweOrganizmy);
        noweOrganizmy.clear();
        organizmy.removeIf((o) -> !o.getCzyZyje());
    }

    //funkcje pomocnicza dla ustawiania położenia organizmu - sprawdzamy czy pole, na które chce się
    //ruszyć organizm jest zajęte przez nowonarodzony chwilę wczesniej organizm
    public Organizm getNowonarodzonyZPola(Point pozycja){
        if(pozycja.x<0 || pozycja.x>=planszaX || pozycja.y<0 || pozycja.y>=planszaY){
            return null;
        }
        for(Organizm o : noweOrganizmy){
            if(o.getPolozenie().equals(pozycja)){
                return o;
            }
        }
        return null;
    }

    public Organizm getOrganizm(Point pozycja){
        if(pozycja.x<0 || pozycja.x>=planszaX || pozycja.y<0 || pozycja.y>=planszaY){
            return null;
        }
        for(Organizm o : organizmy){
            if(o.getPolozenie().equals(pozycja)){
                return o;
            }
        }
        return null;
    }

    public void wykonajTure(){
        tura++;
        organizmy.sort(Organizm::pierwszenstwo);

        for(Organizm o : organizmy){
            if(o.getCzyZyje()){
                o.akcja();
            }
        }
        aktualizujOrganizmy();
    }

    public int getTura() {
        return tura;
    }

    public void dodajInfo(Organizm zrodlo, String tekst){
       app.dodajInfo(zrodlo,tekst);
    }

    public Czlowiek getCzlowiek(){
        return (Czlowiek) czlowiek;
    }

    public int getPlanszaX(){
        return planszaX;
    }

    public int getPlanszaY(){
        return planszaY;
    }

    public void rysujSwiat(){

        for (int i = 0; i < planszaX; i++) {
            for (int j = 0; j < planszaY; j++) {
                Point pozycja = new Point(i,j);
                Organizm o = getOrganizm(pozycja);

                if (o == null || o.getSila() < 0) {
                    plansza[pozycja.x][pozycja.y].setBackground(Color.DARK_GRAY);
                    labels[pozycja.x][pozycja.y].setText(" ");
                }
                else {
                    plansza[pozycja.x][pozycja.y].setBackground(o instanceof Zwierze ? (o instanceof Czlowiek ? Color.BLUE : Color.RED) : Color.GREEN);
                    labels[pozycja.x][pozycja.y].setText(o.getObrazek());
                }
            }
        }
    }

}