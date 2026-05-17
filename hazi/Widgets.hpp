#ifndef WIDGETS_HPP_INCLUDED
#define WIDGETS_HPP_INCLUDED
#include "graphics.hpp"
class Application;
class Widget {
protected:
    int _x, _y, _size_x, _size_y;
    Application * _parent;
public:
    Widget(Application *,int x, int y, int sx, int sy);
    virtual bool is_selected(int mouse_x, int mouse_y);
    virtual void draw() = 0;
    virtual void handle(genv::event ev) = 0;
};
#endif // WIDGETS_HPP_INCLUDED
