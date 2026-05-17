
#ifndef APP_HPP
#define APP_HPP
#include <vector>
#include "Widgets.hpp"

class App {
    std::vector<Widget*> widgetek;
public:
    void futtas();
    void hozzaad(Widget* w);
};
#endif