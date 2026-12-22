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
#include <pplib/core/functions.h>

namespace ppltk
{

using namespace pplib;
using namespace pplib::grafix;

Scrollbar::Scrollbar(int x, int y, int width, int height, Orientation_t orientation) // @suppress("Class members should be properly initialized")
    : ppltk::Widget()
{
    setName("Scrollbar");
    this->create(x, y, width, height);
    setClientOffset(0, 0, 0, 0);
    //pplib::grafix::Grafix *gfx=pplib::grafix::GetGrafix();
    myOrientation = orientation;
    up_button = new ppltk::Button(0, 0, width, 23);
    down_button = new ppltk::Button(0, height - 23, width, 23);
    up_button->setEventHandler(this);
    down_button->setEventHandler(this);
    addChild(up_button);
    addChild(down_button);
    layoutButtons();
    mySize = 0;
    pos = 0;
    myVisibleItems = 0;
    drag_started = false;
    drag_offset = 0;
}

// Plattiert die beiden Buttons entlang der Scroll-Achse:
// vertikal oben/unten (volle Breite), horizontal links/rechts (volle Hoehe)
void Scrollbar::layoutButtons()
{
    // Icon je nach Orientierung: vertikal 3 (hoch) / 4 (runter),
    // horizontal 5 (links) / 6 (rechts) — Blatt ButtonSymbols15.png
    ppltk::WindowManager* wm = ppltk::GetWindowManager();
    if (myOrientation == Vertical) {
        up_button->setIcon(wm->ButtonSymbols.getDrawable(3));
        down_button->setIcon(wm->ButtonSymbols.getDrawable(4));
    } else {
        up_button->setIcon(wm->ButtonSymbols.getDrawable(5));
        down_button->setIcon(wm->ButtonSymbols.getDrawable(6));
    }
    // Achtung: Scrollbar::size() liefert die Elementanzahl, nicht die Geometrie
    int w = width();
    int h = height();
    if (myOrientation == Vertical) {
        up_button->setPos(0, 0);
        up_button->setSize(w, 23);
        down_button->setPos(0, h - 23);
        down_button->setSize(w, 23);
    } else {
        up_button->setPos(0, 0);
        up_button->setSize(23, h);
        down_button->setPos(w - 23, 0);
        down_button->setSize(23, h);
    }
}

void Scrollbar::setOrientation(Orientation_t orientation)
{
    if (orientation != myOrientation) {
        myOrientation = orientation;
        layoutButtons();
        needsRedraw();
    }
}

Scrollbar::Orientation_t Scrollbar::orientation() const
{
    return myOrientation;
}

Scrollbar::~Scrollbar()
{
    if (drag_started) {
        drag_started = false;
        ppltk::GetWindowManager()->releaseMouse(this);
    }
}

pplib::String Scrollbar::widgetType() const
{
    return pplib::String("Scrollbar");
}

void Scrollbar::setSize(int size)
{
    if (size != this->mySize && size >= 0) {
        this->mySize = size;
        // Scrollbereich faengt bei size - myVisibleItems an
        int maxpos = size - myVisibleItems;
        if (maxpos < 0) maxpos = 0;
        if (pos > maxpos) pos = maxpos;
        needsRedraw();
    }
}

void Scrollbar::setPosition(int position)
{
    if (position != pos && position < mySize && position >= 0) {
        if (position > mySize - myVisibleItems) position = mySize - myVisibleItems;
        pos = position;
        needsRedraw();
    }
}

void Scrollbar::setVisibleItems(int items)
{
    if (items < 0) items = 0;
    myVisibleItems = items;
    // Scrollbereich faengt bei mySize - myVisibleItems an
    int maxpos = mySize - myVisibleItems;
    if (maxpos < 0) maxpos = 0;
    if (pos > maxpos) pos = maxpos;
    needsRedraw();
}

int Scrollbar::position() const
{
    return pos;
}

int Scrollbar::visibleItems() const
{
    return myVisibleItems;
}

int Scrollbar::size() const
{
    return mySize;
}

void Scrollbar::paint(pplib::grafix::Drawable& draw)
{
    const ppltk::WidgetStyle& style = ppltk::GetWidgetStyle();
    pplib::grafix::Color light = style.buttonBackgroundColor * 1.8f;
    pplib::grafix::Color shadow = style.buttonBackgroundColor * 0.4f;
    pplib::grafix::Color shade1 = style.buttonBackgroundColor * 1.05f;
    pplib::grafix::Color shade2 = style.buttonBackgroundColor * 0.85f;
    // Der Indikator-Track liegt zwischen den beiden Buttons; laengs der
    // Scroll-Achse (vertikal: unter dem oberen Button, horizontal: rechts
    // vom linken Button)
    bool vert = (myOrientation == Vertical);
    pplib::grafix::Drawable indicator;
    if (vert) {
        indicator = draw.getDrawable(0, 23, draw.width(), draw.height() - 24);
    } else {
        indicator = draw.getDrawable(23, 0, draw.width() - 24, draw.height());
    }
    int w = indicator.width();
    int h = indicator.height();
    // Tracklaenge in Scroll-Richtung
    int track = vert ? h : w;
    pplib::grafix::Rect r1 = indicator.rect();

    if (myVisibleItems > 0 && myVisibleItems < mySize) {
        float pxi = (float)track / (float)mySize;
        int visible = pxi * myVisibleItems;
        if (visible < 25) visible = 25;
        int unvisible = track - visible;
        int off1 = pos * unvisible / (mySize - myVisibleItems);
        int off2 = off1 + visible;
        if (off2 >= track - 1) off2 = track - 2;
        if (vert) {
            r1.setCoords(r1.left(), r1.top() + off1, r1.right() - 1, r1.top() + off2);
        } else {
            r1.setCoords(r1.left() + off1, r1.top(), r1.left() + off2, r1.bottom() - 1);
        }
    } else if (vert) {
        r1.setHeight(r1.height() - 2);
    } else {
        r1.setWidth(r1.width() - 2);
    }
    if (vert) {
        slider_pos.setRect(r1.left(), r1.top() + 23, r1.width(), r1.height());
    } else {
        slider_pos.setRect(r1.left() + 23, r1.top(), r1.width(), r1.height());
    }

    pplib::grafix::Color scrollarea = style.windowBackgroundColor * 1.2f;
    indicator.cls(scrollarea);
    indicator.colorGradient(r1, shade1, shade2, 1);
    indicator.line(0, r1.top(), w, r1.top(), light);
    indicator.line(0, r1.top(), 0, r1.bottom(), light);
    indicator.line(0, r1.bottom(), w, r1.bottom(), shadow);
    indicator.line(w, r1.top(), w, r1.bottom(), shadow);

    //ppltk::Widget::paint(draw);
    //draw.fillRect(0,y1,draw.width(),y2,style.frameBorderColorLight);
}

void Scrollbar::mouseDownEvent(ppltk::MouseEvent* event)
{
    //printf("Scrollbar::mouseDownEvent\n");
    if (event->widget() == up_button) {
        if (pos > 0) {
            int d = 1;
            if (event->button == MouseState::Right) {
                d = myVisibleItems - 1;
                if (d < 1) d = 1;
            }
            pos -= d;
            if (pos < 0) pos = 0;
            //pplib::PrintDebug("pos=%d\n",pos);
            needsRedraw();
            ppltk::Event ev(ppltk::Event::ValueChanged);
            ev.setWidget(this);
            valueChangedEvent(&ev, pos);
        }
        return;

    } else if (event->widget() == down_button) {
        if (pos < mySize - myVisibleItems) {
            int d = 1;
            if (event->button == MouseState::Right) {
                d = myVisibleItems - 1;
                if (d < 1) d = 1;
            }
            pos += d;
            if (pos >= mySize - myVisibleItems) pos = mySize - myVisibleItems;
            if (pos < 0) pos = 0;
            //pplib::PrintDebug("pos=%d\n",pos);
            needsRedraw();
            ppltk::Event ev(ppltk::Event::ValueChanged);
            ev.setWidget(this);
            valueChangedEvent(&ev, pos);
        }
        return;
    }
    if (event->buttonMask & ppltk::MouseEvent::MouseButton::Left) {
        // Koordinaten entlang der Scroll-Achse
        bool vert = (myOrientation == Vertical);
        int coord = vert ? event->p.y : event->p.x;
        int slider_start = vert ? slider_pos.top() : slider_pos.left();
        int slider_end = vert ? slider_pos.bottom() : slider_pos.right();
        if (event->p.inside(slider_pos)) {
            //pplib::PrintDebug("HorizontalSlider::mouseDownEvent: %d, %d\n", event->p.x, event->p.y);
            drag_started = true;
            drag_offset = coord - slider_start;
            drag_start_pos = event->p;
            ppltk::GetWindowManager()->grabMouse(this);
        } else if (coord < slider_start && pos > 0) {
            int d = myVisibleItems - 1;
            if (d < 1) d = 1;
            pos -= d;
            if (pos < 0) pos = 0;
            needsRedraw();
            ppltk::Event ev(ppltk::Event::ValueChanged);
            ev.setWidget(this);
            valueChangedEvent(&ev, pos);
        } else if (coord > slider_end && pos < mySize - myVisibleItems) {
            int d = myVisibleItems - 1;
            if (d < 1) d = 1;
            pos += d;
            if (pos >= mySize) pos = mySize - myVisibleItems;
            if (pos < 0) pos = 0;
            needsRedraw();
            ppltk::Event ev(ppltk::Event::ValueChanged);
            ev.setWidget(this);
            valueChangedEvent(&ev, pos);
        }
    }
}

void Scrollbar::lostFocusEvent(ppltk::FocusEvent* event)
{
    if (drag_started) {
        drag_started = false;
        ppltk::GetWindowManager()->releaseMouse(this);
    }
}

void Scrollbar::mouseUpEvent(ppltk::MouseEvent* event)
{
    if (drag_started) {
        drag_started = false;
        ppltk::GetWindowManager()->releaseMouse(this);
    }
}

void Scrollbar::mouseMoveEvent(ppltk::MouseEvent* event)
{
    if (event->buttonMask & ppltk::MouseEvent::MouseButton::Left) {
        if (drag_started) {
            bool vert = (myOrientation == Vertical);
            int axis_length = vert ? height() : width();
            int coord = vert ? event->p.y : event->p.x;
            int draw_range = axis_length - 46;
            int64_t v = (coord - drag_offset) * mySize / draw_range;
            if (v >= mySize - myVisibleItems) v = mySize - myVisibleItems;
            if (v < 0) v = 0;
            pos = v;
            needsRedraw();
            ppltk::Event ev(ppltk::Event::ValueChanged);
            ev.setWidget(this);
            valueChangedEvent(&ev, pos);
        }
    } else if (drag_started) {
        drag_started = false;
        ppltk::GetWindowManager()->releaseMouse(this);
    }
}

void Scrollbar::mouseWheelEvent(ppltk::MouseEvent* event)
{
    int d = 1;
    if (event->keyModifier & KeyEvent::KEYMOD_LEFTALT) { //TODO
        d = myVisibleItems - 1;
        if (d < 1) d = 1;
    }

    // Horizontal liest die Scroll-Richtung aus wheel.x, vertikal aus wheel.y
    int wheel_value = (myOrientation == Vertical) ? event->wheel.y : event->wheel.x;

    if (wheel_value < 0 && pos < mySize - 1) {
        pos += d;
        if (pos >= mySize - myVisibleItems) pos = mySize - myVisibleItems;
        if (pos < 0) pos = 0;
        needsRedraw();
        ppltk::Event ev(ppltk::Event::ValueChanged);
        ev.setWidget(this);
        valueChangedEvent(&ev, pos);
    } else if (wheel_value > 0 && pos > 0) {
        pos -= d;
        if (pos < 0) pos = 0;
        needsRedraw();
        ppltk::Event ev(ppltk::Event::ValueChanged);
        ev.setWidget(this);
        valueChangedEvent(&ev, pos);
    }
}

void Scrollbar::resizeEvent(ppltk::ResizeEvent* event)
{
    layoutButtons();
    //pplib::PrintDebug("Scrollbar::resizeEvent auf y=%d\n", clientSize().height - 23);
}

} // namespace ppltk
