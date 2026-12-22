/*******************************************************************************
 * This file is part of "Patrick's Programming Library Toolkit", ppltk.
 * Web: https://github.com/pfedick/ppltk
 *
 *******************************************************************************
 * Copyright (c) 2026, Patrick Fedick <patrick@pfp.de>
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
 * ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE
 * LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
 * CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
 * SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
 * INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN
 * CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
 * ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF
 * THE POSSIBILITY OF SUCH DAMAGE.
 *******************************************************************************/

#include "ppltk/scrollarea.h"

namespace ppltk
{

using namespace pplib;
using namespace pplib::grafix;

// Geometrie: Scrollbar-Staerke, Abstand zum Eckquadrat und Scroll-Schrittweiten
static const int SB_THICKNESS = 19;
static const int SB_SPACING = 3;
static const int KB_LINE = 16;      // Zeile fuer Pfeiltasten (Pixel)
static const int KB_WHEEL = 48;     // Schrittweite fuer Mausrad

ScrollArea::ScrollArea(int x, int y, int width, int height)
    : Frame(x, y, width, height)
{
    setName("ScrollArea");
    // 1px Innenabstand, damit der Content die Rahmenlinie des Frame nicht
    // uebermalt (drawRect liegt auf dem letzten Pixel der Flaeche)
    setClientOffset(1, 1, 1, 1);
    setFocusPolicy(StrongFocus);

    myContent = NULL;
    vscroll = new Scrollbar(width - SB_THICKNESS, 0, SB_THICKNESS, height, Scrollbar::Vertical);
    hscroll = new Scrollbar(0, height - SB_THICKNESS, width, SB_THICKNESS, Scrollbar::Horizontal);
    vscroll->setEventHandler(this);
    hscroll->setEventHandler(this);
    vscroll->setVisible(false);
    hscroll->setVisible(false);
    addChild(vscroll);
    addChild(hscroll);
}

ScrollArea::~ScrollArea()
{
    // Den Content nicht loeschen, nur auslinken (Observer-Pointer);
    // die Scrollbars sind Childs und werden vom Basis-Destruktor geloescht.
    if (myContent != NULL) {
        removeChild(myContent);
        myContent = NULL;
    }
}

pplib::String ScrollArea::widgetType() const
{
    return pplib::String("ScrollArea");
}

void ScrollArea::setContent(Widget* widget)
{
    if (myContent == widget) return;
    if (myContent != NULL) {
        removeChild(myContent);
    }
    myContent = widget;
    if (myContent != NULL) {
        addChild(myContent);
        // Scrollbars muessen NACH dem Content in der Child-Liste stehen:
        // gezeichnet wird in Listenreihenfolge (Content sonst uebermalt
        // die Scrollbars), der Mouse-Hittest iteriert rueckwaerts.
        removeChild(vscroll);
        addChild(vscroll);
        removeChild(hscroll);
        addChild(hscroll);
    }
    updateScrollbars();
    needsRedraw();
}

Widget* ScrollArea::content() const
{
    return myContent;
}

void ScrollArea::updateContentPos()
{
    if (myContent == NULL) return;
    int dx = 0;
    int dy = 0;
    if (vscroll->isVisible()) dy = -vscroll->position();
    if (hscroll->isVisible()) dx = -hscroll->position();
    myContent->setPos(dx, dy);
    myContent->needsRedraw();
}

void ScrollArea::updateScrollbars()
{
    const Size cs = clientSize();

    // Fixpunkt fuer die Sichtbarkeit: Eine Scrollbar verkleinert den
    // Viewport der anderen, was ihre Sichtbarkeit wieder aendern kann.
    bool v = false;
    bool h = false;
    if (myContent != NULL) {
        const int cw = myContent->width();
        const int ch = myContent->height();
        for (int i = 0; i < 3; i++) {
            const bool nv = ch > cs.height - (h ? SB_THICKNESS + SB_SPACING : 0);
            const bool nh = cw > cs.width - (v ? SB_THICKNESS + SB_SPACING : 0);
            if (nv == v && nh == h) break;
            v = nv;
            h = nh;
        }
    }

    int vph = cs.height - (h ? SB_THICKNESS + SB_SPACING : 0);
    int vpw = cs.width - (v ? SB_THICKNESS + SB_SPACING : 0);
    if (vph < 0) vph = 0;
    if (vpw < 0) vpw = 0;

    // Achtung: Scrollbar::setSize() shadowt Widget::setSize(int,int);
    // Geometrie daher ueber setWidth()/setHeight().
    if (v) {
        vscroll->setPos(cs.width - SB_THICKNESS, 0);
        vscroll->setWidth(SB_THICKNESS);
        vscroll->setHeight(vph);
        vscroll->setVisible(true);
        vscroll->setSize(myContent->height());
        vscroll->setVisibleItems(vph);
    } else {
        // Unsichtbar: parken, damit weder gemalt noch gemoust wird
        vscroll->setPos(cs.width + SB_THICKNESS, 0);
        vscroll->setVisible(false);
    }

    if (h) {
        hscroll->setPos(0, cs.height - SB_THICKNESS);
        hscroll->setWidth(vpw);
        hscroll->setHeight(SB_THICKNESS);
        hscroll->setVisible(true);
        hscroll->setSize(myContent->width());
        hscroll->setVisibleItems(vpw);
    } else {
        hscroll->setPos(0, cs.height + SB_THICKNESS);
        hscroll->setVisible(false);
    }

    updateContentPos();
    needsRedraw();
}

void ScrollArea::scrollVerticalTo(int position)
{
    const int maxpos = vscroll->size() - vscroll->visibleItems();
    if (position < 0) position = 0;
    if (position > maxpos) position = maxpos;
    vscroll->setPosition(position);
    updateContentPos();
    needsRedraw();
}

void ScrollArea::scrollHorizontalTo(int position)
{
    const int maxpos = hscroll->size() - hscroll->visibleItems();
    if (position < 0) position = 0;
    if (position > maxpos) position = maxpos;
    hscroll->setPosition(position);
    updateContentPos();
    needsRedraw();
}

void ScrollArea::scrollVertical(int delta)
{
    scrollVerticalTo(vscroll->position() + delta);
}

void ScrollArea::scrollHorizontal(int delta)
{
    scrollHorizontalTo(hscroll->position() + delta);
}

void ScrollArea::resizeEvent(ppltk::ResizeEvent* event)
{
    updateScrollbars();
}

void ScrollArea::valueChangedEvent(ppltk::Event* event, int value)
{
    // valueChanged einer Scrollbar: Content neu positionieren
    if (event->widget() == vscroll || event->widget() == hscroll) {
        updateContentPos();
        needsRedraw();
        return;
    }
    Frame::valueChangedEvent(event, value);
}

void ScrollArea::mouseWheelEvent(ppltk::MouseEvent* event)
{
    // Horizontal nur mit Shift (siehe DESIGN.md), vertikale Achse immer.
    if (event->wheel.x != 0 && hscroll->isVisible() &&
        (event->keyModifier & KeyEvent::KEYMOD_SHIFT)) {
        const int d = (event->wheel.x < 0) ? KB_WHEEL : -KB_WHEEL;
        scrollHorizontal(d);
        return;
    }
    if (event->wheel.y != 0 && vscroll->isVisible()) {
        const int d = (event->wheel.y < 0) ? KB_WHEEL : -KB_WHEEL;
        scrollVertical(d);
    }
}

void ScrollArea::keyDownEvent(ppltk::KeyEvent* event)
{
    const int page_v = vscroll->visibleItems() - KB_LINE;

    switch (event->key) {
    case KeyEvent::KEY_UP:
        if (vscroll->isVisible()) scrollVertical(-KB_LINE);
        return;
    case KeyEvent::KEY_DOWN:
        if (vscroll->isVisible()) scrollVertical(KB_LINE);
        return;
    case KeyEvent::KEY_LEFT:
        if (hscroll->isVisible()) scrollHorizontal(-KB_LINE);
        return;
    case KeyEvent::KEY_RIGHT:
        if (hscroll->isVisible()) scrollHorizontal(KB_LINE);
        return;
    case KeyEvent::KEY_PAGEUP:
        if (vscroll->isVisible()) scrollVertical(-(page_v > 0 ? page_v : KB_LINE));
        return;
    case KeyEvent::KEY_PAGEDOWN:
        if (vscroll->isVisible()) scrollVertical(page_v > 0 ? page_v : KB_LINE);
        return;
    case KeyEvent::KEY_HOME:
        // Beide Achsen, wie bei Qt (Horizontale/Vertikale scrollbar
        // reagieren unabhaengig voneinander)
        if (vscroll->isVisible()) scrollVerticalTo(0);
        if (hscroll->isVisible()) scrollHorizontalTo(0);
        return;
    case KeyEvent::KEY_END:
        if (vscroll->isVisible()) scrollVerticalTo(vscroll->size());
        if (hscroll->isVisible()) scrollHorizontalTo(hscroll->size());
        return;
    default:
        break;
    }
    Frame::keyDownEvent(event);
}

pplib::grafix::Size ScrollArea::sizeHint() const
{
    // Ohne Layout gilt: Der Inhalt bestimmt die bevorzugte Groesse
    // (plus Platz fuer die Scrollbars).
    if (myContent != NULL) {
        return Size(myContent->width(), myContent->height());
    }
    return Frame::sizeHint();
}

pplib::grafix::Size ScrollArea::minimumSizeHint() const
{
    return Size(4 * (SB_THICKNESS + SB_SPACING), 4 * (SB_THICKNESS + SB_SPACING));
}

} // namespace ppltk