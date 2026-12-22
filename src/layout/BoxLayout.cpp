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
#include "LayoutSolver.h"
#include <algorithm>

namespace ppltk
{

using namespace pplib;
using namespace pplib::grafix;

BoxLayout::BoxLayout(Direction dir, Widget* parent)
    : Layout(parent),
      myDirection(dir),
      mySpacing(4)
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

void BoxLayout::addWidget(Widget* widget, int stretch)
{
    if (!widget) return;
    addItem(new WidgetItem(widget, stretch));
}

void BoxLayout::addLayout(Layout* layout)
{
    if (!layout) return;
    addItem(layout);
}

void BoxLayout::addSpacing(int size)
{
    if (myDirection == Direction::LeftToRight) {
        addItem(new SpacerItem(size, 0, SizePolicy::Fixed, SizePolicy::Fixed));
    } else {
        addItem(new SpacerItem(0, size, SizePolicy::Fixed, SizePolicy::Fixed));
    }
}

void BoxLayout::addStretch(int stretch)
{
    if (myDirection == Direction::LeftToRight) {
        addItem(new SpacerItem(0, 0, SizePolicy::Maximum, SizePolicy::Fixed, stretch, 1));
    } else {
        addItem(new SpacerItem(0, 0, SizePolicy::Fixed, SizePolicy::Maximum, 1, stretch));
    }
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

static Size addMarginsToSize(Size s, const Margins& m)
{
    s.width += m.left() + m.right();
    s.height += m.top() + m.bottom();
    return s;
}

pplib::grafix::Size BoxLayout::sizeHint() const
{
    if (item_list.empty()) return addMarginsToSize(Size(0, 0), contentsMargins());

    bool horizontal = (myDirection == Direction::LeftToRight);
    int totalMain = 0;
    int maxCross = 0;
    int visibleCount = 0;

    for (const LayoutItem* item : item_list) {
        if (item->isEmpty()) continue;
        Size s = item->sizeHint();
        if (!s.isValid()) s = Size(0, 0);
        if (horizontal) {
            totalMain += s.width;
            maxCross = std::max(maxCross, s.height);
        } else {
            totalMain += s.height;
            maxCross = std::max(maxCross, s.width);
        }
        visibleCount++;
    }
    if (visibleCount > 1) totalMain += mySpacing * (visibleCount - 1);

    Size result = horizontal ? Size(totalMain, maxCross) : Size(maxCross, totalMain);
    return addMarginsToSize(result, contentsMargins());
}

pplib::grafix::Size BoxLayout::maximumSize() const
{
    if (item_list.empty()) return addMarginsToSize(Size(65535, 65535), contentsMargins());

    bool horizontal = (myDirection == Direction::LeftToRight);
    int totalMain = 0;
    int maxCross = 0;
    int visibleCount = 0;

    for (const LayoutItem* item : item_list) {
        if (item->isEmpty()) continue;
        Size s = item->maximumSize();
        int mw = (s.width > 0) ? s.width : 65535;
        int mh = (s.height > 0) ? s.height : 65535;
        if (horizontal) {
            totalMain = std::min(65535, totalMain + mw);
            maxCross = std::max(maxCross, mh);
        } else {
            totalMain = std::min(65535, totalMain + mh);
            maxCross = std::max(maxCross, mw);
        }
        visibleCount++;
    }
    if (visibleCount > 1) totalMain = std::min(65535, totalMain + mySpacing * (visibleCount - 1));

    Size result = horizontal ? Size(totalMain, maxCross) : Size(maxCross, totalMain);
    return addMarginsToSize(result, contentsMargins());
}

pplib::grafix::Size BoxLayout::minimumSize() const
{
    if (item_list.empty()) return addMarginsToSize(Size(0, 0), contentsMargins());

    bool horizontal = (myDirection == Direction::LeftToRight);
    int totalMain = 0;
    int maxCross = 0;
    int visibleCount = 0;

    for (const LayoutItem* item : item_list) {
        if (item->isEmpty()) continue;
        Size s = item->minimumSize();
        if (!s.isValid()) s = Size(0, 0);
        if (horizontal) {
            totalMain += s.width;
            maxCross = std::max(maxCross, s.height);
        } else {
            totalMain += s.height;
            maxCross = std::max(maxCross, s.width);
        }
        visibleCount++;
    }
    if (visibleCount > 1) totalMain += mySpacing * (visibleCount - 1);

    Size result = horizontal ? Size(totalMain, maxCross) : Size(maxCross, totalMain);
    return addMarginsToSize(result, contentsMargins());
}

void BoxLayout::update(const pplib::grafix::Rect& rect)
{
    std::vector<LayoutItem*> activeItems;
    activeItems.reserve(item_list.size());
    for (LayoutItem* item : item_list) {
        if (!item->isEmpty()) activeItems.push_back(item);
    }
    if (activeItems.empty()) return;

    bool horizontal = (myDirection == Direction::LeftToRight);
    std::vector<Layout1DItem> solverItems(activeItems.size());

    for (size_t i = 0; i < activeItems.size(); ++i) {
        LayoutItem* item = activeItems[i];
        Size minS = item->minimumSize();
        Size hintS = item->sizeHint();
        Size maxS = item->maximumSize();
        SizePolicy pol = item->sizePolicy();

        Layout1DItem& si = solverItems[i];
        si.isSpacer = item->isSpacer();
        // Expliziter Stretch aus addWidget(w, stretch) hat Vorrang vor der
        // SizePolicy (stretch < 0 heisst: nicht gesetzt)
        int itemStretch = item->stretch();
        if (horizontal) {
            si.minSize = minS.isValid() ? minS.width : 0;
            si.sizeHint = hintS.isValid() ? hintS.width : si.minSize;
            si.maxSize = (maxS.width > 0) ? maxS.width : 65535;
            si.policy = pol.HorizontalPolicy;
            si.stretch = (itemStretch >= 0) ? itemStretch : pol.HorizontalStretch;
        } else {
            si.minSize = minS.isValid() ? minS.height : 0;
            si.sizeHint = hintS.isValid() ? hintS.height : si.minSize;
            si.maxSize = (maxS.height > 0) ? maxS.height : 65535;
            si.policy = pol.VerticalPolicy;
            si.stretch = (itemStretch >= 0) ? itemStretch : pol.VerticalStretch;
        }
    }

    int startPos = horizontal ? rect.left() : rect.top();
    int available = horizontal ? rect.width() : rect.height();
    solveLayout1D(solverItems, startPos, available, mySpacing);

    for (size_t i = 0; i < activeItems.size(); ++i) {
        LayoutItem* item = activeItems[i];
        if (item->isSpacer()) continue;

        SizePolicy pol = item->sizePolicy();
        Size hintS = item->sizeHint();
        Size maxS = item->maximumSize();

        if (horizontal) {
            int h = rect.height();
            if (pol.VerticalPolicy == SizePolicy::Fixed && hintS.isValid()) {
                h = std::min(h, hintS.height);
            } else if (maxS.height > 0 && h > maxS.height) {
                h = maxS.height;
            }
            item->setGeometry(Rect(solverItems[i].finalPos, rect.top(), solverItems[i].finalSize, h));
        } else {
            int w = rect.width();
            if (pol.HorizontalPolicy == SizePolicy::Fixed && hintS.isValid()) {
                w = std::min(w, hintS.width);
            } else if (maxS.width > 0 && w > maxS.width) {
                w = maxS.width;
            }
            item->setGeometry(Rect(rect.left(), solverItems[i].finalPos, w, solverItems[i].finalSize));
        }
    }
}

} // namespace ppltk
