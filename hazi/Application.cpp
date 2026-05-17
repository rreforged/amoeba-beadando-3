#include "Application.hpp"
#include "graphics.hpp"

using namespace genv;

Application::Application()
{
}

void Application::event_loop()
{
    // ablakmegynitasa
    gout.open(800, 600);

    event ev;
    int focus = -1;
    while(gin >> ev && ev.keycode!=key_escape) {

        if (ev.type == ev_mouse && ev.button==btn_left) {
            for (size_t i=0;i<_widgets.size();i++) {
                if (_widgets[i]->is_selected(ev.pos_x, ev.pos_y)) {
                    focus = i;
                }
            }
        }

        if (ev.type==ev_key)
        {
            if (ev.keycode == key_enter)
            {
                action("enter");
            }
            if (ev.keycode == key_space)
            {
                action("space");
            }
        }

        if (focus!=-1) {
            _widgets[focus]->handle(ev);
        }

        // kep torles
        gout << move_to(0, 0) << color(0, 0, 0) << box(800, 600);

        for (Widget * w : _widgets) {
            w->draw();
        }
        gout << refresh;
    }
}

void Application::register_widget(Widget *w)
{
    _widgets.push_back(w);
}

Application::~Application()
{
}