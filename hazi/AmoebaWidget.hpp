#ifndef AMOEBAWIDGET_HPP
#define AMOEBAWIDGET_HPP

#include "Widgets.hpp"
#include "JatekMester.hpp"

class Application;

class AmoebaWidget : public Widget {
    JatekMester* mester;
    int cella_meret;
public:
    AmoebaWidget(Application* app, int x, int y, int w, int h, JatekMester* jm);
    virtual void draw() override;
    virtual void handle(genv::event ev) override;
    virtual bool is_selected(int mouse_x, int mouse_y) override;
};

#endif