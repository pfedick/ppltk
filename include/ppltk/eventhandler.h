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
 * ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER AND CONTRIBUTORS BE
 * LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
 * CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
 * SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
 * INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN
 * CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
 * ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF
 * THE POSSIBILITY OF SUCH DAMAGE.
 *******************************************************************************/

#ifndef _PPLTK_EVENTHANDLER_H
#define _PPLTK_EVENTHANDLER_H

#include <ppltk/events.h>

namespace ppltk
{

class EventHandler
{
private:
    EventHandler* handler;

public:
    EventHandler();
    virtual ~EventHandler();
    void setEventHandler(EventHandler* handler);

    virtual void closeEvent(Event* event);
    virtual void quitEvent(Event* event);
    virtual void resizeEvent(ResizeEvent* event);

    virtual void mouseMoveEvent(MouseEvent* event);
    virtual void mouseDownEvent(MouseEvent* event);
    virtual void mouseUpEvent(MouseEvent* event);
    virtual void mouseDblClickEvent(MouseEvent* event);
    virtual void mouseClickEvent(MouseEvent* event);
    virtual void mouseEnterEvent(MouseEvent* event);
    virtual void mouseLeaveEvent(MouseEvent* event);
    virtual void mouseWheelEvent(MouseEvent* event);
    virtual void geometryChangedEvent(Event* event);

    virtual void gotFocusEvent(FocusEvent* event);
    virtual void lostFocusEvent(FocusEvent* event);

    virtual void keyDownEvent(KeyEvent* event);
    virtual void keyUpEvent(KeyEvent* event);
    virtual void textInputEvent(TextInputEvent* event);

    virtual void timerEvent(Event* event);

    virtual void valueChangedEvent(Event* event);
    virtual void valueChangedEvent(Event* event, int value);
    virtual void valueChangedEvent(Event* event, double value);
    virtual void valueChangedEvent(Event* event, int64_t value);
    virtual void toggledEvent(Event* event, bool checked);
    virtual void textChangedEvent(Event* event, const pplib::String& text);
    virtual void selectionChangedEvent(Event* event);
    virtual void currentChanged(Event* event, int index);

    virtual void gameControllerAxisMotionEvent(GameControllerAxisEvent* event);
    virtual void gameControllerButtonDownEvent(GameControllerButtonEvent* event);
    virtual void gameControllerButtonUpEvent(GameControllerButtonEvent* event);
    virtual void gameControllerDeviceAdded(GameControllerEvent* event);
    virtual void gameControllerDeviceRemoved(GameControllerEvent* event);

    virtual void dropEvent(DropEvent* event);
};
} // namespace ppltk

#endif // _PPLTK_EVENTS_H