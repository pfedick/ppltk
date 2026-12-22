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

#include "ppltk.h"
#include "ppltk/groupbox.h"

namespace ppltk
{

using namespace pplib;
using namespace pplib::grafix;

static Size GetTitleSize(const String& title, const Font& font)
{
    if (title.isEmpty()) return Size(0, 0);
    return font.measure(WideString(title));
}

GroupBox::GroupBox()
{
    setName("GroupBox");
    const WidgetStyle& widgetstyle = GetWidgetStyle();
    myBackground = widgetstyle.groupBoxBackgroundColor;
    myBorderColor = widgetstyle.groupBoxBorderColor;
    myTitleColor = widgetstyle.groupBoxFontColor;
    myFont = widgetstyle.buttonFont;
    myFont.setOrientation(Font::TOP);
    myFont.setColor(widgetstyle.groupBoxFontColor);
    setTransparent(false);
    setClientOffset(5, 5, 5, 5);
    myTitle = "GroupBox";
}

GroupBox::GroupBox(int x, int y, int width, int height, const String& title)
    : GroupBox()
{
    create(x, y, width, height);
    myTitle = title;
    myTitleSize = GetTitleSize(myTitle, myFont);
    setClientOffset(5, 10 + myTitleSize.height, 5, 5);
}

GroupBox::~GroupBox()
{
}

const String& GroupBox::title() const
{
    return myTitle;
}

void GroupBox::setTitle(const String& title)
{
    myTitle = title;
    myTitleSize = GetTitleSize(myTitle, myFont);
    setClientOffset(5, 10 + myTitleSize.height, 5, 5);
    needsRedraw();
}

const Color& GroupBox::backgroundColor() const
{
    return myBackground;
}

const Color& GroupBox::borderColor() const
{
    return myBorderColor;
}

void GroupBox::setBackgroundColor(const Color& color)
{
    myBackground = color;
    needsRedraw();
}

void GroupBox::setBorderColor(const Color& color)
{
    myBorderColor = color;
    needsRedraw();
}

void GroupBox::setTitleColor(const Color& color)
{
    myTitleColor = color;
    myFont.setColor(myTitleColor);
    needsRedraw();
}

const Color& GroupBox::titleColor() const
{
    return myTitleColor;
}

void GroupBox::setFont(const Font& f)
{
    myFont = f;
    myFont.setOrientation(Font::TOP);
    myTitleSize = GetTitleSize(myTitle, myFont);
    setClientOffset(5, 10 + myTitleSize.height, 5, 5);
    myFont.setColor(myTitleColor);
    needsRedraw();
}

const Font& GroupBox::font() const
{
    return myFont;
}

String GroupBox::widgetType() const
{
    return "GroupBox";
}

void GroupBox::paint(Drawable& draw)
{
    // Draw the background
    draw.cls(myBackground);

    // Draw the border
    draw.drawRect(draw.rect(), myBorderColor);

    // Draw the title
    if (myTitle.notEmpty()) {
        // center
        int textX = (width() - myTitleSize.width) / 2;
        draw.print(myFont, textX, 5, myTitle);
    }
}

pplib::grafix::Size GroupBox::sizeHint() const
{
    // Titelbezogene Untergrenze
    int minW = myTitleSize.width + 10; // 3px padding on each side
    if (minW < 50) minW = 50;
    int minH = myTitleSize.height + 9; // 6px oben plus 3px unten
    if (minH < 50) minH = 50;
    // Wenn ein Layout haengt, dessen sizeHint plus Frame-Abstand verwenden
    // (Widgets::sizeHint liefert bereits layout() + clientOffset)
    Size s = Widget::sizeHint();
    if (s.width < minW) s.width = minW;
    if (s.height < minH) s.height = minH;
    return s;
}

pplib::grafix::Size GroupBox::minimumSizeHint() const
{
    int minW = myTitleSize.width + 10; // 3px padding on each side
    if (minW < 50) minW = 50;
    int minH = myTitleSize.height + 9; // 6px oben plus 3px unten
    if (minH < 30) minH = 30;
    Size s = Widget::minimumSizeHint();
    if (s.width < minW) s.width = minW;
    if (s.height < minH) s.height = minH;
    return s;
}

} // namespace ppltk