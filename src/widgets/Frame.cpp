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

Frame::Frame(BorderStyle style)
{
    setName("Frame");
    const WidgetStyle& widgetstyle = GetWidgetStyle();
    myBorderStyle = Upset;
    myBackground = widgetstyle.frameBackgroundColor;
    myBorderColorLight = widgetstyle.frameBorderColorLight;
    myBorderColorShadow = widgetstyle.frameBorderColorShadow;
    myBorderStyle = style;
    setTransparent(false);
    setClientOffset(3, 3, 3, 3);
}

Frame::Frame(int x, int y, int width, int height, BorderStyle style)
{
    setName("Frame");
    const WidgetStyle& wstyle = GetWidgetStyle();
    myBorderStyle = style;
    myBackground = wstyle.frameBackgroundColor;
    myBorderColorLight = wstyle.frameBorderColorLight;
    myBorderColorShadow = wstyle.frameBorderColorShadow;
    create(x, y, width, height);
    setTransparent(false);
    setClientOffset(3, 3, 3, 3);
}

Frame::~Frame()
{
}

Frame::BorderStyle Frame::borderStyle() const
{
    return (BorderStyle)myBorderStyle;
}

void Frame::setBorderStyle(BorderStyle s)
{
    myBorderStyle = s;
    needsRedraw();
}

const Color& Frame::backgroundColor() const
{
    return myBackground;
}

void Frame::setBackgroundColor(const Color& c)
{
    myBackground = c;
    needsRedraw();
}

const Color& Frame::borderColorLight() const
{
    return myBorderColorLight;
}

void Frame::setBorderColorLight(const Color& c)
{
    myBorderColorLight = c;
    needsRedraw();
}

void Frame::setBorderColorShadow(const Color& c)
{
    myBorderColorShadow = c;
    needsRedraw();
}

void Frame::paint(Drawable& draw)
{
    Color bg;
    int w = width() - 1;
    int h = height() - 1;
    bool myTransparent = isTransparent();
    switch (myBorderStyle) {
    case NoBorder:
        if (!myTransparent) draw.cls(myBackground);
        break;
    case Normal:
        if (!myTransparent) draw.cls(myBackground);
        draw.drawRect(0, 0, w, h, myBorderColorShadow);
        break;
    case Upset:
        if (!myTransparent) {
            bg = myBackground;
            draw.cls(bg);
        }
        draw.line(0, 0, w, 0, myBorderColorLight);
        draw.line(0, 0, 0, h, myBorderColorLight);
        draw.line(0, h, w, h, myBorderColorShadow);
        draw.line(w, 0, w, h, myBorderColorShadow);
        break;
    case Inset:
        if (!myTransparent) {
            bg = myBackground;
            draw.cls(bg);
        }
        draw.line(0, 0, w, 0, myBorderColorShadow);
        draw.line(0, 0, 0, h, myBorderColorShadow);
        draw.line(0, h, w, h, myBorderColorLight);
        draw.line(w, 0, w, h, myBorderColorLight);
        break;
    }
    //Rect r=this->clientRect();
    //draw.drawRect(r,Color(255,0,0,255));
}

String Frame::widgetType() const
{
    return "Frame";
}

} // namespace ppltk
