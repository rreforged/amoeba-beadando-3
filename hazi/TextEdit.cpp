#include <iostream>
#include "TextEdit.hpp"

using namespace genv;
using namespace std;

TextEdit::TextEdit(Application *parent,
                   int x,int y,int sx,int sy,std::string t)
                    :Widget(parent, x,y,sx,sy),_text(t),_cursor_pos (0)
{

}

void TextEdit::draw()
{
    gout<<move_to(_x,_y)<<color(90,69,100)<<box(_size_x,_size_y);
    gout<<move_to(_x+5,_y+_size_y/2 + gout.cascent()/2)<<color(0,0,0)<<text(_text);
    int cursor_offset = gout.twidth(_text.substr(0, _cursor_pos));
    gout << move_to(_x + 5 + cursor_offset, _y + 5)
         << color(100,10,255) << line(0, _size_y - 10);
}

void TextEdit::handle(event ev)
{
    if (ev.type == ev_mouse && ev.button == btn_left) {
        int relative_x = ev.pos_x - (_x + 5);
        int current_w = 0;
        int best_index = 0;
        for (size_t i = 0; i <= _text.size(); ++i) {
            if (gout.twidth(_text.substr(0, i)) <= relative_x) {
                best_index = i;
            }
        }
        _cursor_pos = best_index;
    }
    if(ev.type==ev_key){

        if (ev.keycode == key_backspace) {
            if (_cursor_pos > 0) {
                _text.erase(_cursor_pos - 1, 1);
                _cursor_pos--;
            }
        }
        else if (ev.keycode == key_delete) {
            if (_cursor_pos < (int)_text.size()) {
                _text.erase(_cursor_pos, 1);
            }
        }
        else if (ev.keycode == key_left) {
            if (_cursor_pos > 0) _cursor_pos--;
        }
        else if (ev.keycode == key_right) {
            if (_cursor_pos < (int)_text.size()) _cursor_pos++;
        }
        else if (ev.keycode >= 32 && ev.keycode < 256) {
            string plusz = "";
            plusz += (char)ev.keycode;
            if (gout.twidth(_text + plusz) < _size_x - 10) {
                _text.insert(_cursor_pos, plusz);
                _cursor_pos++;
            }
        }
    }

}

std::string TextEdit::value() const
{
    return _text;
}
