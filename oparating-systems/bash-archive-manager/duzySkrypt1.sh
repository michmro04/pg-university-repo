#!/bin/bash

# ================================================================================================
#
# Skrypt                       : duzySkrypt1.sh
# Autor                        : Michał Mrowicki (s197982@student.pg.edu.pl)
# Data utowrzenia              : 16.04.2024
# Autor ostatniej modyfikacji  : Michał Mrowicki (s197982@student.pg.edu.pl)
# Ostatnia modyfikacja         : 20.05.2024
# Wersja                       : 1.0
#
# Opis        : Skrypt służy do pakowania, rozpakowywania i edycji istniejących archiwów.
#               Edycja umożliwia dodawanie plików do archiwum, usuwanie plików z archiwum
#               oraz zmianę nazwy archiwum.
#
# Licencja    : Skrypt jest własnością Michał Mrowickiego. Używanie, kopiowanie i modyfikowanie
#               tego skryptu jub jego fragmentów jest dozwolone wyłącznie za zgodą autora.
#
# ===============================================================================================


#Zmienna z wersją skryptu
VERSION="1.0"

#============================================FUNKCJE============================================
#===============Wyświetlanie pomocy========================================
pokaz_help(){
    echo "Użycie: $0 [opcje]"
    echo ""
    echo "Opcje:"
    echo "  -h, --help        Wyświetla pomoc"
    echo "  -v, --version,    Wyświetla wersję skryptu"
    echo ""
    echo "Skrypt służący do pakowania, rozpakowywania i edycji archiwów."
    echo ""
}

#===============Wyświetlanie wersji skryptu================================
pokaz_wersja(){
    echo "Wersja skryptu: ${VERSION}"
    exit 0
}

    # Anaiza argumentów
    while [[ "$1" =~ ^- && ! "$1" == "--" ]]; do
        case $1 in
            -h | --help )
                pokaz_help
                exit 0
                ;;
            -v | --version )
                pokaz_wersja
                exit 0
                ;;
            *)
                echo "Nieznana opcja."
                echo "Możliwe opcje: -v/--version, -h/--help"
                exit 0
                ;;
        esac
    done

#===============Pakowanie archiwum========================================
spakuj() {
    pliki=""
    nazwa_archiwum=""
    lokalizacja=""
    sukces=false

    # Wybór plików
    pliki=$(zenity --file-selection --multiple --separator=' ' --title="Wybierz pliki do archiwum.")

    # Obsługa klawisza anuluj/krzyżyka
    if [ $? -eq 1 ]; then
        echo "Anulowano"
        zenity --error --text="Anulowano."
        exit 1
    fi

    # Sprawdzanie wyboru plików i informacja
    if [ -z "$pliki" ]; then
        zenity --warning --title="UWAGA!" --text="Nie wybrano żadnych plików do archiwum.\nPowstanie puste archiwum."
    else
        echo "Wybrane pliki: ${pliki}"
        zenity --info --text="Wybrane pliki:\n ${pliki}"
    fi

    # Wybór lokalizacji dla nowego archiwum
    while (true); do
        lokalizacja=$(zenity --file-selection --directory --title="Wybierz lokalizację dla tworzonego archiwum.")

        # Obsługa klawisza anuluj/krzyżyka
        if [ $? -eq 1 ]; then
            echo "Anulowano"
            zenity --error --text="Anulowano"
            exit 1;
        fi

        # Sprawdzenie czy wybrano lokalizację
        if [ -z "$lokalizacja" ]; then
            zenity --error --title="Błąd!" --text="Lokalizacja nie może pozostać pusta."
        else
            echo "Wybrana lokalizacja: ${lokalizacja}"
            break
        fi
    done

    # Podanie nazwy nowego archiwum
    while (true); do
        nazwa_archiwum=$(zenity --entry --title="Nazwa archiwum." --text="Podaj nazwę dla archiwum.")

        # Obsługa klawisza anuluj/krzyżyka
        if [ $? -eq 1 ]; then
	    echo "Anulowano"
            zenity --error --text="Anulowano."
            exit 1
        fi

        # Sprawdzenie czy wybrano nazwę archiwum
        if [ -z "$nazwa_archiwum" ]; then
            zenity --error --title="Błąd!" --text="Nazwa archiwum nie może pozostać pusta."
        # Obsługa błędu gdy w danej lokalizacja archiwum o podanej nazwie już istnieje
        elif [ -e "${lokalizacja}/${nazwa_archiwum}.zip" ]; then
            zenity --warning --title="Błąd nazwy!" --text="Archiwum o podanej nazwie już istnieje.\nProszę podać nową nazwę."
        else
            echo "Nazwa archiwum: ${nazwa_archiwum}"
            sukces=true
            break
        fi
    done

    # Wyświetlanie sukcesu
    if [[ "$sukces" == true ]]; then
        zip -r "${lokalizacja}/${nazwa_archiwum}" $pliki
        echo "Sukces! Archiwum spakowano pomyślnie."
        zenity --info --title="Sukces!" --text="Archiwum zostało utowrzone!\nNazwa: ${nazwa_archiwum}\nLokalizacja: ${lokalizacja}"
    fi
}

#===============Sprawdzanie czy wybrany plik jest archiwum typu .zip================
is_archiwum(){
    # Przechwycenie argumentów funkcji
    arch="$1"
    if [[ "$arch" =~ \.zip$ ]] && file -b "$arch" | grep -q 'archive'; then
        return 0
    else
        return 1
    fi
}

#===============Rozpakowywanie archiwum=====================================
rozpakuj() {
    # Zmienne lokalne
    archiwum=""
    lokalizacja=""
    sukces=false

    #Wybór archiwum do rozpakowania
    while (true); do
        archiwum=$(zenity --file-selection --title="Wybierz archiwum do rozpakowania.")

        # Obsługa klawisza anuluj/krzyżyka
        if [ $? -eq 1 ]; then
            echo "Anulowano"
            zenity --error --text="Anulowano."
            exit 1
        fi

        # Sprawdzenie czy wybrany plik jest archiwum
        if is_archiwum "$archiwum"; then
            echo "Wybrane archiwum: ${archiwum}"
            break;
        else
            zenity --error --text="Wybrany plik nie jest archiwum."
        fi
    done

    # Wybór lokalizacji do rozpakowania archiwum
    while (true); do
        lokalizacja=$(zenity --file-selection --directory --title="Wybierz lokalizację docelową.")

        # Obsługa klawisza anuluj/krzyżyka
        if [ $? -eq 1 ]; then
            echo "Anulowano."
            zenity --error --text="Anulowano."
            exit 1
        fi

        # Sprawdzenie czy lokalizacja jest katalogiem i jeśli tak to następuje rozpakowanie
        if [ -d "$lokalizacja" ]; then
            unzip "$archiwum" -d "$lokalizacja"
            if [ $? -eq 0 ]; then
		echo "Lokalizacja do rozpakowania archiwum: ${lokalizacja}"
                sukces=true
                break
            else
               zenity --error --text="Wystąpił błąd podczas rozpakowywania archiwum."
            fi
        else
            zenity --error --text="Nie wybrano lokalizacji."
        fi
     done

    # Wyświetlanie sukcesu
    if [[ "$sukces" == true ]]; then
        echo "Sukce! Pomyślnie rozpakowano archiwum."
        zenity --info --text="Archiwum zostało pomyślnie rozpakowane do ${lokalizacja}."
    fi
}

#==============Edytowanie archiwum========================================
edytuj(){
    operacja=""
    archiwum=""

    # Wybór operacji edycji archiwum
    menu=("Dodaj pliki" "Usuń pliki" "Zmień nazwę")
    while (true); do
        operacja=$(zenity --list --column=Menu "${menu[@]}" --height 260)

        # Obsługa klawisza anuluj/krzyżyka
        if [ $? -eq 1 ]; then
            echo "Anulowano"
            zenity --error --text="Anulowano."
            exit 1
        fi

        # Sprawdzenie czy wybrano operację
        if [ -n "$operacja" ]; then
	    echo "Wybrana operacja: ${operacja} "
            break
        else
            zenity --error --text="Nie wybrano operacji."
        fi
    done

    # Wybór archiwum do edytowania
    while (true); do
        archiwum=$(zenity --file-selection --title="Wybierz archiwum do edytowania.")
        if [ $? -eq 1 ]; then
            echo "Anulowano"
            zenity --error --text="Anulowano."
            exit 1
        fi

        # Sprawdznie czy wybrany plik jest archiwum .zip
        if is_archiwum "$archiwum"; then
            echo "Archiwum do edytowania: ${archiwum}"
            break
        else
            zenity --error --text="Wybrany plik nie jest archiwum."
        fi
    done

    # Wykonanie danej funkcji na podstawie wyboru z przekazaniem jako archumenty archiwum i lokalizacji
    lokalizacja=$(dirname "$archiwum")
    case "$operacja" in
        "Dodaj pliki") dodaj_pliki "$archiwum" "$lokalizacja" ;;
        "Usuń pliki") usun_pliki "$archiwum" "$lokalizacja" ;;
        "Zmień nazwę") zmien_nazwe "$archiwum"  "$lokalizacja" ;;
    esac
}

#==============Dodawanie plików od istniejącego archiwum=================
dodaj_pliki(){
    archiwum="$1"
    lokalizacja="$2"
    pliki=""
    sukces=false

    echo "Wybrano: dodanie plików do archiwum."

    # Wybór plików do dodanie
    pliki=$(zenity --file-selection --multiple --separator=' ' --title="Wybierz pliki do dodania do archiwum.")

    # Obsługa klawisza anuluj/krzyżyka
    if [ $? -eq 1 ]; then
        echo "Anulowano"
        zenity --error --text="Anulowano."
        exit 1
    fi

    # Sprawdznie czy wybrano jakieś pliki
    if [ -z "$pliki" ]; then
        echo "UWAGA! Nie wybrano żadnych plików."
        zenity --warning --title="UWAGA!" --text="Nie wybrano żadnych plików do dodania."
    else
        # Spakowanie archiwum
        zip -r "${archiwum}" $pliki
        sukces=true
    fi

    # Wyświetlanie sukcesu
    if [[ "$sukces" == true ]]; then
        echo "Sukces! Pomylnie dodano pliki do archiwum."
        zenity --info --title="Sukces!" --text="Dodano pliki do do archiwum: ${pliki}"
    fi
}

#==============Usuwanie plików z istniejącego archiwum==================
usun_pliki(){
    # Przechwycenie argumentów funkcji i zmienne lokalne
    archiwum="$1"
    lokalizacja="$2"
    usuwane_pliki=""
    sukces=false

    echo "Wybrano: usuwanie plików z archiwum."

    # Tworzenie katalogu tymczasowego
    temp_katalog=$(mktemp -d)

    # Rozpakowanie plików do katalogu tymczasowego
    unzip "$archiwum" -d "$temp_katalog" > /dev/null

    # Wyświetlanie plików zawartych w archiwum
    find "$temp_katalog" -type f -printf '%P\n'

    # Lista z plikami z katalogu tymczasowego
    pliki_do_wyboru=$(find "$temp_katalog" -type f -printf '%P\n')

    # Sprawdzenie czy archiwum zawierało jakiekolwiek pliki
    if [ -z "$pliki_do_wyboru" ]; then
        echo "UWAGA! Wybrane archiwum nie zawiera żadnych plików."
        zenity --warning --title="UWAGA!" --text="Wybrane archiwum nie zawiera żadnych plików do usunięcia."
        rm -rf "$temp_katalog"
        exit 1
    fi

    # Wybranie plików do usunięcia z katalogu tymczasowego
    usuwane_pliki=$(zenity --list --multiple --separator=' ' --title="Wybierz pliki do usunięcia z archiwum" --column="Pliki" $pliki_do_wyboru)

    # Obsługa klawisza anuluj/krzyżyka 
    if [ $? -eq 1 ]; then
        echo "Anulowano"
        zenity --error --text="Anulowano."
        rm -rf "$temp_katalog"
        exit 1
    fi

    # Sprawdzenie czy wybrano jakiekolwiek pliki do usunięcia
    if [ -z "$usuwane_pliki" ]; then
        echo "Nie wybrano żadnych plików do usunięcia."
        zenity --warning --text="Nie wybrano żadnych plików do usunięcia."
        rm -rf "$temp_katalog"
        exit 1
    fi

    # Usunięcie wybranych plików z katalogu tymczasowego
    for plik in $usuwane_pliki; do
        rm -f "${temp_katalog}/${plik}"
    done

    # Usuwanie starego archiwum
    rm "$archiwum"

    # Tworzenie nowego archiwum z pozostałymi plikami
    cd "${temp_katalog}" && zip -r "${archiwum}" . > /dev/null && cd - > /dev/null
    rm -rf "${temp_katalog}"

    # Sprawdzenie czy operacja utworzenia archiwum zakończyła się sukcesem
    if [[ $? -eq 0 ]]; then
        sukces=true
    fi

    # Wyświetylanie sukcesu
    if [[ "$sukces" == true ]]; then
        zenity --info --title="Sukces!" --text="Wybrane pliki zostały pomylnie usunięte z archiwum: ${archiwum}."
	echo "Sukces! Wybrane pliki zostały pomylnie usunięte z archiwum"
    fi
}

#==============Zmiana nazwy istniejącego archiwum===================================
zmien_nazwe(){
    # Przechwycenie argumentów funkcji i zmienne lokalne
    archiwum="$1"
    lokalizacja="$2"
    sukces=false

    echo "Wybrano: zmiana nazwy archiwum."
    while (true); do
        # Wprowadzenie nowej nazwy dla archiwum
        nowa_nazwa=$(zenity --entry --title="Zmiana nazwy archiwum." --text="Podaj nową nazwę:")

        # Obsługa klawisza anuluj/krzyżyka
        if [ $? -eq 1 ]; then
            echo "Anulowano"
            zenity --error --text="Anulowano."
            exit 1
        fi

        # Sprawdznie czy została wprowadzona nowa nazwa dla archiwum
        if [ -z "$nowa_nazwa" ]; then
            echo "Błąd! Nie podano nowej nazwy."
            zenity --error --title="Błąd!" --text="Nie podano nowej nazwy."
            continue
        fi

        # Obsługa błędu istnienia już archiwum o podanej nowej nazwie a danej lokalizacji
        if [ -e "${lokalizacja}/${nowa_nazwa}.zip" ]; then
            echo "Błąd! Nazwa archiwum w danej lokalizacji już istnieje. Podaj nową nazwę."
            zenity --error --title="Błąd!" --text="Nazwa archiwum w danej lokalizacji już istnieje.\nPodaj inną nazwę."
        else
            # Ustawienie nowej nazwy dla archiwum
            mv "$archiwum" "${lokalizacja}/${nowa_nazwa}.zip"
            sukces=true
            break
        fi
    done

    # Wyświetlenie sukcesu
    if [[ "$sukces" == true ]]; then
        zenity --info --text="Zmieniono nazwę archiwum na: ${nowa_nazwa}.zip"
	echo "Sukces! Pomyslnie zmieniono nazwę archiwum na ${nowa_nazwa}.zip"
    fi
}

#========================================================MAIN=================================================================
while (true); do
    # Wyświetlenie informacji o skrypcie i autorze
    echo "Skrypt służący do pakowania, rozpakowywania i edycji archiwów."
    zenity --info --title "Duży skrypt - Michał Mrowicki, 197982" --text "Skrypt służący do pakowania, rozpakowywania i edycji archiwów."

    # Zmienne okalne
    wybor=""
    menu=""

    # Menu główne
    menu=("Spakuj archiwum" "Rozpakuj archiwum" "Edytuj archiwum" "Zakończ")
    wybor=$(zenity --list --column=Menu "${menu[@]}" --height 260)

    # Obsługa klawisza anuluj/krzyżyka
    if [ $? -eq 1 ]; then
        zenity --error --text="Anulowano."
	echo "Anulowano."
        exit 1
    fi

    echo "Wybrana opcja: ${wybor}."

    # Wywoływanie odpowiednich funkcji na podstawie dokonanego wyboru użytkownika
    case "$wybor" in
        "Spakuj archiwum")
            spakuj
            ;;
        "Rozpakuj archiwum")
            rozpakuj
            ;;
        "Edytuj archiwum")
            edytuj
            ;;
        "Zakończ")
	    echo ""
	    echo "---KONIEC PROGRAMU---"
	    echo ""
            exit 0
            ;;
    esac

    # Pytanie o zakończenie programu
    if  zenity --question --text="Czy zakończyć działanie programu?"; then
        echo ""
        echo "---KONIEC PROGRAMU---"
        echo ""
        exit 0
    fi
done
