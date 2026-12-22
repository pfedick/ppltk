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

#ifndef _PPLTK_WIDGETSTYLE_H
#define _PPLTK_WIDGETSTYLE_H

#include <pplib/grafix/color.h>
#include <pplib/grafix/fonts.h>

namespace ppltk
{

class WidgetStyle
{
private:
public:
    enum PredefinedStyle
    {
        Light = 0,
        Dark = 1
    };
    WidgetStyle(PredefinedStyle style = Light);
    void setStyle(PredefinedStyle style);
    pplib::grafix::Color windowBackgroundColor;
    pplib::grafix::Color frameBackgroundColor;
    pplib::grafix::Color frameBorderColorLight;
    pplib::grafix::Color frameBorderColorShadow;
    pplib::grafix::Color labelFontColor;
    pplib::grafix::Font labelFont;
    pplib::grafix::Color buttonBackgroundColor;
    pplib::grafix::Color buttonFontColor;
    pplib::grafix::Font buttonFont;
    pplib::grafix::Color surfaceBackgroundColor;
    pplib::grafix::Color inputFontColor;
    pplib::grafix::Font inputFont;
    pplib::grafix::Color inputBackgroundColor;
    pplib::grafix::Color inputInvalidBackgroundColor;
    pplib::grafix::Color inputSelectedBackgroundColor;
    pplib::grafix::Color sliderHighlightColor;
    pplib::grafix::Color sliderSelectedColor;
    pplib::grafix::Color buttonSymbolColor;
    pplib::grafix::Color tabNonSelectedBackgroundColor;
    pplib::grafix::Color tabDisabledFontColor;
    pplib::grafix::Color listBackgroundColor;
    pplib::grafix::Color comboBoxBackgroundColor;
    pplib::grafix::Color focusBorderColor;

    pplib::grafix::Color groupBoxBackgroundColor;
    pplib::grafix::Color groupBoxBorderColor;
    pplib::grafix::Color groupBoxFontColor;
};

} // namespace ppltk

#endif // _PPLTK_WIDGETSTYLE_H