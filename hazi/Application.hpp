#ifndef APPLICATION_HPP
#define APPLICATION_HPP
#include <vector>
#include "Widgets.hpp"
class Application
{
    public:
        Application();
        void event_loop();
        void register_widget(Widget*);
        virtual void action (std::string)=0;
        virtual ~Application();

    protected:
        std::vector<Widget *> _widgets;
};

#endif // APPLICATION_HPP
