#include "JatekMester.hpp"

JatekMester::JatekMester() {
    palya.resize(6);
    for (int i = 0; i < 6; i++) {
        for (int j = 0; j < 7; j++) {
            palya[i].push_back(0);
        }
    }

    aktualis_jatekos = 1;
    jatek_vege = false;
    gyozelem_allapot = 0;
}

int JatekMester::get_mezo(int sor, int oszlop) const { return palya[sor][oszlop]; }
int JatekMester::get_aktualis_jatekos() const { return aktualis_jatekos; }
bool JatekMester::is_jatek_vege() const { return jatek_vege; }
int JatekMester::get_gyozelem_allapot() const { return gyozelem_allapot; }

bool JatekMester::lepes(int oszlop) {
    if (jatek_vege == true) {
        return false;
    }
    if (oszlop < 0 || oszlop >= 7) {
        return false;
    }

    for (int sor = 5; sor >= 0; sor--) {
        if (palya[sor][oszlop] == 0) {
            palya[sor][oszlop] = aktualis_jatekos;

            ellenoriz_gyozelmet(sor, oszlop);

            if (jatek_vege == false) {
                if (aktualis_jatekos == 1) {
                    aktualis_jatekos = 2;
                } else {
                    aktualis_jatekos = 1;
                }
            }
            return true;
        }
    }
    return false;
}

bool JatekMester::ellenoriz_iranyt(int r, int c, int dr, int dc, int jatekos) {
    int szamlalo = 0;
    for (int i = -3; i <= 3; i++) {
        int uj_r = r + i * dr;
        int uj_c = c + i * dc;

        if (uj_r >= 0 && uj_r < 6 && uj_c >= 0 && uj_c < 7) {
            if (palya[uj_r][uj_c] == jatekos) {
                szamlalo = szamlalo + 1;
                if (szamlalo == 4) {
                    return true;
                }
            } else {
                szamlalo = 0;
            }
        } else {
            szamlalo = 0;
        }
    }
    return false;
}

void JatekMester::ellenoriz_gyozelmet(int r, int c) {
    int j = palya[r][c];

    bool v = ellenoriz_iranyt(r, c, 0, 1, j);
    bool f = ellenoriz_iranyt(r, c, 1, 0, j);
    bool a1 = ellenoriz_iranyt(r, c, 1, 1, j);
    bool a2 = ellenoriz_iranyt(r, c, 1, -1, j);

    if (v == true || f == true || a1 == true || a2 == true) {
        jatek_vege = true;
        gyozelem_allapot = j;
        return;
    }

    bool van_ures = false;
    for (int i = 0; i < 7; i++) {
        if (palya[0][i] == 0) {
            van_ures = true;
        }
    }

    if (van_ures == false) {
        jatek_vege = true;
        gyozelem_allapot = 3;
    }
}