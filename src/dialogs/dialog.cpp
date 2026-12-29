#include "ppltk.h"
#include "ppltk/dialog.h"

namespace ppltk
{

Dialog::Dialog(ppltk::Window* parent, int width, int height, int buttons)
    : ppltk::Widget()
{
    setUseOwnDrawbuffer(true);
    setTopmost(true);
    const ppltk::WidgetStyle& style = ppltk::GetWidgetStyle();
    ppltk::WindowManager* wm = ppltk::GetWindowManager();
    setWindowIcon(wm->Toolbar.getDrawable(21));
    myBackground = style.windowBackgroundColor * 1.4f;
    myBackground.setAlpha(240);
    if (parent) {
        create((parent->width() - width) / 2, (parent->height() - height) / 2, width, height);
    } else {
        create(0, 0, width, height);
    }

    ok_button = NULL;
    copy_button = NULL;
    paste_button = NULL;
    test_button = NULL;
    reset_button = NULL;
    close_button = NULL;
    int x = width - 2 - 16;
    int y = height - 40;

    close_button = new ppltk::Button(width - 31, 3, 29, 29, "");
    close_button->setIcon(wm->ButtonSymbols.getDrawable(0));
    close_button->setEventHandler(this);
    ppltk::Widget::addChild(close_button);

    int client_offset_y2 = 8;
    if (buttons & Buttons::OK) {
        ok_button = new ppltk::Button((width - 80) / 2, y, 80, 30, "OK");
        ok_button->setIcon(wm->Toolbar.getDrawable(24));
        ok_button->setEventHandler(this);
        ppltk::Widget::addChild(ok_button);
        client_offset_y2 = 40 + 8;
    }
    if (buttons & Buttons::Paste) {
        paste_button = new ppltk::Button(x - 32, y, 32, 32, "");
        paste_button->setIcon(wm->Toolbar.getDrawable(38));
        paste_button->setEventHandler(this);
        ppltk::Widget::addChild(paste_button);
        x -= 32;
        client_offset_y2 = 40 + 8;
    }

    if (buttons & Buttons::Copy) {
        copy_button = new ppltk::Button(x - 32, y, 32, 32, "");
        copy_button->setIcon(wm->Toolbar.getDrawable(37));
        copy_button->setEventHandler(this);
        ppltk::Widget::addChild(copy_button);
        x -= 32;
        client_offset_y2 = 40 + 8;
    }

    x = 18;
    if (buttons & Buttons::Reset) {
        reset_button = new ppltk::Button(x, y, 80, 32, "Reset");
        reset_button->setIcon(wm->Toolbar.getDrawable(34));
        reset_button->setEventHandler(this);
        ppltk::Widget::addChild(reset_button);
        x += 82;
        client_offset_y2 = 40 + 8;
    }
    if (buttons & Buttons::Test) {
        test_button = new ppltk::Button(x, y, 60, 32, "Test");
        test_button->setIcon(wm->Toolbar.getDrawable(63));
        test_button->setEventHandler(this);
        ppltk::Widget::addChild(test_button);
        x += 62;
        client_offset_y2 = 40 + 8;
    }

    client_frame = new ppltk::Frame(8, 40, this->width() - 16, this->height() - 40 - client_offset_y2, ppltk::Frame::BorderStyle::NoBorder);
    client_frame->setBackgroundColor(myBackground);
    ppltk::Widget::addChild(client_frame);

    this->setModal(true);
    drag_started = false;
    drag_offset = 0;
}

Dialog::Dialog(int width, int height, int buttons)
    : Dialog(NULL, width, height, buttons)
{
}

Dialog::~Dialog()
{
    if (drag_started) {
        drag_started = false;
        ppltk::GetWindowManager()->releaseMouse(this);
    }
}

void Dialog::addChild(Widget* w)
{
    client_frame->addChild(w);
}

void Dialog::removeChild(Widget* w)
{
    client_frame->removeChild(w);
}

void Dialog::destroyChilds()
{
    client_frame->destroyChilds();
}

pplib::grafix::Rect Dialog::clientRect() const
{
    return client_frame->clientRect();
}

pplib::grafix::Size Dialog::clientSize() const
{
    return client_frame->clientSize();
}

void Dialog::setLayout(Layout* layout)
{
    client_frame->setLayout(layout);
}

Layout* Dialog::layout() const
{
    return client_frame->layout();
}

void Dialog::invalidateLayout()
{
    client_frame->invalidateLayout();
}

void Dialog::recalculateLayout()
{
    client_frame->recalculateLayout();
}

const pplib::String& Dialog::windowTitle() const
{
    return WindowTitle;
}

void Dialog::setWindowTitle(const pplib::String& title)
{
    WindowTitle = title;
    needsRedraw();
}
const pplib::grafix::Drawable& Dialog::windowIcon() const
{
    return WindowIcon;
}

void Dialog::setWindowIcon(const pplib::grafix::Drawable& icon)
{
    WindowIcon = icon;
    needsRedraw();
}

const pplib::grafix::Color& Dialog::backgroundColor() const
{
    return myBackground;
}

void Dialog::setBackgroundColor(const pplib::grafix::Color& c)
{
    myBackground = c;
    client_frame->setBackgroundColor(myBackground);
    needsRedraw();
}

void Dialog::paint(pplib::grafix::Drawable& draw)
{
    const ppltk::WidgetStyle& style = ppltk::GetWidgetStyle();
    pplib::grafix::Color white(255, 255, 255, 255);
    pplib::grafix::Color shadow = style.buttonBackgroundColor * 0.4f;
    pplib::grafix::Color black = pplib::grafix::Color(0, 0, 0, 255);
    pplib::grafix::Color titlebg = style.buttonBackgroundColor * 1.2f;
    titlebg.setAlpha(240);
    draw.cls(myBackground);
    draw.drawRect(0, 0, draw.width(), draw.height(), black);
    draw.line(1, 1, draw.width() - 1, 1, white);
    draw.line(1, 1, 1, draw.height() - 1, white);
    draw.line(2, draw.height() - 1, draw.width() - 1, draw.height() - 1, shadow);
    draw.line(draw.width() - 1, 2, draw.width() - 1, draw.height() - 1, shadow);
    draw.fillRect(2, 2, draw.width() - 2, 33, titlebg);
    pplib::grafix::Font myFont = style.buttonFont;
    myFont.setColor(style.labelFontColor);
    myFont.setOrientation(pplib::grafix::Font::TOP);

    int x = 8;
    if (!WindowIcon.isEmpty()) {
        draw.bltAlpha(WindowIcon, 8, 3 + ((30 - WindowIcon.height()) >> 1));
        x += WindowIcon.width() + 4;
    }

    pplib::grafix::Size s = myFont.measure(pplib::WideString(WindowTitle));
    draw.print(myFont, x, 3 + ((30 - s.height) >> 1), WindowTitle);
}

void Dialog::mouseDownEvent(ppltk::MouseEvent* event)
{
    ppltk::Widget* widget = event->widget();
    if (ok_button && widget == ok_button) {
        this->deleteLater();
        return;
    } else if (copy_button && widget == copy_button)
        dialogButtonEvent(Buttons::Copy);
    else if (paste_button && widget == paste_button)
        dialogButtonEvent(Buttons::Paste);
    else if (reset_button && widget == reset_button)
        dialogButtonEvent(Buttons::Reset);
    else if (test_button && widget == test_button)
        dialogButtonEvent(Buttons::Test);
    else if (widget == this && event->p.y < 40) {
        drag_started = true;
        drag_start_pos = event->p;
        ppltk::GetWindowManager()->grabMouse(this);
    }
}

void Dialog::mouseClickEvent(ppltk::MouseEvent* event)
{
    ppltk::Widget* widget = event->widget();
    if ((ok_button && widget == ok_button) || (close_button && widget == close_button && ok_button != NULL)) {
        this->deleteLater();
        return;
    } else if (close_button && widget == close_button) {
        ppltk::Event ev(ppltk::Event::Type::Close);
        ev.setWidget(this);
        closeEvent(&ev);
    }
}

void Dialog::mouseUpEvent(ppltk::MouseEvent* event)
{
    if (drag_started) {
        drag_started = false;
        ppltk::GetWindowManager()->releaseMouse(this);
    }
}

void Dialog::lostFocusEvent(ppltk::FocusEvent* event)
{
    if (drag_started) {
        drag_started = false;
        ppltk::GetWindowManager()->releaseMouse(this);
    }
}

void Dialog::mouseMoveEvent(ppltk::MouseEvent* event)
{
    if (event->buttonMask & ppltk::MouseEvent::MouseButton::Left) {
        if (drag_started) {
            pplib::grafix::Point delta = event->p - drag_start_pos;
            drag_start_pos = event->p - delta;
            pplib::grafix::Point newpos = this->pos() + delta;
            this->setPos(newpos);
        }
    }
}

void Dialog::dialogButtonEvent(Dialog::Buttons button)
{
}

} // namespace ppltk
