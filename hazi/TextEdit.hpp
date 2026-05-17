#ifndef TEXTEDIT_HPP
#define TEXTEDIT_HPP

#include "Widgets.hpp"


class TextEdit : public Widget
{
protected:
    std::string _text;
    int _cursor_pos = 0;
public:
    TextEdit(Application *,int,int,int,int,std::string);
    virtual void draw() override;
    virtual void handle(genv::event) override;
    std::string value() const;
};

#endif // TEXTEDIT_HPP
