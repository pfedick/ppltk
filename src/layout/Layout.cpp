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
#include "ppltk-layout.h"

namespace ppltk
{

using namespace pplib;
using namespace pplib::grafix;

Layout::Layout(Widget* parent)
    : myParent(nullptr),
      isValid(false)
{
    myMargins.set(0, 0, 0, 0);
    if (parent) parent->setLayout(this);
}

Layout::~Layout()
{
}

Widget* Layout::parent() const
{
    return myParent;
}

void Layout::setParentWidget(Widget* parent)
{
    myParent = parent;
    if (myParent) {
        attachWidgetsToParent(myParent);
    }
    invalidate();
}

void Layout::setContentsMargins(int left, int top, int right, int bottom)
{
    myMargins.set(left, top, right, bottom);
    invalidate();
}

void Layout::setContentsMargins(const Margins& margins)
{
    myMargins = margins;
    invalidate();
}

const Margins& Layout::contentsMargins() const
{
    return myMargins;
}

void Layout::invalidate()
{
    if (isValid) {
        isValid = false;
        if (myParent) myParent->invalidateLayout();
    }
}

void Layout::recalculate()
{
    if (!myParent) return;
    if (!isValid) {
        Size cs = myParent->clientSize();
        setGeometry(Rect(0, 0, cs.width, cs.height));
        isValid = true;
    }
}

SizePolicy Layout::sizePolicy() const
{
    return SizePolicy();
}

void Layout::setGeometry(const Rect& rect)
{
    const Margins& m = contentsMargins();
    int w = rect.width() - m.left() - m.right();
    int h = rect.height() - m.top() - m.bottom();
    if (w < 0) w = 0;
    if (h < 0) h = 0;
    Rect inner(rect.left() + m.left(), rect.top() + m.top(), w, h);
    update(inner);
    isValid = true;
}

Layout* Layout::layout() const
{
    return const_cast<Layout*>(this);
}

} // namespace ppltk
