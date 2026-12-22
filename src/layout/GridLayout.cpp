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

using namespace pplib::grafix;

GridLayout::GridLayout()
    : Layout(nullptr),
      myHSpacing(0),
      myVSpacing(0),
      myRowCount(0),
      myColCount(0)
{
}

GridLayout::GridLayout(Widget* parent)
    : Layout(parent),
      myHSpacing(0),
      myVSpacing(0),
      myRowCount(0),
      myColCount(0)
{
}

GridLayout::~GridLayout()
{
    for (Cell& cell : cells) {
        delete cell.item;
    }
    cells.clear();
}

void GridLayout::ensureRowSize(int row)
{
    if (row >= myRowCount) myRowCount = row + 1;
    if ((int)rowStretches.size() < myRowCount) rowStretches.resize(myRowCount, 0);
    if ((int)rowMinHeights.size() < myRowCount) rowMinHeights.resize(myRowCount, 0);
}

void GridLayout::ensureColSize(int col)
{
    if (col >= myColCount) myColCount = col + 1;
    if ((int)colStretches.size() < myColCount) colStretches.resize(myColCount, 0);
    if ((int)colMinWidths.size() < myColCount) colMinWidths.resize(myColCount, 0);
}

void GridLayout::attachWidgetsToParent(Widget* parent)
{
    if (!parent) return;
    for (const Cell& cell : cells) {
        if (cell.item->widget()) {
            parent->addChild(cell.item->widget());
        } else if (cell.item->layout()) {
            cell.item->layout()->setParentWidget(parent);
        }
    }
}

void GridLayout::addItem(LayoutItem* item, int row, int col, int rowSpan, int colSpan)
{
    if (!item) return;
    if (row < 0) row = 0;
    if (col < 0) col = 0;
    if (rowSpan < 1) rowSpan = 1;
    if (colSpan < 1) colSpan = 1;

    ensureRowSize(row + rowSpan - 1);
    ensureColSize(col + colSpan - 1);

    cells.push_back(Cell{item, row, col, rowSpan, colSpan});

    if (parent()) {
        if (item->widget()) {
            parent()->addChild(item->widget());
        } else if (item->layout()) {
            item->layout()->setParentWidget(parent());
        }
    }
    invalidate();
}

void GridLayout::addWidget(Widget* widget, int row, int col, int rowSpan, int colSpan)
{
    if (!widget) return;
    addItem(new WidgetItem(widget), row, col, rowSpan, colSpan);
}

void GridLayout::addLayout(Layout* layout, int row, int col, int rowSpan, int colSpan)
{
    if (!layout) return;
    addItem(layout, row, col, rowSpan, colSpan);
}

void GridLayout::setHorizontalSpacing(int spacing)
{
    myHSpacing = spacing;
    invalidate();
}

int GridLayout::horizontalSpacing() const
{
    return myHSpacing;
}

void GridLayout::setVerticalSpacing(int spacing)
{
    myVSpacing = spacing;
    invalidate();
}

int GridLayout::verticalSpacing() const
{
    return myVSpacing;
}

void GridLayout::setSpacing(int spacing)
{
    myHSpacing = spacing;
    myVSpacing = spacing;
    invalidate();
}

void GridLayout::setRowStretch(int row, int stretch)
{
    if (row < 0) return;
    ensureRowSize(row);
    rowStretches[row] = std::max(0, stretch);
    invalidate();
}

int GridLayout::rowStretch(int row) const
{
    if (row < 0 || row >= (int)rowStretches.size()) return 0;
    return rowStretches[row];
}

void GridLayout::setColumnStretch(int col, int stretch)
{
    if (col < 0) return;
    ensureColSize(col);
    colStretches[col] = std::max(0, stretch);
    invalidate();
}

int GridLayout::columnStretch(int col) const
{
    if (col < 0 || col >= (int)colStretches.size()) return 0;
    return colStretches[col];
}

void GridLayout::setRowMinimumHeight(int row, int minHeight)
{
    if (row < 0) return;
    ensureRowSize(row);
    rowMinHeights[row] = std::max(0, minHeight);
    invalidate();
}

int GridLayout::rowMinimumHeight(int row) const
{
    if (row < 0 || row >= (int)rowMinHeights.size()) return 0;
    return rowMinHeights[row];
}

void GridLayout::setColumnMinimumWidth(int col, int minWidth)
{
    if (col < 0) return;
    ensureColSize(col);
    colMinWidths[col] = std::max(0, minWidth);
    invalidate();
}

int GridLayout::columnMinimumWidth(int col) const
{
    if (col < 0 || col >= (int)colMinWidths.size()) return 0;
    return colMinWidths[col];
}

int GridLayout::rowCount() const
{
    return myRowCount;
}

int GridLayout::columnCount() const
{
    return myColCount;
}

int GridLayout::count() const
{
    return (int)cells.size();
}

static SizePolicy::Policy combineTrackPolicy(SizePolicy::Policy a, SizePolicy::Policy b)
{
    if (a == SizePolicy::Maximum || b == SizePolicy::Maximum) return SizePolicy::Maximum;
    if (a == SizePolicy::Minimum || b == SizePolicy::Minimum) return SizePolicy::Minimum;
    return SizePolicy::Fixed;
}

static void distributeSpanRequirement(
    std::vector<Layout1DItem>& tracks, int start, int span, int spacing, int requiredMin, int requiredHint)
{
    int spanSpacing = (span > 1) ? spacing * (span - 1) : 0;

    int currentMin = spanSpacing;
    int currentHint = spanSpacing;
    for (int i = 0; i < span; ++i) {
        currentMin += tracks[start + i].minSize;
        currentHint += tracks[start + i].sizeHint;
    }

    if (requiredMin > currentMin) {
        int extra = requiredMin - currentMin;
        int perTrack = extra / span;
        int rem = extra % span;
        for (int i = 0; i < span; ++i) {
            tracks[start + i].minSize += perTrack + (i < rem ? 1 : 0);
        }
    }

    if (requiredHint > currentHint) {
        int extra = requiredHint - currentHint;
        int perTrack = extra / span;
        int rem = extra % span;
        for (int i = 0; i < span; ++i) {
            tracks[start + i].sizeHint += perTrack + (i < rem ? 1 : 0);
        }
    }
}

void GridLayout::update(const pplib::grafix::Rect& rect)
{
    if (myRowCount == 0 || myColCount == 0 || cells.empty()) return;

    std::vector<Layout1DItem> colTracks(myColCount);
    std::vector<Layout1DItem> rowTracks(myRowCount);
    std::vector<bool> colHasItem(myColCount, false);
    std::vector<bool> rowHasItem(myRowCount, false);

    for (int c = 0; c < myColCount; ++c) {
        colTracks[c].minSize = (c < (int)colMinWidths.size()) ? colMinWidths[c] : 0;
        colTracks[c].sizeHint = colTracks[c].minSize;
        colTracks[c].maxSize = 65535;
        colTracks[c].policy = SizePolicy::Fixed;
        colTracks[c].stretch = (c < (int)colStretches.size() && colStretches[c] > 0) ? colStretches[c] : 0;
    }

    for (int r = 0; r < myRowCount; ++r) {
        rowTracks[r].minSize = (r < (int)rowMinHeights.size()) ? rowMinHeights[r] : 0;
        rowTracks[r].sizeHint = rowTracks[r].minSize;
        rowTracks[r].maxSize = 65535;
        rowTracks[r].policy = SizePolicy::Fixed;
        rowTracks[r].stretch = (r < (int)rowStretches.size() && rowStretches[r] > 0) ? rowStretches[r] : 0;
    }

    // Pass 1: Single-cell items
    for (const Cell& cell : cells) {
        if (cell.item->isEmpty()) continue;

        Size minS = cell.item->minimumSize();
        Size hintS = cell.item->sizeHint();
        Size maxS = cell.item->maximumSize();
        SizePolicy pol = cell.item->sizePolicy();

        int itemMinW = minS.isValid() ? minS.width : 0;
        int itemMinH = minS.isValid() ? minS.height : 0;
        int itemHintW = hintS.isValid() ? hintS.width : itemMinW;
        int itemHintH = hintS.isValid() ? hintS.height : itemMinH;

        if (cell.colSpan == 1) {
            int c = cell.col;
            Layout1DItem& ct = colTracks[c];
            ct.minSize = std::max(ct.minSize, itemMinW);
            ct.sizeHint = std::max(ct.sizeHint, itemHintW);
            if (!colHasItem[c]) {
                ct.policy = pol.HorizontalPolicy;
                ct.maxSize = (maxS.width > 0) ? maxS.width : 65535;
                colHasItem[c] = true;
            } else {
                ct.policy = combineTrackPolicy(ct.policy, pol.HorizontalPolicy);
                if (pol.HorizontalPolicy != SizePolicy::Fixed) {
                    int mw = (maxS.width > 0) ? maxS.width : 65535;
                    ct.maxSize = std::max(ct.maxSize, mw);
                }
            }
            if (colStretches[c] == 0) {
                ct.stretch = std::max(ct.stretch, std::max(1, pol.HorizontalStretch));
            }
        }

        if (cell.rowSpan == 1) {
            int r = cell.row;
            Layout1DItem& rt = rowTracks[r];
            rt.minSize = std::max(rt.minSize, itemMinH);
            rt.sizeHint = std::max(rt.sizeHint, itemHintH);
            if (!rowHasItem[r]) {
                rt.policy = pol.VerticalPolicy;
                rt.maxSize = (maxS.height > 0) ? maxS.height : 65535;
                rowHasItem[r] = true;
            } else {
                rt.policy = combineTrackPolicy(rt.policy, pol.VerticalPolicy);
                if (pol.VerticalPolicy != SizePolicy::Fixed) {
                    int mh = (maxS.height > 0) ? maxS.height : 65535;
                    rt.maxSize = std::max(rt.maxSize, mh);
                }
            }
            if (rowStretches[r] == 0) {
                rt.stretch = std::max(rt.stretch, std::max(1, pol.VerticalStretch));
            }
        }
    }

    // Pass 2: Multi-span items
    for (const Cell& cell : cells) {
        if (cell.item->isEmpty()) continue;

        Size minS = cell.item->minimumSize();
        Size hintS = cell.item->sizeHint();
        SizePolicy pol = cell.item->sizePolicy();

        int itemMinW = minS.isValid() ? minS.width : 0;
        int itemMinH = minS.isValid() ? minS.height : 0;
        int itemHintW = hintS.isValid() ? hintS.width : itemMinW;
        int itemHintH = hintS.isValid() ? hintS.height : itemMinH;

        if (cell.colSpan > 1) {
            distributeSpanRequirement(colTracks, cell.col, cell.colSpan, myHSpacing, itemMinW, itemHintW);
            for (int i = 0; i < cell.colSpan; ++i) {
                int c = cell.col + i;
                if (!colHasItem[c]) {
                    colTracks[c].policy = pol.HorizontalPolicy;
                    colHasItem[c] = true;
                } else {
                    colTracks[c].policy = combineTrackPolicy(colTracks[c].policy, pol.HorizontalPolicy);
                }
                if (colStretches[c] == 0) {
                    colTracks[c].stretch = std::max(colTracks[c].stretch, std::max(1, pol.HorizontalStretch));
                }
            }
        }

        if (cell.rowSpan > 1) {
            distributeSpanRequirement(rowTracks, cell.row, cell.rowSpan, myVSpacing, itemMinH, itemHintH);
            for (int i = 0; i < cell.rowSpan; ++i) {
                int r = cell.row + i;
                if (!rowHasItem[r]) {
                    rowTracks[r].policy = pol.VerticalPolicy;
                    rowHasItem[r] = true;
                } else {
                    rowTracks[r].policy = combineTrackPolicy(rowTracks[r].policy, pol.VerticalPolicy);
                }
                if (rowStretches[r] == 0) {
                    rowTracks[r].stretch = std::max(rowTracks[r].stretch, std::max(1, pol.VerticalStretch));
                }
            }
        }
    }

    for (int c = 0; c < myColCount; ++c) {
        if (colTracks[c].stretch <= 0) colTracks[c].stretch = 1;
        if (colTracks[c].policy == SizePolicy::Fixed) colTracks[c].maxSize = colTracks[c].sizeHint;
    }
    for (int r = 0; r < myRowCount; ++r) {
        if (rowTracks[r].stretch <= 0) rowTracks[r].stretch = 1;
        if (rowTracks[r].policy == SizePolicy::Fixed) rowTracks[r].maxSize = rowTracks[r].sizeHint;
    }

    solveLayout1D(colTracks, rect.left(), rect.width(), myHSpacing);
    solveLayout1D(rowTracks, rect.top(), rect.height(), myVSpacing);

    for (const Cell& cell : cells) {
        if (cell.item->isEmpty() || cell.item->isSpacer()) continue;

        int x = colTracks[cell.col].finalPos;
        int y = rowTracks[cell.row].finalPos;
        const Layout1DItem& lastCol = colTracks[cell.col + cell.colSpan - 1];
        const Layout1DItem& lastRow = rowTracks[cell.row + cell.rowSpan - 1];
        int w = (lastCol.finalPos + lastCol.finalSize) - x;
        int h = (lastRow.finalPos + lastRow.finalSize) - y;

        SizePolicy pol = cell.item->sizePolicy();
        Size hintS = cell.item->sizeHint();
        Size maxS = cell.item->maximumSize();

        if (pol.HorizontalPolicy == SizePolicy::Fixed && hintS.isValid()) {
            w = std::min(w, hintS.width);
        } else if (maxS.width > 0 && w > maxS.width) {
            w = maxS.width;
        }

        if (pol.VerticalPolicy == SizePolicy::Fixed && hintS.isValid()) {
            h = std::min(h, hintS.height);
        } else if (maxS.height > 0 && h > maxS.height) {
            h = maxS.height;
        }

        cell.item->setGeometry(Rect(x, y, w, h));
    }
}

pplib::grafix::Size GridLayout::sizeHint() const
{
    if (myRowCount == 0 || myColCount == 0 || cells.empty()) {
        const Margins& m = contentsMargins();
        return Size(m.left() + m.right(), m.top() + m.bottom());
    }

    std::vector<Layout1DItem> colTracks(myColCount);
    std::vector<Layout1DItem> rowTracks(myRowCount);
    for (int c = 0; c < myColCount; ++c) {
        colTracks[c].minSize = (c < (int)colMinWidths.size()) ? colMinWidths[c] : 0;
        colTracks[c].sizeHint = colTracks[c].minSize;
    }
    for (int r = 0; r < myRowCount; ++r) {
        rowTracks[r].minSize = (r < (int)rowMinHeights.size()) ? rowMinHeights[r] : 0;
        rowTracks[r].sizeHint = rowTracks[r].minSize;
    }

    for (const Cell& cell : cells) {
        if (cell.item->isEmpty()) continue;
        Size hintS = cell.item->sizeHint();
        Size minS = cell.item->minimumSize();
        int hw = hintS.isValid() ? hintS.width : (minS.isValid() ? minS.width : 0);
        int hh = hintS.isValid() ? hintS.height : (minS.isValid() ? minS.height : 0);
        if (cell.colSpan == 1) colTracks[cell.col].sizeHint = std::max(colTracks[cell.col].sizeHint, hw);
        if (cell.rowSpan == 1) rowTracks[cell.row].sizeHint = std::max(rowTracks[cell.row].sizeHint, hh);
    }
    for (const Cell& cell : cells) {
        if (cell.item->isEmpty()) continue;
        Size hintS = cell.item->sizeHint();
        Size minS = cell.item->minimumSize();
        int hw = hintS.isValid() ? hintS.width : (minS.isValid() ? minS.width : 0);
        int hh = hintS.isValid() ? hintS.height : (minS.isValid() ? minS.height : 0);
        if (cell.colSpan > 1) distributeSpanRequirement(colTracks, cell.col, cell.colSpan, myHSpacing, 0, hw);
        if (cell.rowSpan > 1) distributeSpanRequirement(rowTracks, cell.row, cell.rowSpan, myVSpacing, 0, hh);
    }

    int totalW = (myColCount > 1) ? myHSpacing * (myColCount - 1) : 0;
    for (int c = 0; c < myColCount; ++c)
        totalW += colTracks[c].sizeHint;
    int totalH = (myRowCount > 1) ? myVSpacing * (myRowCount - 1) : 0;
    for (int r = 0; r < myRowCount; ++r)
        totalH += rowTracks[r].sizeHint;

    const Margins& m = contentsMargins();
    return Size(totalW + m.left() + m.right(), totalH + m.top() + m.bottom());
}

pplib::grafix::Size GridLayout::minimumSize() const
{
    if (myRowCount == 0 || myColCount == 0 || cells.empty()) {
        const Margins& m = contentsMargins();
        return Size(m.left() + m.right(), m.top() + m.bottom());
    }

    std::vector<Layout1DItem> colTracks(myColCount);
    std::vector<Layout1DItem> rowTracks(myRowCount);
    for (int c = 0; c < myColCount; ++c) {
        colTracks[c].minSize = (c < (int)colMinWidths.size()) ? colMinWidths[c] : 0;
    }
    for (int r = 0; r < myRowCount; ++r) {
        rowTracks[r].minSize = (r < (int)rowMinHeights.size()) ? rowMinHeights[r] : 0;
    }

    for (const Cell& cell : cells) {
        if (cell.item->isEmpty()) continue;
        Size minS = cell.item->minimumSize();
        int mw = minS.isValid() ? minS.width : 0;
        int mh = minS.isValid() ? minS.height : 0;
        if (cell.colSpan == 1) colTracks[cell.col].minSize = std::max(colTracks[cell.col].minSize, mw);
        if (cell.rowSpan == 1) rowTracks[cell.row].minSize = std::max(rowTracks[cell.row].minSize, mh);
    }
    for (const Cell& cell : cells) {
        if (cell.item->isEmpty()) continue;
        Size minS = cell.item->minimumSize();
        int mw = minS.isValid() ? minS.width : 0;
        int mh = minS.isValid() ? minS.height : 0;
        if (cell.colSpan > 1) distributeSpanRequirement(colTracks, cell.col, cell.colSpan, myHSpacing, mw, 0);
        if (cell.rowSpan > 1) distributeSpanRequirement(rowTracks, cell.row, cell.rowSpan, myVSpacing, mh, 0);
    }

    int totalW = (myColCount > 1) ? myHSpacing * (myColCount - 1) : 0;
    for (int c = 0; c < myColCount; ++c)
        totalW += colTracks[c].minSize;
    int totalH = (myRowCount > 1) ? myVSpacing * (myRowCount - 1) : 0;
    for (int r = 0; r < myRowCount; ++r)
        totalH += rowTracks[r].minSize;

    const Margins& m = contentsMargins();
    return Size(totalW + m.left() + m.right(), totalH + m.top() + m.bottom());
}

pplib::grafix::Size GridLayout::maximumSize() const
{
    const Margins& m = contentsMargins();
    return Size(65535 + m.left() + m.right(), 65535 + m.top() + m.bottom());
}

} // namespace ppltk
