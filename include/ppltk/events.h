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
#ifndef _PPLTK_EVENTS_H
#define _PPLTK_EVENTS_H

#include <pplib/types/string.h>
#include <pplib/types/widestring.h>
#include <pplib/grafix/point.h>

namespace ppltk
{
class Widget;

class Event
{
    friend class EventHandler;

public:
    enum Type
    {
        Unknown = 0,
        MouseEnter,
        MouseMove,
        MouseLeave,
        MouseDown,
        MouseUp,
        MouseDblClick,
        MouseWheel,
        KeyDown,
        KeyUp,
        Show,
        Close,
        Resize,
        Move,
        FocusIn,
        FocusOut,
        GeometryChanged,
        Quit,
        ValueChanged,
        Toggled,
        TextChanged,
        SelectionChanged,
        GameControllerAxisMotion,
        GameControllerButtonDown,
        GameControllerButtonUp,
        GameControllerDeviceAdded,
        GameControllerDeviceRemoved,
        CurrentChanged,
        DropFileEvent,
        DropTextEvent
    };

private:
    Type t;
    bool accepted;
    bool ignored;
    Widget* eventWidget;
    int custom_id;

public:
    Event();
    Event(Type t);
    virtual ~Event();

    Type type() const;
    void setType(Type t);
    void setCustomId(int id);
    void ignore();
    void accept();
    bool isIgnored() const;
    bool isAccepted() const;
    int customId() const;
    pplib::String name() const;
    Widget* widget() const;
    void setWidget(Widget* w);
};
class KeyEvent : public Event
{
public:
    enum keycode
    {
        KEY_UNKNOWN = 0,
        KEY_0 = 1,
        KEY_1 = 2,
        KEY_2 = 3,
        KEY_3 = 4,
        KEY_4 = 5,
        KEY_5 = 6,
        KEY_6 = 7,
        KEY_7 = 8,
        KEY_8 = 9,
        KEY_9 = 10,
        KEY_a = 11,
        KEY_b = 12,
        KEY_c = 13,
        KEY_d = 14,
        KEY_e = 15,
        KEY_f = 16,
        KEY_g = 17,
        KEY_h = 18,
        KEY_i = 19,
        KEY_j = 20,
        KEY_k = 21,
        KEY_l = 22,
        KEY_m = 23,
        KEY_n = 24,
        KEY_o = 25,
        KEY_p = 26,
        KEY_q = 27,
        KEY_r = 28,
        KEY_s = 29,
        KEY_t = 30,
        KEY_u = 31,
        KEY_v = 32,
        KEY_w = 33,
        KEY_x = 34,
        KEY_y = 35,
        KEY_z = 36,
        KEY_NUMPAD_0 = 100,
        KEY_NUMPAD_1 = 101,
        KEY_NUMPAD_2 = 102,
        KEY_NUMPAD_3 = 103,
        KEY_NUMPAD_4 = 104,
        KEY_NUMPAD_5 = 105,
        KEY_NUMPAD_6 = 106,
        KEY_NUMPAD_7 = 107,
        KEY_NUMPAD_8 = 108,
        KEY_NUMPAD_9 = 109,
        KEY_NUMPAD_PERIOD = 110,
        KEY_NUMPAD_EQUALS = 111,
        KEY_NUMPAD_DIVIDE = 112,
        KEY_NUMPAD_MULTIPLY = 113,
        KEY_NUMPAD_MINUS = 114,
        KEY_NUMPAD_PLUS = 115,
        KEY_NUMPAD_ENTER = 116,
        KEY_NUMPAD_COMMA = 117,
        KEY_RETURN = 128,
        KEY_ESCAPE = 129,
        KEY_BACKSPACE = 130,
        KEY_TAB = 131,
        KEY_SPACE = 132,
        KEY_CAPSLOCK = 133,
        KEY_F1 = 134,
        KEY_F2 = 135,
        KEY_F3 = 136,
        KEY_F4 = 137,
        KEY_F5 = 138,
        KEY_F6 = 139,
        KEY_F7 = 140,
        KEY_F8 = 141,
        KEY_F9 = 142,
        KEY_F10 = 143,
        KEY_F11 = 144,
        KEY_F12 = 145,
        KEY_PRINTSCREEN = 146,
        KEY_SCROLLLOCK = 147,
        KEY_PAUSE = 148,
        KEY_INSERT = 149,
        KEY_HOME = 150,
        KEY_PAGEUP = 151,
        KEY_DELETE = 152,
        KEY_END = 153,
        KEY_PAGEDOWN = 154,
        KEY_RIGHT = 155,
        KEY_LEFT = 156,
        KEY_DOWN = 157,
        KEY_UP = 158,
        KEY_NUMLOCK = 159,
        KEY_F13 = 160,
        KEY_F14 = 161,
        KEY_F15 = 162,
        KEY_F16 = 163,
        KEY_F17 = 164,
        KEY_F18 = 165,
        KEY_F19 = 166,
        KEY_F20 = 167,
        KEY_F21 = 168,
        KEY_F22 = 169,
        KEY_F23 = 170,
        KEY_F24 = 171,
        KEY_LEFTCTRL = 224,
        KEY_LEFTSHIFT = 225,
        KEY_LEFTALT = 226,
        KEY_LEFTGUI = 227,
        KEY_RIGHTCTRL = 224,
        KEY_RIGHTSHIFT = 225,
        KEY_RIGHTALT = 226,
        KEY_RIGHTGUI = 227,
        KEY_MODE = 257,
    };

    enum keymodifier
    {
        KEYMOD_NONE = 0,
        KEYMOD_LEFTSHIFT = 0x0001,
        KEYMOD_RIGHTSHIFT = 0x0002,
        KEYMOD_LEFTCTRL = 0x0004,
        KEYMOD_RIGHTCTRL = 0x0008,
        KEYMOD_LEFTALT = 0x0010,
        KEYMOD_RIGHTALT = 0x0020,
        KEYMOD_LEFTGUI = 0x0040,
        KEYMOD_RIGHTGUI = 0x0080,
        KEYMOD_MODIFIER = 0x00ff,
        KEYMOD_NUM = 0x0100,
        KEYMOD_CAPS = 0x0200,
        KEYMOD_MODE = 0x0400,

        KEYMOD_SHIFT = KEYMOD_LEFTSHIFT | KEYMOD_RIGHTSHIFT,
        KEYMOD_CTRL = KEYMOD_LEFTCTRL | KEYMOD_RIGHTCTRL,
        KEYMOD_ALT = KEYMOD_LEFTALT | KEYMOD_RIGHTALT,
        KEYMOD_GUI = KEYMOD_LEFTGUI | KEYMOD_RIGHTGUI,
    };
    KeyEvent();
    int key;
    int modifier;
    bool repeat;
};

class TextInputEvent : public Event
{
public:
    pplib::WideString text;
};

class MouseState
{
public:
    MouseState();
    enum MouseButton
    {
        Left = 1,
        Middle = 2,
        Right = 4,
        WheelUp = 8,
        WheelDown = 16,
        X1 = 32,
        X2 = 64
    };
    pplib::grafix::Point p;
    pplib::grafix::Point wheel;
    MouseButton buttonMask;
    MouseButton button;
    int keyModifier;
    uint8_t clicks;
};

class MouseEvent : public Event, public MouseState
{
private:
public:
};

class ResizeEvent : public Event
{
public:
    ResizeEvent();
    int width, height;
};

class FocusEvent : public Event
{
private:
    Widget* new_widget;
    bool bAccepted;

public:
    FocusEvent(Event::Type t, Widget* old_widget, Widget* new_widget);
    Widget* oldWidget() const;
    Widget* newWidget() const;
    void accept(bool flag);
    bool accepted() const;
};

class GameControllerAxisEvent : public Event
{
public:
    int which;
    int axis;
    int value;
};

class GameControllerButtonEvent : public Event
{
public:
    int which;
    int button;
    int state;
};

class GameControllerEvent : public Event
{
public:
    int which;
};

class DropEvent : public Event
{
public:
    pplib::String text;
    pplib::String source;
    pplib::grafix::Point p;
};

} // namespace ppltk

#endif // _PPLTK_EVENTS_H
