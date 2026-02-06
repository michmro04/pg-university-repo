package michmrow.po.graZycie;

import javax.swing.JFrame;
import javax.swing.JButton;
import javax.swing.JTextArea;
import javax.swing.JLabel;
import javax.swing.JPanel;
import javax.swing.JDialog;
import javax.swing.JTextField;
import javax.swing.JScrollPane;
import javax.swing.SwingUtilities;
import java.awt.Font;
import java.awt.BorderLayout;
import java.awt.FlowLayout;
import java.awt.GridBagConstraints;
import java.awt.Insets;
import java.awt.Point;
import java.awt.GridBagLayout;
import java.awt.GridLayout;
import java.awt.Dimension;
import java.awt.event.ActionEvent;
import java.awt.event.ActionListener;
import michmrow.po.graZycie.organizmy.Organizm;
import michmrow.po.graZycie.organizmy.zwierzeta.Czlowiek;

public class Main extends JFrame {
    private Swiat swiat;
    private JTextArea logger;
    private JLabel instrukcja;
    private int planszaX;
    private int planszaY;
    private static final int ROZMIAR_OKNO_X = 1600;
    private static final int ROZMIAR_OKNO_Y = 900;
    private static final int LOGGER_COLUMNS = 50;

    public void dodajInfo(Organizm zrodlo, String tekst){
        String nazwa = zrodlo.getObrazek() + ":";
        logger.append((nazwa + tekst + "\n"));
    }

    public Main() {
        setTitle("Gra w Zycie");
        setSize(ROZMIAR_OKNO_X , ROZMIAR_OKNO_Y);
        setDefaultCloseOperation(EXIT_ON_CLOSE);
        setLocationRelativeTo(null);
        setLayout(new BorderLayout());

        //podawanie rozmiarów swiata
        podajRozmiaryDialog();

        // Tekst dynamiczny (akcje)
        logger = new JTextArea();
        logger.setColumns(ROZMIAR_OKNO_X/30);
        logger.setRows(25);
        logger.setEditable(false);
        logger.setFont(new Font("Monospaced", Font.PLAIN, 17));

        turaLogger(0);

        swiat.populacjaNaStart();
        swiat.rysujSwiat();

        add(new JScrollPane(logger), BorderLayout.EAST);
        add(swiat, BorderLayout.CENTER);
        add(sterowaniePanel(), BorderLayout.EAST);

        swiat.setFocusable(true);
        swiat.requestFocusInWindow();

    }

    private void podajRozmiaryDialog(){
        // Okno dialogowe do podania rozmiaru planszy
        JDialog dialog = new JDialog(this, "Podaj rozmiar planszy", true);
        dialog.setLayout(new FlowLayout());
        dialog.setSize(300, 300);
        dialog.setResizable(false);
        dialog.setLocationRelativeTo(null);

        JLabel labelX = new JLabel("Szerokość planszy: ");
        JTextField fieldX = new JTextField(10);

        JLabel labelY = new JLabel("Wysokość planszy: ");
        JTextField fieldY = new JTextField(10);

        JButton confirmButton = new JButton("Potwierdź");

        // Dodanie akcji do przycisku potwierdzającego
        confirmButton.addActionListener(new ActionListener() {
            @Override
            public void actionPerformed(ActionEvent e) {
                //Pobranie danych z pól tekstowych
                planszaX = Integer.parseInt(fieldX.getText());
                planszaY = Integer.parseInt(fieldY.getText());

                stworzSwiat();

                dialog.dispose();
            }
        });

        dialog.add(labelX);
        dialog.add(fieldX);
        dialog.add(labelY);
        dialog.add(fieldY);
        dialog.add(confirmButton);

        dialog.setVisible(true);
    }

    private void stworzSwiat(){
        swiat = Swiat.getInstance(planszaX, planszaY, this);
    }

    private JPanel sterowaniePanel() {
        JPanel rightPanel = new JPanel();
        rightPanel.setLayout(new BorderLayout());

        // Panel ruchu
        JPanel movementPanel = new JPanel();
        movementPanel.setLayout(new GridBagLayout());
        GridBagConstraints gbc = new GridBagConstraints();
        gbc.insets = new Insets(2, 2, 2, 2);

        JButton upButton = stworzPrzycisk("Góra");
        JButton downButton = stworzPrzycisk("Dół");
        JButton leftButton = stworzPrzycisk("Lewo");
        JButton rightButton = stworzPrzycisk("Prawo");
        JButton abilityButton = stworzPrzycisk("Umiejętność");


            upButton.addActionListener(e -> ruchCzlowieka(new Point(0, -1)));
            downButton.addActionListener(e -> ruchCzlowieka(new Point(0, 1)));
            leftButton.addActionListener(e -> ruchCzlowieka(new Point(-1, 0)));
            rightButton.addActionListener(e -> ruchCzlowieka(new Point(1, 0)));
            abilityButton.addActionListener(e -> umiejetnosc());

        gbc.gridx = 1;
        gbc.gridy = 0;
        movementPanel.add(upButton, gbc);

        gbc.gridx = 1;
        gbc.gridy = 2;
        movementPanel.add(downButton, gbc);

        gbc.gridx = 0;
        gbc.gridy = 1;
        movementPanel.add(leftButton, gbc);

        gbc.gridx = 2;
        gbc.gridy = 1;
        movementPanel.add(rightButton, gbc);

        gbc.gridx = 1;
        gbc.gridy = 1;
        movementPanel.add(abilityButton, gbc);

        // Panel akcji (Następna tura, Zapisz, Wczytaj)
        JPanel actionPanel = new JPanel();
        actionPanel.setLayout(new GridLayout(3, 1));

        JButton nextTurnButton = new JButton("Następna tura");
        JButton saveButton = new JButton("Zapisz");
        JButton loadButton = new JButton("Wczytaj");
        JButton endButton = new JButton("Zakończ");

        nextTurnButton.addActionListener(e -> nastepnaTura());
        saveButton.addActionListener(e -> swiat.zapisz());
        loadButton.addActionListener(e -> swiat.wczytaj());
        endButton.addActionListener(e->System.exit(0));

        actionPanel.add(nextTurnButton);
        actionPanel.add(saveButton);
        actionPanel.add(loadButton);
        actionPanel.add(endButton);

        rightPanel.add(new JScrollPane(logger), BorderLayout.NORTH);
        rightPanel.add(movementPanel, BorderLayout.CENTER);
        rightPanel.add(actionPanel, BorderLayout.SOUTH);

        return rightPanel;
    }

    private JButton stworzPrzycisk(String tekst) {
        JButton button = new JButton(tekst);
        button.setPreferredSize(new Dimension(150, 50));
        return button;
    }

    private void ruchCzlowieka(Point kierunek) {
        Czlowiek czlowiek = swiat.getCzlowiek();
        if(czlowiek.getCzyZyje()) {
            if (czlowiek.ustawKierunek(kierunek)) {
                nastepnaTura();
            }
        }
    }

    private void nastepnaTura() {
        turaLogger(swiat.getTura() + 1);
        swiat.wykonajTure();
        swiat.rysujSwiat();
    }

    private void umiejetnosc() {
        swiat.getCzlowiek().aktywujUmiejetnosc();
    }

    //wyswietlanie numeru tury
    private void turaLogger(int tura){
        logger.append("\n");
        for (int i = 0; i < LOGGER_COLUMNS/3; i++) {
            logger.append("=");
        }
        logger.append("TURA: " + tura);

        for (int i = 0; i < LOGGER_COLUMNS/3; i++) {
            logger.append("=");
        }
        logger.append("\n");
    }

    public static void main(String[] args){
        SwingUtilities.invokeLater(()-> {
            Main app = new Main();
            app.setVisible(true);
        });
    }
}

