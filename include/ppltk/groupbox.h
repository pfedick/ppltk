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

#ifndef _PPLTK_GROUPBOX_H
#define _PPLTK_GROUPBOX_H

#include <pplib/grafix/color.h>
#include <ppltk/widget.h>

namespace ppltk
{

using namespace pplib::grafix;

class GroupBox : public Widget
{
private:
    Color myBackground, myBorderColor, myTitleColor;
    String myTitle;
    Size myTitleSize;
    Font myFont;

public:
    GroupBox();
    GroupBox(int x, int y, int width, int height, const String& title = String());
    ~GroupBox();
    const Color& backgroundColor() const;
    void setBackgroundColor(const Color& c);
    const Color& borderColor() const;
    void setBorderColor(const Color& c);
    const String& title() const;
    void setTitle(const String& t);

    void setFont(const Font& f);
    const Font& font() const;

    void setTitleColor(const Color& c);
    const Color& titleColor() const;

    String widgetType() const override;
    void paint(Drawable& draw) override;
    pplib::grafix::Size sizeHint() const override;
    pplib::grafix::Size minimumSizeHint() const override;
};

} // namespace ppltk

#endif // _PPLTK_GROUPBOX_H