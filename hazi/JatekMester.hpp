
#ifndef JATEKMESTER_HPP
#define JATEKMESTER_HPP

#include <vector>

class JatekMester {
    std::vector<std::vector<int>> palya;
    int aktualis_jatekos;
    bool jatek_vege;
    int gyozelem_allapot; // 0-folyamatban, 1-jatekos 1 nyert,2-jatekos 2 nyert,3-dontetlen

    bool ellenoriz_iranyt(int r, int c, int dr, int dc, int jatekos);

public:
    JatekMester();

    // sikeres e a lepes
    bool lepes(int oszlop);

    // allapotlekerdeseshez
    int get_mezo(int sor, int oszlop) const;
    int get_aktualis_jatekos() const;
    bool is_jatek_vege() const;
    int get_gyozelem_allapot() const;

    void ellenoriz_gyozelmet(int utolso_sor, int utolso_oszlop);
};

#endif