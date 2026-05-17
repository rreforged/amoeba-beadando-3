#include "AmoebaWidget.hpp"
#include "graphics.hpp"

using namespace genv;

AmoebaWidget::AmoebaWidget(Application* app, int x, int y, int w, int h, JatekMester* jm)
    : Widget(app, x, y, w, h) {
    mester = jm;
    cella_meret = w / 7;
}

void AmoebaWidget::draw() {
    gout << move_to(_x, _y - 30);

    if (mester->is_jatek_vege() == true) {
        if (mester->get_gyozelem_allapot() == 1) {
            gout << color(255, 0, 0) << text("JATEK VEGE! NYERT A PIROS!");
        } else if (mester->get_gyozelem_allapot() == 2) {
            gout << color(255, 255, 0) << text("JATEK VEGE! NYERT A SARGA!");
        } else {
            gout << color(200, 200, 200) << text("JATEK VEGE! DONTETLEN!");
        }
    } else {
        gout << color(255, 255, 255) << text("Kovetkezik: ");
        if (mester->get_aktualis_jatekos() == 1) {
            gout << color(255, 0, 0) << text("PIROS");
        }
        if (mester->get_aktualis_jatekos() == 2) {
            gout << color(255, 255, 0) << text("SARGA");
        }
    }

    // hatter
    gout << move_to(_x, _y) << color(0, 0, 200) << box(_size_x, _size_y);


    for (int i = 0; i < 6; i++) {
        for (int j = 0; j < 7; j++) {
            int kpx = _x + j * cella_meret + cella_meret / 2;
            int kpy = _y + i * cella_meret + cella_meret / 2;
            int sugar = cella_meret / 2 - 5;

            int mezo_allapot = mester->get_mezo(i, j);

            if (mezo_allapot == 0) {
                gout << color(255, 255, 255);
            } else if (mezo_allapot == 1) {
                gout << color(255, 0, 0);
            } else if (mezo_allapot == 2) {
                gout << color(255, 255, 0);
            }

            gout << move_to(kpx - sugar, kpy - sugar) << box(sugar*2, sugar*2);
        }
    }
}

void AmoebaWidget::handle(event ev) {
    if (ev.type == ev_mouse) {
        if (ev.button == btn_left) {
            if (is_selected(ev.pos_x, ev.pos_y) == true) {

                int oszlop = (ev.pos_x - _x) / cella_meret;

                if (oszlop < 0) {
                    oszlop = 0;
                }
                if (oszlop > 6) {
                    oszlop = 6;
                }

                mester->lepes(oszlop);
            }
        }
    }
}

bool AmoebaWidget::is_selected(int mouse_x, int mouse_y) {
    if (mouse_x >= _x && mouse_x <= _x + _size_x && mouse_y >= _y && mouse_y <= _y + _size_y) {
        return true;
    } else {
        return false;
    }
}