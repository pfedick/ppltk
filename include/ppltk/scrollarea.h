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

#ifndef _PPLTK_SCROLLAREA_H
#define _PPLTK_SCROLLAREA_H

#include <ppltk.h>

namespace ppltk
{

/**
 * @brief ScrollArea analog zu Qt's QScrollArea.
 *
 * Stellt ein Inhalts-Widget dar und blended vertikal und/oder horizontal
 * Scrollbars ein, wenn der Inhalt groesser als der Viewport ist.
 *
 * Ownership: Die ScrollArea besitzt die beiden Scrollbars (sie sind
 * Childs und werden vom Basis-Destruktor geloescht). Den Content besitzt
 * sie NICHT: er wird per addChild() eingehaengt (noetig fuer Clipping und
 * Mouse-Treffer), beim Loeschen der ScrollArea aber nur ausgelaenkt
 * (removeChild), nicht geloescht.
 */
class ScrollArea : public Frame
{
private:
    Widget* myContent;
    Scrollbar* vscroll;
    Scrollbar* hscroll;
    bool myContentHadOwnDrawbuffer;
    mutable pplib::grafix::Size mySizeHint;
    mutable bool mySizeHintValid;

    void detachContent();
    void updateScrollbars();
    void updateContentPos();
    void scrollVerticalTo(int position);
    void scrollHorizontalTo(int position);
    void scrollVertical(int delta);
    void scrollHorizontal(int delta);

public:
    ScrollArea(int x, int y, int width, int height);
    ~ScrollArea();

    void setContent(Widget* widget);
    Widget* content() const;

    pplib::grafix::Size sizeHint() const override;
    pplib::grafix::Size minimumSizeHint() const override;

    void resizeEvent(ppltk::ResizeEvent* event) override;
    void childResizedEvent(ppltk::ResizeEvent* event) override;
    void valueChangedEvent(ppltk::Event* event, int value) override;
    void mouseWheelEvent(ppltk::MouseEvent* event) override;
    void keyDownEvent(ppltk::KeyEvent* event) override;

    pplib::String widgetType() const override;
};

} // namespace ppltk

#endif // _PPLTK_SCROLLAREA_H