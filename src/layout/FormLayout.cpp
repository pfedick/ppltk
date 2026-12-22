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

using namespace pplib;
using namespace pplib::grafix;

FormLayout::FormLayout()
    : Layout(nullptr)
{
    myGrid.setColumnStretch(0, 0);
    myGrid.setColumnStretch(1, 1);
}

FormLayout::FormLayout(Widget* parent)
    : Layout(parent)
{
    myGrid.setColumnStretch(0, 0);
    myGrid.setColumnStretch(1, 1);
}

FormLayout::~FormLayout()
{
}

void FormLayout::attachWidgetsToParent(Widget* parent)
{
    myGrid.attachWidgetsToParent(parent);
}

void FormLayout::addRow(Widget* label, Widget* field)
{
    addRow(label ? new WidgetItem(label) : nullptr, field ? new WidgetItem(field) : nullptr);
}

void FormLayout::addRow(Widget* label, Layout* field)
{
    addRow(label ? new WidgetItem(label) : nullptr, static_cast<LayoutItem*>(field));
}

void FormLayout::addRow(LayoutItem* label, LayoutItem* field)
{
    int row = myGrid.rowCount();
    if (label) {
        myGrid.addItem(label, row, 0);
        if (parent()) {
            if (label->widget())
                parent()->addChild(label->widget());
            else if (label->layout())
                label->layout()->setParentWidget(parent());
        }
    }
    if (field) {
        myGrid.addItem(field, row, 1);
        if (parent()) {
            if (field->widget())
                parent()->addChild(field->widget());
            else if (field->layout())
                field->layout()->setParentWidget(parent());
        }
    }
    invalidate();
}

void FormLayout::setHorizontalSpacing(int spacing)
{
    myGrid.setHorizontalSpacing(spacing);
    invalidate();
}

void FormLayout::setVerticalSpacing(int spacing)
{
    myGrid.setVerticalSpacing(spacing);
    invalidate();
}

void FormLayout::setSpacing(int spacing)
{
    myGrid.setSpacing(spacing);
    invalidate();
}

int FormLayout::rowCount() const
{
    return myGrid.rowCount();
}

void FormLayout::update(const pplib::grafix::Rect& rect)
{
    myGrid.update(rect);
}

int FormLayout::count() const
{
    return myGrid.count();
}

pplib::grafix::Size FormLayout::sizeHint() const
{
    const Margins& m = contentsMargins();
    Size s = myGrid.sizeHint();
    return Size(s.width + m.left() + m.right(), s.height + m.top() + m.bottom());
}

pplib::grafix::Size FormLayout::maximumSize() const
{
    const Margins& m = contentsMargins();
    Size s = myGrid.maximumSize();
    return Size(s.width + m.left() + m.right(), s.height + m.top() + m.bottom());
}

pplib::grafix::Size FormLayout::minimumSize() const
{
    const Margins& m = contentsMargins();
    Size s = myGrid.minimumSize();
    return Size(s.width + m.left() + m.right(), s.height + m.top() + m.bottom());
}

} // namespace ppltk
