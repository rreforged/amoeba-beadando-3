#include "App.hpp"
#include "graphics.hpp"

using namespace genv;

void App::hozzaad(Widget* w) {
    widgetek.push_back(w);
}

void App::futtas() {
    gout.open(800, 600);
    event ev;
    
    while (gin >> ev && ev.keycode != key_escape) {
        for (Widget* w : widgetek) {
            w->handle(ev);
        }
        
        gout << move_to(0, 0) << color(0, 0, 0) << box(800, 600); //kep torles
        for (Widget* w : widgetek) {
            w->draw();
        }
        gout << refresh;
    }
}