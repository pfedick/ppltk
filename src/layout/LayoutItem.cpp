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
#include <ppltk/layout.h>

namespace ppltk
{

using namespace pplib::grafix;

bool LayoutItem::isEmpty() const
{
    return false;
}

Widget* LayoutItem::widget() const
{
    return nullptr;
}

Layout* LayoutItem::layout() const
{
    return nullptr;
}

bool LayoutItem::isSpacer() const
{
    return false;
}

int LayoutItem::stretch() const
{
    return -1;
}

WidgetItem::WidgetItem(Widget* widget, int stretch)
    : myWidget(widget),
      myStretch(stretch)
{
}

int WidgetItem::stretch() const
{
    return myStretch;
}

static Size clampSizeToWidgetBounds(const Widget* w, Size s)
{
    const Size& minS = w->minSize();
    const Size& maxS = w->maxSize();
    if (s.width < minS.width) s.width = minS.width;
    if (s.height < minS.height) s.height = minS.height;
    if (maxS.width > 0 && s.width > maxS.width) s.width = maxS.width;
    if (maxS.height > 0 && s.height > maxS.height) s.height = maxS.height;
    return s;
}

Size WidgetItem::sizeHint() const
{
    if (!myWidget) return Size(0, 0);
    Size s = myWidget->sizeHint();
    if (!s.isValid()) s = myWidget->size();
    return clampSizeToWidgetBounds(myWidget, s);
}

Size WidgetItem::minimumSize() const
{
    if (!myWidget) return Size(0, 0);
    Size s = myWidget->minimumSizeHint();
    if (!s.isValid()) s = myWidget->minSize();
    return clampSizeToWidgetBounds(myWidget, s);
}

Size WidgetItem::maximumSize() const
{
    if (!myWidget) return Size(0, 0);
    const SizePolicy& pol = myWidget->sizePolicy();
    Size maxS = myWidget->maxSize();
    Size hint = sizeHint();
    if (pol.HorizontalPolicy == SizePolicy::Fixed) maxS.width = hint.width;
    if (pol.VerticalPolicy == SizePolicy::Fixed) maxS.height = hint.height;
    return maxS;
}

SizePolicy WidgetItem::sizePolicy() const
{
    if (!myWidget) return SizePolicy();
    return myWidget->sizePolicy();
}

void WidgetItem::setGeometry(const Rect& rect)
{
    if (!myWidget) return;
    myWidget->setPos(rect.left(), rect.top());
    myWidget->setSize(rect.width(), rect.height());
}

Widget* WidgetItem::widget() const
{
    return myWidget;
}

} // namespace ppltk
