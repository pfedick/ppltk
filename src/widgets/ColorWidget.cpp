#include "ppltk.h"
#include "ppltk/dialog.h"

namespace ppltk
{

using namespace pplib;
using namespace pplib::grafix;

ColorWidget::ColorWidget(int x, int y, int width, int height)
    : Frame(x, y, width, height, Frame::NoBorder)
{
    setName("ColorWidget");
    myColor = Color(0, 0, 0, 255);
    colorDialog = NULL;
}

ColorWidget::~ColorWidget()
{
    // Der Dialog ist ein Kind des Fensters, nicht des Widgets.
    // Beim Zerstoeren des Widgets muss er entfernt werden, damit
    // sein Eventhandler (wir selbst) nicht dangling wird.
    if (colorDialog) {
        Window* win = dynamic_cast<Window*>(colorDialog->getTopmostParent());
        if (win) win->removeChild(colorDialog);
        delete colorDialog;
        colorDialog = NULL;
    }
}

String ColorWidget::widgetType() const
{
    return String("ColorWidget");
}

void ColorWidget::setColor(const pplib::grafix::Color& color)
{
    myColor = color;
    needsRedraw();
}

pplib::grafix::Color ColorWidget::color() const
{
    return myColor;
}

void ColorWidget::paint(pplib::grafix::Drawable& draw)
{
    int w = width();
    int h = height();
    draw.fillRect(0, 0, w - 1, h - 1, myColor);
    // 3D-Rand analog LineInput (Inset): Schatten oben/links,
    // Licht unten/rechts
    const WidgetStyle& style = GetWidgetStyle();
    draw.line(0, 0, w - 1, 0, style.frameBorderColorShadow);
    draw.line(0, 0, 0, h - 1, style.frameBorderColorShadow);
    draw.line(0, h - 1, w - 1, h - 1, style.frameBorderColorLight);
    draw.line(w - 1, 0, w - 1, h - 1, style.frameBorderColorLight);
}

pplib::grafix::Size ColorWidget::sizeHint() const
{
    return Size(40, 24);
}

pplib::grafix::Size ColorWidget::minimumSizeHint() const
{
    return Size(16, 12);
}

void ColorWidget::openColorDialog()
{
    Window* win = dynamic_cast<Window*>(getTopmostParent());
    if (!win) return;

    if (!colorDialog) {
        colorDialog = new ColorDialog(win, 560, 560);
        colorDialog->setEventHandler(this);
        win->addChild(colorDialog);
    }
    colorDialog->setColor(myColor);
    win->toTop(colorDialog);
}

void ColorWidget::mouseDownEvent(ppltk::MouseEvent* event)
{
    openColorDialog();
    // Event an einen registrierten Handler weiterreichen
    EventHandler::mouseDownEvent(event);
}

void ColorWidget::closeEvent(ppltk::Event* event)
{
    if (colorDialog && event->widget() == colorDialog) {
        if (colorDialog->state() == ColorDialog::DialogState::OK) {
            pplib::grafix::Color color = colorDialog->selectedColor();
            if (color != myColor) {
                setColor(color);
                ppltk::Event ev(ppltk::Event::ValueChanged);
                ev.setWidget(this);
                EventHandler::valueChangedEvent(&ev);
            }
        }
        colorDialog->deleteLater();
        colorDialog = NULL;
        event->accept();
        return;
    }
    // Andere Close-Events (z.B. Fenster) an den eigenen Handler weiterreichen
    EventHandler::closeEvent(event);
}

} // namespace ppltk