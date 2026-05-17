#ifndef ITK_GRAPHICSLIB_SELECTWIDGET_H
#define ITK_GRAPHICSLIB_SELECTWIDGET_H

#include "Widget.h"
#include "graphics.hpp"
#include <vector>
#include <string>

class SelectWidget : public Widget {
protected:
    std::vector<std::string> _options;
    int _selected_index;
    int _first_visible_index;
    int _max_visible_items;
    bool _is_open;

public:
    // kosntr
    SelectWidget(int x, int y, int w, int h, std::vector<std::string> options, int max_visible);

    // rajz
    void draw() const override;

    // eger + billent. esemenyek
    void handle_event(const genv::event& ev) override;

    // szoveg
    std::string get_string_value() const override;
};

#endif //ITK_GRAPHICSLIB_SELECTWIDGET_H