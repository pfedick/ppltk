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

BoxLayout::BoxLayout(Direction dir, Widget* parent)
    : Layout(parent),
      myDirection(dir),
      mySpacing(0)
{
}

BoxLayout::~BoxLayout()
{
    for (LayoutItem* item : item_list) {
        delete item;
    }
    item_list.clear();
}

void BoxLayout::attachWidgetsToParent(Widget* parent)
{
    if (!parent) return;
    for (LayoutItem* item : item_list) {
        if (item->widget()) {
            parent->addChild(item->widget());
        } else if (item->layout()) {
            item->layout()->setParentWidget(parent);
        }
    }
}

BoxLayout::Direction BoxLayout::direction() const
{
    return myDirection;
}

void BoxLayout::setSpacing(int spacing)
{
    mySpacing = spacing;
    invalidate();
}

int BoxLayout::spacing() const
{
    return mySpacing;
}

void BoxLayout::addItem(LayoutItem* item)
{
    if (!item) return;
    item_list.push_back(item);
    if (parent()) {
        if (item->widget()) {
            parent()->addChild(item->widget());
        } else if (item->layout()) {
            item->layout()->setParentWidget(parent());
        }
    }
    invalidate();
}

void BoxLayout::addWidget(Widget* widget)
{
    if (!widget) return;
    addItem(new WidgetItem(widget));
}

void BoxLayout::addLayout(Layout* layout)
{
    if (!layout) return;
    addItem(layout);
}

void BoxLayout::addSpacing(int size)
{
    addItem(new SpacerItem(size));
}

void BoxLayout::addSpacer(SpacerItem* spacer)
{
    if (!spacer) return;
    addItem(spacer);
}

int BoxLayout::count() const
{
    return (int)item_list.size();
}

pplib::grafix::Size BoxLayout::sizeHint() const
{
    return pplib::grafix::Size(-1, -1);
}

pplib::grafix::Size BoxLayout::maximumSize() const
{
    return pplib::grafix::Size(-1, -1);
}

pplib::grafix::Size BoxLayout::minimumSize() const
{
    return pplib::grafix::Size(-1, -1);
}

void BoxLayout::update(const pplib::grafix::Rect& rect)
{
    int x = rect.left();
    int y = rect.top();
    int total_width = rect.width();
    int total_height = rect.height();

    int items_total_width = 0;
    int spacers_count = 0;
    int item_count = 0;
    std::vector<Size> hints(item_list.size());

    for (size_t i = 0; i < item_list.size(); ++i) {
        LayoutItem* item = item_list[i];
        if (item->isSpacer()) {
            if (item->sizePolicy().HorizontalPolicy == SizePolicy::Fixed) {
                Size s = item->sizeHint();
                items_total_width += s.width + mySpacing;
                hints[i] = s;
            } else {
                spacers_count++;
            }
        } else {
            Size s = item->sizeHint();
            items_total_width += s.width + mySpacing;
            hints[i] = s;
            item_count++;
        }
    }

    int freespace = total_width - items_total_width;
    if (freespace < 0) freespace = 0;
    int remaining_width = total_width;

    for (size_t i = 0; i < item_list.size(); ++i) {
        LayoutItem* item = item_list[i];
        if (item->isSpacer()) {
            if (item->sizePolicy().HorizontalPolicy == SizePolicy::Fixed) {
                x += hints[i].width + mySpacing;
            } else {
                int spacer_width = spacers_count > 0 ? (freespace / spacers_count) : 0;
                x += spacer_width + mySpacing;
            }
        } else {
            int w = hints[i].width;
            if (!spacers_count && item_count > 0) {
                w = remaining_width / item_count;
                if (w < hints[i].width) w = hints[i].width;
                item_count--;
                remaining_width -= w;
            }
            item->setGeometry(Rect(x, y, w, total_height));
            x += (w + mySpacing);
        }
    }
}

} // namespace ppltk
