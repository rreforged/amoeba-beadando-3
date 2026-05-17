//
// Created by Gergely Botond on 2026. 04. 19..
//
#ifndef ITK_GRAPHICSLIB_NUMERICWIDGET_H
#define ITK_GRAPHICSLIB_NUMERICWIDGET_H

#include "Widget.h"
#include "graphics.hpp"

class NumericWidget : public Widget {
protected:
    int _value;
    int _min, _max;

    bool is_plus_button(int mx, int my) const;
    bool is_minus_button(int mx, int my) const;

public:
    // konstriktor
    NumericWidget(int x, int y, int w, int h, int min, int max);

    // rajz
    void draw() const override;

    //fel le nyilak
    void handle_event(const genv::event& ev) override;
    //ertek atadasa
    int get_int_value() const override;
};

#endif //ITK_GRAPHICSLIB_NUMERICWIDGET_H