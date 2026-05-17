#include "NumericWidget.h"
#include "graphics.hpp"
#include <algorithm>
#include <string>

using namespace genv;

NumericWidget::NumericWidget(int x, int y, int w, int h, int min, int max)
    : Widget(x, y, w, h), _min(min), _max(max), _value(min) {}

void NumericWidget::draw() const {
    // keret
    gout << move_to(_x, _y) << color(255, 255, 255) << box(_w, _h);
    gout << move_to(_x + 2, _y + 2) << color(0, 0, 0) << box(_w - 4, _h - 4);

    // fel le gomb
    int btn_w = 30;
    gout << move_to(_x + _w - btn_w, _y) << color(255, 255, 255) << line(0, _h);
    gout << move_to(_x + _w - btn_w, _y + _h / 2) << line(btn_w, 0);
    // sazm kiir
    gout << color(255, 255, 255);
    gout << move_to(_x - gout.twidth(std::to_string(_value))+_w/2, _y - (gout.cascent() + gout.cdescent())/2+_h/2)
         << text(std::to_string(_value));

    // nyil rajz(fel , le)
    gout << move_to(_x + _w - 20, _y + _h / 4 - 10) << text("+");
    gout << move_to(_x + _w - 20, _y + 3 * _h / 4 - 10) << text("-");
}

void NumericWidget::handle_event(const event& ev) {
    //billenytuzet
    if (ev.type == ev_key) {
        if (ev.keycode == key_up) _value = std::min(_max, _value + 1);
        if (ev.keycode == key_down) _value = std::max(_min, _value - 1);
        if (ev.keycode == key_pgup) _value = std::min(_max, _value + 10);
        if (ev.keycode == key_pgdn) _value = std::max(_min, _value - 10);
    }

    //eger katt
    if (ev.type == ev_mouse && ev.button == btn_left) {
        int btn_w = 30;
        //ha gomb teruleten
        if (ev.pos_x > _x + _w - btn_w && ev.pos_x < _x + _w) {
            if (ev.pos_y > _y && ev.pos_y < _y + _h / 2) {
                _value = std::min(_max, _value + 1);
            }
            if (ev.pos_y > _y + _h / 2 && ev.pos_y < _y + _h) {
                _value = std::max(_min, _value - 1);
            }
        }
    }
}

int NumericWidget::get_int_value() const {
    return _value;
}