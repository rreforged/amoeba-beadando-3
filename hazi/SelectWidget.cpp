//
// Created by Gergely Botond on 2026. 04. 19..
//
#include "SelectWidget.h"
#include "graphics.hpp"

using namespace genv;

SelectWidget::SelectWidget(int x, int y, int w, int h, std::vector<std::string> options, int max_visible)
    : Widget(x, y, w, h), _options(options), _max_visible_items(max_visible),
      _selected_index(0), _is_open(false), _first_visible_index(0) {}

void SelectWidget::draw() const {
    //main keret rajz
    gout << move_to(_x, _y) << color(255, 255, 255) << box(_w, _h);
    gout << move_to(_x + 1, _y + 1) << color(0, 0, 0) << box(_w - 2, _h - 2);

    //aktiv elem
    if (!_options.empty()) {
        gout << color(255, 255, 255);
        //szoveg cuccok
        gout << move_to(_x + 5, _y + (_h / 2 -20) + (gout.cascent() / 2))
             << text(_options[_selected_index]);
    }

    //ha lista nyitva
    if (_is_open) {
        for (int i = 0; i < _max_visible_items && (i + _first_visible_index) < (int)_options.size(); ++i) {
            int idx = i + _first_visible_index;
            int item_y = _y + _h + (i * _h);

            // Háttér és kijelölés színe
            if (idx == _selected_index) {
                gout << color(100, 100, 255);
            } else {
                gout << color(50, 50, 50);
            }

            gout << move_to(_x, item_y) << box(_w, _h);

            // Keret az elemeknek
            gout << color(200, 200, 200) << move_to(_x, item_y) << line(_w, 0)
                 << line(0, _h) << line(-_w, 0) << line(0, -_h);

            // Szöveg az elemre
            gout << color(255, 255, 255)
                 << move_to(_x + 5, item_y + (_h / 2 -20) + (gout.cascent() / 2))
                 << text(_options[idx]);
        }
    }
}

void SelectWidget::handle_event(const event& ev) {
    // egerkatt
    if (ev.type == ev_mouse && ev.button == btn_left) {
        // dobozra katt
        if (ev.pos_x >= _x && ev.pos_x <= _x + _w && ev.pos_y >= _y && ev.pos_y <= _y + _h) {
            _is_open = !_is_open;
        }
        else if (_is_open) {
            for (int i = 0; i < _max_visible_items && (i + _first_visible_index) < (int)_options.size(); ++i) {
                int item_y = _y + _h + (i * _h);
                if (ev.pos_x >= _x && ev.pos_x <= _x + _w && ev.pos_y >= item_y && ev.pos_y <= item_y + _h) {
                    _selected_index = i + _first_visible_index;
                    _is_open = false;
                    break;
                }
            }
        }
    }

    //gorgetes
    if (_is_open && ev.type == ev_mouse) {
        if (ev.button == btn_wheelup && _first_visible_index > 0) {
            _first_visible_index--;
        }
        else if (ev.button == btn_wheeldown && _first_visible_index + _max_visible_items < (int)_options.size()) {
            _first_visible_index++;
        }
    }
}

std::string SelectWidget::get_string_value() const {
    if (_options.empty()) return "";
    return _options[_selected_index];
}