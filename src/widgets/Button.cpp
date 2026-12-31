/*******************************************************************************
 * This file is part of "Patrick's Programming Library Toolkit", ppltk.
 * Web: https://github.com/pfedick/ppltk
 *
 *******************************************************************************
 * Copyright (c) 2024, Patrick Fedick <patrick@pfp.de>
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are met:
 *
 * 1. Redistributions of source code must retain the above copyright notice,
 *    this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright notice,
 *    this list of conditions and the following disclaimer in the documentation
 *    and/or other materials provided with the distribution.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDER AND CONTRIBUTORS "AS IS"
 * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
 * ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER AND CONTRIBUTORS BE
 * LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
 * CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
 * SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
 * INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN
 * CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
 * ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF
 * THE POSSIBILITY OF SUCH DAMAGE.
 *******************************************************************************/

#include "ppltk.h"

namespace ppltk
{

using namespace pplib;
using namespace pplib::grafix;

Button::Button(const String& text, const Drawable& icon)
{
    setName("Button");
    setFocusPolicy(StrongFocus);
    const WidgetStyle& style = GetWidgetStyle();
    background = style.buttonBackgroundColor;
    foreground = style.buttonFontColor;
    myFont = style.buttonFont;
    setClientOffset(3, 3, 3, 3);
    isDown = false;
    is_checkable = false;
    is_checked = false;
    Text = text;
    Icon = icon;
}

Button::Button(int x, int y, int width, int height, const String& text, const Drawable& icon)
{
    setName("Button");
    setFocusPolicy(StrongFocus);
    const WidgetStyle& style = GetWidgetStyle();
    background = style.buttonBackgroundColor;
    foreground = style.buttonFontColor;
    myFont = style.buttonFont;
    create(x, y, width, height);
    setClientOffset(3, 3, 3, 3);
    isDown = false;
    Text = text;
    Icon = icon;
    is_checkable = false;
    is_checked = false;
}

Button::~Button()
{
}

const String& Button::text() const
{
    return Text;
}

void Button::setText(const String& text)
{
    Text = text;
    needsRedraw();
    geometryChanged();
}

const Drawable& Button::icon() const
{
    return Icon;
}

void Button::setIcon(const Drawable& icon)
{
    Icon = icon;
    needsRedraw();
    geometryChanged();
}

int Button::style() const
{
    return 0;
}

bool Button::isCheckable() const
{
    return is_checkable;
}

void Button::setCheckable(bool flag)
{
    is_checkable = flag;
}

bool Button::isChecked() const
{
    return is_checked;
}

void Button::setChecked(bool flag)
{
    if (is_checked == flag && (!is_checkable || isDown == flag)) return;
    is_checked = flag;
    if (is_checkable) {
        isDown = flag;
    }
    needsRedraw();
}

const Color& Button::color() const
{
    return foreground;
}

void Button::setColor(const Color& c)
{
    foreground = c;
    needsRedraw();
}

const Color& Button::backgroundColor() const
{
    return background;
}

void Button::setBackgroundColor(const Color& c)
{
    background = c;
    needsRedraw();
}

const Font& Button::font() const
{
    return myFont;
}

void Button::setFont(const Font& font)
{
    myFont = font;
    needsRedraw();
    geometryChanged();
}

String Button::widgetType() const
{
    return "Button";
}

void Button::mouseDownEvent(MouseEvent* event)
{
    //pplib::PrintDebug("Button::mouseDownEvent\n");
    if (is_checkable) {
        is_checked = !is_checked;
        ppltk::Event ev(ppltk::Event::Toggled);
        ev.setWidget(this);
        toggledEvent(&ev, is_checked);
    }
    isDown = true;
    needsRedraw();
    EventHandler::mouseDownEvent(event);
}

void Button::mouseUpEvent(MouseEvent* event)
{
    //pplib::PrintDebug("Button::mouseUpEvent\n");
    if (is_checkable) {
        isDown = is_checked;
    } else {
        isDown = false;
    }
    needsRedraw();
    EventHandler::mouseUpEvent(event);
}

void Button::mouseLeaveEvent(MouseEvent* event)
{
    if (!is_checkable) {
        if (isDown) {
            isDown = false;
            needsRedraw();
        }
    }
    EventHandler::mouseLeaveEvent(event);
}

pplib::grafix::Size Button::sizeHint() const
{
    pplib::grafix::Size s(6, 6);
    pplib::grafix::Size is = Icon.size();
    pplib::grafix::Size ts = myFont.measure(WideString(Text));
    //s.width += is.width;
    //s.width += ts.width;
    int h = 0;
    if (is.width > 0) {
        s.width += 8 + is.width;
        h = 2 + is.height;
    }
    if (ts.width > 0) {
        s.width += 4 + ts.width;
        if (h < 2 + ts.height) h = 2 + ts.height;
    }
    s.height += h;
    return s;
}

pplib::grafix::Size Button::minimumSizeHint() const
{
    return sizeHint();
}

/*
Size Button::contentSize() const
{
	Size s;
	s=myFont.measure(Text);
	if (Icon.isEmpty() == false) {
		s.width+=4 + Icon.width();
		int h=2 + Icon.height();
		if (s.height < h) s.height=h;
	}
	s.width+=6;
	return s;
}
*/

void Button::paint(Drawable& draw)
{
    //pplib::PrintDebug("Button::paint, isdown:%d\n", (int)isDown);
    Color light = background * 1.8f;
    Color shadow = background * 0.4f;
    Color shade1 = background * 1.05f;
    Color shade2 = background * 0.95f;
    Color shade3 = background * 0.90f;
    Color shade4 = background * 0.85f;

    int w = width() - 1;
    int h = height() - 1;
    // draw.cls(background);

    if (isDown) {
        shade1 = background * 1.00f;
        shade2 = background * 0.90f;
        shade3 = background * 0.85f;
        shade4 = background * 0.80f;
    }

    Rect r1 = draw.rect();
    Rect r2 = draw.rect();
    int half_h = r1.height() / 2;
    if (isDown) half_h++;
    r1.setHeight(half_h);
    r2.setCoords(r2.left(), r1.bottom(), r2.right(), r2.bottom());

    draw.colorGradient(r1, shade1, shade2, 1);
    draw.colorGradient(r2, shade3, shade4, 1);

    int x = 0;
    int y = 0;
    if (isDown) {
        draw.line(0, 0, w, 0, shadow);
        draw.line(0, 0, 0, h, shadow);
        draw.line(0, h, w, h, light);
        draw.line(w, 0, w, h, light);
        x++;
        y++;
    } else {
        draw.line(0, 0, w, 0, light);
        draw.line(0, 0, 0, h, light);
        draw.line(0, h, w, h, shadow);
        draw.line(w, 0, w, h, shadow);
    }
    Drawable d = clientDrawable(draw);
    if (Icon.isEmpty() == false) {
        // width()/height() liefern uint32_t: subtraction in int, sonst Underflow
        // bei Icon größer als die Client-Fläche (Coordinates würden riesig und der Blit verworfen)
        int icon_x = x + 2;
        if (Text.isEmpty()) icon_x = (static_cast<int>(d.width()) - static_cast<int>(Icon.width())) / 2;
        int icon_y = y + (static_cast<int>(d.height()) - static_cast<int>(Icon.height())) / 2;

        if (this->isEnabled())
            d.bltAlpha(Icon, icon_x, icon_y);
        else
            d.bltBlend(Icon, 0.5f, icon_x, icon_y);
        x += 6 + static_cast<int>(Icon.width());
    }
    if (Text.notEmpty()) {
        if (this->isEnabled())
            myFont.setColor(foreground);
        else
            myFont.setColor(Color::getBlendedf(background, foreground, 0.5f));
        myFont.setOrientation(Font::TOP);

        Size s = myFont.measure(WideString(Text));
        d.print(myFont, x, y + ((d.height() - s.height) >> 1), Text);
    }
    if (hasFocus()) {
        const WidgetStyle& style = GetWidgetStyle();
        draw.drawRect(0, 0, w, h, style.focusBorderColor);
    }
}

void Button::keyDownEvent(KeyEvent* event)
{
    if (event->key == KeyEvent::KEY_RETURN || event->key == KeyEvent::KEY_NUMPAD_ENTER || event->key == KeyEvent::KEY_SPACE) {
        if (is_checkable) {
            is_checked = !is_checked;
            isDown = is_checked;
            ppltk::Event ev(ppltk::Event::Toggled);
            ev.setWidget(this);
            toggledEvent(&ev, is_checked);
        }
        needsRedraw();
        ppltk::MouseEvent mev;
        mev.setType(Event::MouseUp);
        mev.setWidget(this);
        mev.button = MouseState::Left;
        mouseClickEvent(&mev);
        event->accept();
        return;
    }
    EventHandler::keyDownEvent(event);
}

} // namespace ppltk
