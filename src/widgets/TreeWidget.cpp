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
#include "ppltk/treewidget.h"

#include <algorithm>

namespace ppltk
{

using namespace pplib;
using namespace pplib::grafix;

static const int SB_THICKNESS = 19;
static const int DEFAULT_COLUMN_WIDTH = 150;
static const int MIN_COLUMN_WIDTH = 24;
static const int HEADER_EXTRA_HEIGHT = 4;
static const int INDICATOR_BOX_SIZE = 9;
static const int ICON_SPACING = 4;
static const int CELL_PADDING = 4;

// ============================================================================
// TreeWidgetItem
// ============================================================================

TreeWidgetItem::TreeWidgetItem(int type)
    : myType(type)
{
}

TreeWidgetItem::TreeWidgetItem(const pplib::String& text, int type)
    : myType(type)
{
    setText(0, text);
}

TreeWidgetItem::TreeWidgetItem(const std::list<pplib::String>& strings, int type)
    : myType(type)
{
    int col = 0;
    for (const auto& s : strings) {
        setText(col++, s);
    }
}

TreeWidgetItem::TreeWidgetItem(TreeWidget* parent, int type)
    : myType(type)
{
    if (parent) parent->addTopLevelItem(this);
}

TreeWidgetItem::TreeWidgetItem(TreeWidget* parent, const pplib::String& text, int type)
    : myType(type)
{
    setText(0, text);
    if (parent) parent->addTopLevelItem(this);
}

TreeWidgetItem::TreeWidgetItem(TreeWidget* parent, const std::list<pplib::String>& strings, int type)
    : myType(type)
{
    int col = 0;
    for (const auto& s : strings) {
        setText(col++, s);
    }
    if (parent) parent->addTopLevelItem(this);
}

TreeWidgetItem::TreeWidgetItem(TreeWidgetItem* parent, int type)
    : myType(type)
{
    if (parent) parent->addChild(this);
}

TreeWidgetItem::TreeWidgetItem(TreeWidgetItem* parent, const pplib::String& text, int type)
    : myType(type)
{
    setText(0, text);
    if (parent) parent->addChild(this);
}

TreeWidgetItem::TreeWidgetItem(TreeWidgetItem* parent, const std::list<pplib::String>& strings, int type)
    : myType(type)
{
    int col = 0;
    for (const auto& s : strings) {
        setText(col++, s);
    }
    if (parent) parent->addChild(this);
}

TreeWidgetItem::~TreeWidgetItem()
{
    TreeWidget* tree = myTreeWidget;
    if (tree) {
        tree->onItemDestroyed(this);
    }

    if (myParent) {
        auto& siblings = myParent->myChildren;
        siblings.erase(std::remove(siblings.begin(), siblings.end(), this), siblings.end());
        myParent = nullptr;
    } else if (tree) {
        auto& top = tree->topLevelItems;
        top.erase(std::remove(top.begin(), top.end(), this), top.end());
    }

    // Delete children while preventing them from calling back into this parent
    std::vector<TreeWidgetItem*> childrenCopy = std::move(myChildren);
    myChildren.clear();
    for (TreeWidgetItem* child : childrenCopy) {
        child->myParent = nullptr;
        delete child;
    }

    if (tree) {
        tree->rebuildVisibleRows();
        tree->updateScrollbars();
        tree->updateItemWidgets();
        tree->needsRedraw();
    }
}

void TreeWidgetItem::setTreeWidgetRecursive(TreeWidget* tree)
{
    myTreeWidget = tree;
    for (TreeWidgetItem* child : myChildren) {
        child->setTreeWidgetRecursive(tree);
    }
}

void TreeWidgetItem::ensureColumn(int column)
{
    if (column < 0) return;
    if (static_cast<size_t>(column) >= myColumns.size()) {
        myColumns.resize(static_cast<size_t>(column) + 1);
    }
}

TreeWidget* TreeWidgetItem::treeWidget() const
{
    return myTreeWidget;
}

TreeWidgetItem* TreeWidgetItem::parent() const
{
    return myParent;
}

void TreeWidgetItem::addChild(TreeWidgetItem* child)
{
    if (!child || child == this) return;
    if (child->myParent) {
        child->myParent->removeChild(child);
    } else if (child->myTreeWidget) {
        auto& top = child->myTreeWidget->topLevelItems;
        top.erase(std::remove(top.begin(), top.end(), child), top.end());
    }
    child->myParent = this;
    child->setTreeWidgetRecursive(myTreeWidget);
    myChildren.push_back(child);
    if (myTreeWidget) {
        myTreeWidget->rebuildVisibleRows();
        myTreeWidget->updateScrollbars();
        myTreeWidget->updateItemWidgets();
        myTreeWidget->needsRedraw();
    }
}

void TreeWidgetItem::addChildren(const std::list<TreeWidgetItem*>& children)
{
    for (TreeWidgetItem* c : children) {
        addChild(c);
    }
}

void TreeWidgetItem::insertChild(int index, TreeWidgetItem* child)
{
    if (!child || child == this) return;
    if (child->myParent) {
        child->myParent->removeChild(child);
    } else if (child->myTreeWidget) {
        auto& top = child->myTreeWidget->topLevelItems;
        top.erase(std::remove(top.begin(), top.end(), child), top.end());
    }
    if (index < 0) index = 0;
    if (static_cast<size_t>(index) > myChildren.size()) index = static_cast<int>(myChildren.size());
    child->myParent = this;
    child->setTreeWidgetRecursive(myTreeWidget);
    myChildren.insert(myChildren.begin() + index, child);
    if (myTreeWidget) {
        myTreeWidget->rebuildVisibleRows();
        myTreeWidget->updateScrollbars();
        myTreeWidget->updateItemWidgets();
        myTreeWidget->needsRedraw();
    }
}

void TreeWidgetItem::removeChild(TreeWidgetItem* child)
{
    if (!child) return;
    auto it = std::find(myChildren.begin(), myChildren.end(), child);
    if (it == myChildren.end()) return;
    if (myTreeWidget) {
        myTreeWidget->hideItemWidgetsRecursive(child);
    }
    myChildren.erase(it);
    child->myParent = nullptr;
    child->setTreeWidgetRecursive(nullptr);
    if (myTreeWidget) {
        myTreeWidget->rebuildVisibleRows();
        myTreeWidget->updateScrollbars();
        myTreeWidget->updateItemWidgets();
        myTreeWidget->needsRedraw();
    }
}

TreeWidgetItem* TreeWidgetItem::takeChild(int index)
{
    if (index < 0 || static_cast<size_t>(index) >= myChildren.size()) return nullptr;
    TreeWidgetItem* child = myChildren[static_cast<size_t>(index)];
    if (myTreeWidget) {
        myTreeWidget->hideItemWidgetsRecursive(child);
    }
    myChildren.erase(myChildren.begin() + index);
    child->myParent = nullptr;
    child->setTreeWidgetRecursive(nullptr);
    if (myTreeWidget) {
        myTreeWidget->rebuildVisibleRows();
        myTreeWidget->updateScrollbars();
        myTreeWidget->updateItemWidgets();
        myTreeWidget->needsRedraw();
    }
    return child;
}

int TreeWidgetItem::childCount() const
{
    return static_cast<int>(myChildren.size());
}

TreeWidgetItem* TreeWidgetItem::child(int index) const
{
    if (index < 0 || static_cast<size_t>(index) >= myChildren.size()) return nullptr;
    return myChildren[static_cast<size_t>(index)];
}

int TreeWidgetItem::indexOfChild(TreeWidgetItem* child) const
{
    for (size_t i = 0; i < myChildren.size(); ++i) {
        if (myChildren[i] == child) return static_cast<int>(i);
    }
    return -1;
}

void TreeWidgetItem::setText(int column, const pplib::String& text)
{
    if (column < 0) return;
    ensureColumn(column);
    myColumns[static_cast<size_t>(column)].text = text;
    if (myTreeWidget) myTreeWidget->needsRedraw();
}

pplib::String TreeWidgetItem::text(int column) const
{
    if (column < 0 || static_cast<size_t>(column) >= myColumns.size()) return pplib::String();
    return myColumns[static_cast<size_t>(column)].text;
}

void TreeWidgetItem::setIcon(int column, const pplib::grafix::Drawable& icon)
{
    if (column < 0) return;
    ensureColumn(column);
    myColumns[static_cast<size_t>(column)].icon = icon;
    if (myTreeWidget) myTreeWidget->needsRedraw();
}

const pplib::grafix::Drawable& TreeWidgetItem::icon(int column) const
{
    static const pplib::grafix::Image emptyIcon;
    if (column < 0 || static_cast<size_t>(column) >= myColumns.size()) return emptyIcon;
    return myColumns[static_cast<size_t>(column)].icon;
}

void TreeWidgetItem::setTextColor(int column, const pplib::grafix::Color& color)
{
    if (column < 0) return;
    ensureColumn(column);
    myColumns[static_cast<size_t>(column)].textColor = color;
    myColumns[static_cast<size_t>(column)].hasTextColor = true;
    if (myTreeWidget) myTreeWidget->needsRedraw();
}

void TreeWidgetItem::setBackgroundColor(int column, const pplib::grafix::Color& color)
{
    if (column < 0) return;
    ensureColumn(column);
    myColumns[static_cast<size_t>(column)].backgroundColor = color;
    myColumns[static_cast<size_t>(column)].hasBackgroundColor = true;
    if (myTreeWidget) myTreeWidget->needsRedraw();
}

int TreeWidgetItem::columnCount() const
{
    return static_cast<int>(myColumns.size());
}

int TreeWidgetItem::type() const
{
    return myType;
}

void TreeWidgetItem::setExpanded(bool expand)
{
    if (myExpanded == expand) return;
    myExpanded = expand;
    if (myTreeWidget) {
        myTreeWidget->rebuildVisibleRows();
        myTreeWidget->updateScrollbars();
        myTreeWidget->updateItemWidgets();
        myTreeWidget->needsRedraw();
    }
}

bool TreeWidgetItem::isExpanded() const
{
    return myExpanded;
}

void TreeWidgetItem::setHidden(bool hide)
{
    if (myHidden == hide) return;
    myHidden = hide;
    if (myTreeWidget) {
        myTreeWidget->rebuildVisibleRows();
        myTreeWidget->updateScrollbars();
        myTreeWidget->updateItemWidgets();
        myTreeWidget->needsRedraw();
    }
}

bool TreeWidgetItem::isHidden() const
{
    return myHidden;
}

void TreeWidgetItem::setSelected(bool select)
{
    if (mySelected == select) return;
    mySelected = select;
    if (myTreeWidget) myTreeWidget->needsRedraw();
}

bool TreeWidgetItem::isSelected() const
{
    return mySelected;
}

void TreeWidgetItem::setDisabled(bool disabled)
{
    if (myDisabled == disabled) return;
    myDisabled = disabled;
    if (myTreeWidget) myTreeWidget->needsRedraw();
}

bool TreeWidgetItem::isDisabled() const
{
    return myDisabled;
}

void TreeWidgetItem::setChildIndicatorPolicy(ChildIndicatorPolicy policy)
{
    myIndicatorPolicy = policy;
    if (myTreeWidget) myTreeWidget->needsRedraw();
}

TreeWidgetItem::ChildIndicatorPolicy TreeWidgetItem::childIndicatorPolicy() const
{
    return myIndicatorPolicy;
}

void TreeWidgetItem::setUserData(void* data)
{
    myUserData = data;
}

void* TreeWidgetItem::userData() const
{
    return myUserData;
}

// ============================================================================
// TreeWidget
// ============================================================================

TreeWidget::TreeWidget()
    : Frame(0, 0, 256, 192)
{
    init();
}

TreeWidget::TreeWidget(int x, int y, int width, int height)
    : Frame(x, y, width, height)
{
    init();
}

void TreeWidget::init()
{
    setName("TreeWidget");
    setUseOwnDrawbuffer(true);
    setFocusPolicy(StrongFocus);
    setClientOffset(2, 2, 2, 2);

    const WidgetStyle& style = GetWidgetStyle();
    setBackgroundColor(style.listBackgroundColor);

    columnWidths.resize(1, DEFAULT_COLUMN_WIDTH);
    headerLabels.resize(1, "1");

    vscroll = new Scrollbar(0, 0, SB_THICKNESS, height(), Scrollbar::Vertical);
    hscroll = new Scrollbar(0, 0, width(), SB_THICKNESS, Scrollbar::Horizontal);
    vscroll->setEventHandler(this);
    hscroll->setEventHandler(this);
    vscroll->setVisible(false);
    hscroll->setVisible(false);
    addChild(vscroll);
    addChild(hscroll);

    updateScrollbars();
}

TreeWidget::~TreeWidget()
{
    clear();
}

int TreeWidget::itemHeight()
{
    const WidgetStyle& style = GetWidgetStyle();
    int h = style.buttonFont.size() + 6;
    if (h < 20) h = 20;
    return h;
}

int TreeWidget::headerHeight() const
{
    if (myHeaderHidden) return 0;
    return itemHeight() + HEADER_EXTRA_HEIGHT;
}

int TreeWidget::totalColumnsWidth() const
{
    int total = 0;
    for (int col = 0; col < myColumnCount; ++col) {
        total += columnWidth(col);
    }
    return total;
}

int TreeWidget::viewportWidth() const
{
    int w = clientSize().width;
    if (vscroll && vscroll->isVisible()) w -= SB_THICKNESS;
    return w > 0 ? w : 0;
}

int TreeWidget::viewportHeight() const
{
    int h = clientSize().height - headerHeight();
    if (hscroll && hscroll->isVisible()) h -= SB_THICKNESS;
    return h > 0 ? h : 0;
}

int TreeWidget::visibleRowCountInViewport() const
{
    int ih = itemHeight();
    if (ih <= 0) return 0;
    return viewportHeight() / ih;
}

void TreeWidget::setColumnCount(int columns)
{
    if (columns < 1) columns = 1;
    myColumnCount = columns;
    int oldSize = static_cast<int>(columnWidths.size());
    columnWidths.resize(static_cast<size_t>(columns), DEFAULT_COLUMN_WIDTH);
    headerLabels.resize(static_cast<size_t>(columns));
    for (int i = oldSize; i < columns; ++i) {
        headerLabels[static_cast<size_t>(i)].setf("%d", i + 1);
    }
    updateScrollbars();
    updateItemWidgets();
    needsRedraw();
}

int TreeWidget::columnCount() const
{
    return myColumnCount;
}

void TreeWidget::setHeaderLabels(const std::list<pplib::String>& labels)
{
    if (static_cast<int>(labels.size()) > myColumnCount) {
        setColumnCount(static_cast<int>(labels.size()));
    }
    int col = 0;
    for (const auto& lbl : labels) {
        if (col < myColumnCount) {
            headerLabels[static_cast<size_t>(col)] = lbl;
        }
        ++col;
    }
    needsRedraw();
}

void TreeWidget::setHeaderLabel(const pplib::String& label)
{
    if (headerLabels.empty()) headerLabels.resize(1);
    headerLabels[0] = label;
    needsRedraw();
}

void TreeWidget::setHeaderHidden(bool hide)
{
    if (myHeaderHidden == hide) return;
    myHeaderHidden = hide;
    updateScrollbars();
    updateItemWidgets();
    needsRedraw();
}

bool TreeWidget::isHeaderHidden() const
{
    return myHeaderHidden;
}

void TreeWidget::setColumnWidth(int column, int width)
{
    if (column < 0 || column >= myColumnCount) return;
    if (width < MIN_COLUMN_WIDTH) width = MIN_COLUMN_WIDTH;
    columnWidths[static_cast<size_t>(column)] = width;
    updateScrollbars();
    updateItemWidgets();
    needsRedraw();
}

int TreeWidget::columnWidth(int column) const
{
    if (column < 0 || static_cast<size_t>(column) >= columnWidths.size()) return DEFAULT_COLUMN_WIDTH;
    return columnWidths[static_cast<size_t>(column)];
}

void TreeWidget::addTopLevelItem(TreeWidgetItem* item)
{
    if (!item) return;
    if (item->myParent) {
        item->myParent->removeChild(item);
    } else if (item->myTreeWidget && item->myTreeWidget != this) {
        auto& top = item->myTreeWidget->topLevelItems;
        top.erase(std::remove(top.begin(), top.end(), item), top.end());
    }
    item->myParent = nullptr;
    item->setTreeWidgetRecursive(this);
    topLevelItems.push_back(item);
    rebuildVisibleRows();
    updateScrollbars();
    updateItemWidgets();
    needsRedraw();
}

void TreeWidget::addTopLevelItems(const std::list<TreeWidgetItem*>& items)
{
    for (TreeWidgetItem* item : items) {
        addTopLevelItem(item);
    }
}

void TreeWidget::insertTopLevelItem(int index, TreeWidgetItem* item)
{
    if (!item) return;
    if (item->myParent) {
        item->myParent->removeChild(item);
    }
    if (index < 0) index = 0;
    if (static_cast<size_t>(index) > topLevelItems.size()) index = static_cast<int>(topLevelItems.size());
    item->myParent = nullptr;
    item->setTreeWidgetRecursive(this);
    topLevelItems.insert(topLevelItems.begin() + index, item);
    rebuildVisibleRows();
    updateScrollbars();
    updateItemWidgets();
    needsRedraw();
}

TreeWidgetItem* TreeWidget::takeTopLevelItem(int index)
{
    if (index < 0 || static_cast<size_t>(index) >= topLevelItems.size()) return nullptr;
    TreeWidgetItem* item = topLevelItems[static_cast<size_t>(index)];
    hideItemWidgetsRecursive(item);
    topLevelItems.erase(topLevelItems.begin() + index);
    item->setTreeWidgetRecursive(nullptr);
    if (myCurrentItem == item) myCurrentItem = nullptr;
    if (mouseOverItem == item) mouseOverItem = nullptr;
    rebuildVisibleRows();
    updateScrollbars();
    updateItemWidgets();
    needsRedraw();
    return item;
}

int TreeWidget::topLevelItemCount() const
{
    return static_cast<int>(topLevelItems.size());
}

TreeWidgetItem* TreeWidget::topLevelItem(int index) const
{
    if (index < 0 || static_cast<size_t>(index) >= topLevelItems.size()) return nullptr;
    return topLevelItems[static_cast<size_t>(index)];
}

int TreeWidget::indexOfTopLevelItem(TreeWidgetItem* item) const
{
    for (size_t i = 0; i < topLevelItems.size(); ++i) {
        if (topLevelItems[i] == item) return static_cast<int>(i);
    }
    return -1;
}

void TreeWidget::clear()
{
    myCurrentItem = nullptr;
    mouseOverItem = nullptr;
    visibleRows.clear();

    std::vector<TreeWidgetItem*> itemsCopy = std::move(topLevelItems);
    topLevelItems.clear();
    for (TreeWidgetItem* item : itemsCopy) {
        deleteItemWidgetsRecursive(item);
        item->setTreeWidgetRecursive(nullptr);
        delete item;
    }

    updateScrollbars();
    needsRedraw();
}

void TreeWidget::setRootIsDecorated(bool show)
{
    if (myRootIsDecorated == show) return;
    myRootIsDecorated = show;
    updateItemWidgets();
    needsRedraw();
}

bool TreeWidget::rootIsDecorated() const
{
    return myRootIsDecorated;
}

void TreeWidget::setIndentation(int indentation)
{
    if (indentation < 0) indentation = 0;
    myIndentation = indentation;
    updateItemWidgets();
    needsRedraw();
}

int TreeWidget::indentation() const
{
    return myIndentation;
}

void TreeWidget::setAlternatingRowColors(bool enable)
{
    myAlternatingRowColors = enable;
    needsRedraw();
}

bool TreeWidget::alternatingRowColors() const
{
    return myAlternatingRowColors;
}

void TreeWidget::setExpandedRecursive(TreeWidgetItem* item, bool expand, int maxDepth, int currentDepth)
{
    if (!item) return;
    if (maxDepth < 0 || currentDepth <= maxDepth) {
        item->myExpanded = expand;
    }
    for (TreeWidgetItem* child : item->myChildren) {
        setExpandedRecursive(child, expand, maxDepth, currentDepth + 1);
    }
}

void TreeWidget::expandItem(TreeWidgetItem* item)
{
    if (item) item->setExpanded(true);
}

void TreeWidget::collapseItem(TreeWidgetItem* item)
{
    if (item) item->setExpanded(false);
}

void TreeWidget::expandAll()
{
    for (TreeWidgetItem* item : topLevelItems) {
        setExpandedRecursive(item, true, -1, 0);
    }
    rebuildVisibleRows();
    updateScrollbars();
    updateItemWidgets();
    needsRedraw();
}

void TreeWidget::collapseAll()
{
    for (TreeWidgetItem* item : topLevelItems) {
        setExpandedRecursive(item, false, -1, 0);
    }
    rebuildVisibleRows();
    updateScrollbars();
    updateItemWidgets();
    needsRedraw();
}

void TreeWidget::expandToDepth(int depth)
{
    for (TreeWidgetItem* item : topLevelItems) {
        setExpandedRecursive(item, true, depth, 0);
    }
    rebuildVisibleRows();
    updateScrollbars();
    updateItemWidgets();
    needsRedraw();
}

TreeWidgetItem* TreeWidget::currentItem() const
{
    return myCurrentItem;
}

void TreeWidget::setCurrentItem(TreeWidgetItem* item)
{
    if (myCurrentItem == item) return;
    clearSelection();
    myCurrentItem = item;
    if (item) {
        item->mySelected = true;
        scrollToItem(item);
    }
    Event ev(Event::SelectionChanged);
    ev.setWidget(this);
    selectionChangedEvent(&ev);

    int rowIdx = findVisibleRowIndex(item);
    Event curEv(Event::CurrentChanged);
    curEv.setWidget(this);
    currentChanged(&curEv, rowIdx);

    needsRedraw();
}

int TreeWidget::currentColumn() const
{
    return myCurrentColumn;
}

static void collectSelectedRecursive(TreeWidgetItem* item, std::list<TreeWidgetItem*>& out)
{
    if (!item) return;
    if (item->isSelected()) out.push_back(item);
    for (int i = 0; i < item->childCount(); ++i) {
        collectSelectedRecursive(item->child(i), out);
    }
}

std::list<TreeWidgetItem*> TreeWidget::selectedItems() const
{
    std::list<TreeWidgetItem*> result;
    for (TreeWidgetItem* item : topLevelItems) {
        collectSelectedRecursive(item, result);
    }
    return result;
}

static void clearSelectionRecursive(TreeWidgetItem* item)
{
    if (!item) return;
    item->setSelected(false);
    for (int i = 0; i < item->childCount(); ++i) {
        clearSelectionRecursive(item->child(i));
    }
}

void TreeWidget::clearSelection()
{
    for (TreeWidgetItem* item : topLevelItems) {
        clearSelectionRecursive(item);
    }
    needsRedraw();
}

void TreeWidget::scrollToItem(TreeWidgetItem* item)
{
    if (!item || !vscroll) return;
    int idx = findVisibleRowIndex(item);
    if (idx < 0) return;
    int vis = visibleRowCountInViewport();
    if (vis <= 0) return;
    int pos = vscroll->position();
    if (idx < pos) {
        vscroll->setPosition(idx);
        updateItemWidgets();
    } else if (idx >= pos + vis) {
        vscroll->setPosition(idx - vis + 1);
        updateItemWidgets();
    }
}

void TreeWidget::setItemWidget(TreeWidgetItem* item, int column, Widget* widget)
{
    if (!item || column < 0 || column >= myColumnCount) return;
    item->ensureColumn(column);
    Widget* old = item->myColumns[static_cast<size_t>(column)].widget;
    if (old == widget) return;
    if (old) {
        removeChild(old);
        old->deleteLater();
    }
    item->myColumns[static_cast<size_t>(column)].widget = widget;
    if (widget) {
        widget->setVisible(false);
        addChild(widget);
    }
    updateItemWidgets();
    needsRedraw();
}

Widget* TreeWidget::itemWidget(TreeWidgetItem* item, int column) const
{
    if (!item || column < 0 || static_cast<size_t>(column) >= item->myColumns.size()) return nullptr;
    return item->myColumns[static_cast<size_t>(column)].widget;
}

void TreeWidget::removeItemWidget(TreeWidgetItem* item, int column)
{
    setItemWidget(item, column, nullptr);
}

void TreeWidget::hideItemWidgetsRecursive(TreeWidgetItem* item)
{
    if (!item) return;
    for (auto& col : item->myColumns) {
        if (col.widget) col.widget->setVisible(false);
    }
    for (TreeWidgetItem* c : item->myChildren) {
        hideItemWidgetsRecursive(c);
    }
}

void TreeWidget::deleteItemWidgetsRecursive(TreeWidgetItem* item)
{
    if (!item) return;
    for (auto& col : item->myColumns) {
        if (col.widget) {
            Widget* w = col.widget;
            col.widget = nullptr;
            removeChild(w);
            w->deleteLater();
        }
    }
    for (TreeWidgetItem* c : item->myChildren) {
        deleteItemWidgetsRecursive(c);
    }
}

void TreeWidget::onItemDestroyed(TreeWidgetItem* item)
{
    if (!item) return;
    if (myCurrentItem == item) myCurrentItem = nullptr;
    if (mouseOverItem == item) mouseOverItem = nullptr;
    for (auto& col : item->myColumns) {
        if (col.widget) {
            Widget* w = col.widget;
            col.widget = nullptr;
            removeChild(w);
            w->deleteLater();
        }
    }
}

void TreeWidget::rebuildVisibleRows()
{
    visibleRows.clear();
    for (TreeWidgetItem* item : topLevelItems) {
        collectVisibleRows(item, 0);
    }
}

void TreeWidget::collectVisibleRows(TreeWidgetItem* item, int depth)
{
    if (!item || item->isHidden()) return;
    visibleRows.push_back({ item, depth });
    if (item->isExpanded()) {
        for (TreeWidgetItem* child : item->myChildren) {
            collectVisibleRows(child, depth + 1);
        }
    }
}

void TreeWidget::updateScrollbars()
{
    if (!vscroll || !hscroll) return;
    Size cs = clientSize();
    int hh = headerHeight();
    int ih = itemHeight();
    int totalColsW = totalColumnsWidth();
    int totalRows = static_cast<int>(visibleRows.size());

    bool needV = false;
    bool needH = false;
    for (int pass = 0; pass < 2; ++pass) {
        int availW = cs.width - (needV ? SB_THICKNESS : 0);
        int availH = cs.height - hh - (needH ? SB_THICKNESS : 0);
        int visRows = (ih > 0 && availH > 0) ? (availH / ih) : 0;
        needV = (totalRows > visRows && visRows > 0) || (totalRows > 0 && availH < ih);
        needH = (totalColsW > availW && availW > 0);
    }

    int vH = cs.height - (needH ? SB_THICKNESS : 0);
    int hW = cs.width - (needV ? SB_THICKNESS : 0);
    if (vH < 0) vH = 0;
    if (hW < 0) hW = 0;

    vscroll->setPos(cs.width - SB_THICKNESS, 0);
    vscroll->Widget::setSize(SB_THICKNESS, vH);
    vscroll->setVisible(needV);

    hscroll->setPos(0, cs.height - SB_THICKNESS);
    hscroll->Widget::setSize(hW, SB_THICKNESS);
    hscroll->setVisible(needH);

    int visRows = (ih > 0) ? ((vH - hh) / ih) : 0;
    if (visRows < 1) visRows = 1;
    vscroll->setVisibleItems(visRows);
    vscroll->setSize(totalRows);

    hscroll->setVisibleItems(hW > 0 ? hW : 1);
    hscroll->setSize(totalColsW);
}

void TreeWidget::updateItemWidgets()
{
    // First hide all item widgets, then position and show only the ones in visible rows
    for (TreeWidgetItem* item : topLevelItems) {
        hideItemWidgetsRecursive(item);
    }

    int startRow = vscroll ? vscroll->position() : 0;
    int offsetX = hscroll ? hscroll->position() : 0;
    int hh = headerHeight();
    int ih = itemHeight();
    int vpW = viewportWidth();
    int vpH = viewportHeight();

    for (size_t i = static_cast<size_t>(startRow); i < visibleRows.size(); ++i) {
        int rowY = hh + static_cast<int>(i - static_cast<size_t>(startRow)) * ih;
        if (rowY >= hh + vpH) break;

        TreeWidgetItem* item = visibleRows[i].item;
        int depth = visibleRows[i].depth;
        int colX = -offsetX;

        for (int col = 0; col < myColumnCount; ++col) {
            int colW = columnWidth(col);
            Widget* w = itemWidget(item, col);
            if (w) {
                int x = colX + CELL_PADDING;
                int availW = colW - 2 * CELL_PADDING;
                if (col == 0) {
                    int indent = depth * myIndentation + (myRootIsDecorated ? myIndentation : 0);
                    x += indent;
                    availW -= indent;
                }
                if (availW > 4 && rowY + ih <= hh + vpH && x + availW > 0 && x < vpW) {
                    int clampedX = std::max(0, x);
                    int clampedW = std::min(x + availW, vpW) - clampedX;
                    if (clampedW > 0) {
                        w->setPos(clampedX, rowY + 1);
                        w->setSize(clampedW, ih - 2);
                        w->setVisible(true);
                    }
                }
            }
            colX += colW;
        }
    }
}

bool TreeWidget::hasIndicator(const TreeWidgetItem* item) const
{
    if (!item) return false;
    if (item->parent() == nullptr && !myRootIsDecorated) return false;
    switch (item->childIndicatorPolicy()) {
        case TreeWidgetItem::ChildIndicatorPolicy::ShowIndicator:
            return true;
        case TreeWidgetItem::ChildIndicatorPolicy::DontShowIndicator:
            return false;
        case TreeWidgetItem::ChildIndicatorPolicy::DontShowIndicatorWhenChildless:
            return item->childCount() > 0;
    }
    return false;
}

Rect TreeWidget::indicatorRect(int rowY, int depth) const
{
    int ih = itemHeight();
    int offsetX = hscroll ? hscroll->position() : 0;
    int indentStart = depth * myIndentation;
    int boxX = -offsetX + indentStart + (myIndentation - INDICATOR_BOX_SIZE) / 2;
    int boxY = rowY + (ih - INDICATOR_BOX_SIZE) / 2;
    return Rect(boxX, boxY, INDICATOR_BOX_SIZE, INDICATOR_BOX_SIZE);
}

int TreeWidget::findVisibleRowIndex(const TreeWidgetItem* item) const
{
    for (size_t i = 0; i < visibleRows.size(); ++i) {
        if (visibleRows[i].item == item) return static_cast<int>(i);
    }
    return -1;
}

int TreeWidget::columnAtX(int x) const
{
    int offsetX = hscroll ? hscroll->position() : 0;
    int colX = -offsetX;
    for (int col = 0; col < myColumnCount; ++col) {
        int colW = columnWidth(col);
        if (x >= colX && x < colX + colW) return col;
        colX += colW;
    }
    return -1;
}

int TreeWidget::headerDividerAtX(int x) const
{
    int offsetX = hscroll ? hscroll->position() : 0;
    int colX = -offsetX;
    for (int col = 0; col < myColumnCount; ++col) {
        colX += columnWidth(col);
        if (x >= colX - 4 && x <= colX + 4) return col;
    }
    return -1;
}

pplib::String TreeWidget::widgetType() const
{
    return pplib::String("TreeWidget");
}

Size TreeWidget::sizeHint() const
{
    return Size(256, 192);
}

Size TreeWidget::minimumSizeHint() const
{
    return Size(100, 80);
}

void TreeWidget::paint(Drawable& draw)
{
    Frame::paint(draw);
    const WidgetStyle& style = GetWidgetStyle();
    Drawable client = clientDrawable(draw);

    int vpW = viewportWidth();
    int vpH = viewportHeight();
    int hh = headerHeight();
    int ih = itemHeight();
    int offsetX = hscroll ? hscroll->position() : 0;

    Font myFont = style.buttonFont;
    myFont.setOrientation(Font::TOP);

    Color unevenColor = style.listBackgroundColor * 1.1f;
    Color selectionColor = style.inputSelectedBackgroundColor;
    Color mouseoverSelectionColor = style.inputSelectedBackgroundColor * 1.3f;
    Color mouseoverColor = style.listBackgroundColor * 1.7f;
    Color dividerColor = style.listBackgroundColor * 0.8f;
    Color headerBg = style.buttonBackgroundColor;
    Color headerBorderLight = style.frameBorderColorLight;
    Color headerBorderShadow = style.frameBorderColorShadow;

    // 1. Header
    if (!myHeaderHidden && hh > 0 && vpW > 0) {
        client.fillRect(0, 0, vpW - 1, hh - 1, headerBg);
        int colX = -offsetX;
        myFont.setColor(style.buttonFontColor);
        for (int col = 0; col < myColumnCount; ++col) {
            int colW = columnWidth(col);
            if (colX + colW > 0 && colX < vpW) {
                int drawX = std::max(0, colX);
                int drawW = std::min(colX + colW, vpW) - drawX;
                if (drawW > 0) {
                    Drawable cellDraw = client.getDrawable(Rect(drawX, 0, drawW, hh));
                    int textOffset = (colX < 0) ? colX : 0;
                    if (static_cast<size_t>(col) < headerLabels.size() && headerLabels[static_cast<size_t>(col)].notEmpty()) {
                        Size s = myFont.measure(WideString(headerLabels[static_cast<size_t>(col)]));
                        cellDraw.print(myFont, textOffset + CELL_PADDING, (hh - s.height) / 2, headerLabels[static_cast<size_t>(col)]);
                    }
                }
                int divX = colX + colW - 1;
                if (divX >= 0 && divX < vpW) {
                    client.line(divX, 2, divX, hh - 3, headerBorderShadow);
                }
            }
            colX += colW;
        }
        client.line(0, 0, vpW - 1, 0, headerBorderLight);
        client.line(0, hh - 1, vpW - 1, hh - 1, headerBorderShadow);
    }

    // 2. Rows
    int startRow = vscroll ? vscroll->position() : 0;
    int y = hh;
    for (size_t i = static_cast<size_t>(startRow); i < visibleRows.size(); ++i) {
        if (y >= hh + vpH) break;

        TreeWidgetItem* item = visibleRows[i].item;
        int depth = visibleRows[i].depth;

        bool isSel = item->isSelected() || item == myCurrentItem;
        bool isHover = (item == mouseOverItem);

        Color rowBg = style.listBackgroundColor;
        if (isHover && isSel) {
            rowBg = mouseoverSelectionColor;
        } else if (isHover) {
            rowBg = mouseoverColor;
        } else if (isSel) {
            rowBg = selectionColor;
        } else if (myAlternatingRowColors && (i & 1)) {
            rowBg = unevenColor;
        }

        if (vpW > 0) {
            client.fillRect(0, y, vpW - 1, y + ih - 1, rowBg);
        }

        int colX = -offsetX;
        for (int col = 0; col < myColumnCount; ++col) {
            int colW = columnWidth(col);
            if (colX + colW > 0 && colX < vpW) {
                int drawX = std::max(0, colX);
                int drawW = std::min(colX + colW, vpW) - drawX;
                if (drawW > 0) {
                    Drawable cellDraw = client.getDrawable(Rect(drawX, y, drawW, ih));
                    int relBase = (colX < 0) ? colX : 0;

                    // Optional per-cell background color (only when not selected/hovered)
                    if (!isSel && !isHover && static_cast<size_t>(col) < item->myColumns.size() &&
                        item->myColumns[static_cast<size_t>(col)].hasBackgroundColor) {
                        cellDraw.fillRect(0, 0, drawW - 1, ih - 1,
                                          item->myColumns[static_cast<size_t>(col)].backgroundColor);
                    }

                    int contentX = relBase + CELL_PADDING;
                    if (col == 0) {
                        int indent = depth * myIndentation + (myRootIsDecorated ? myIndentation : 0);
                        if (hasIndicator(item)) {
                            int boxX = relBase + depth * myIndentation + (myIndentation - INDICATOR_BOX_SIZE) / 2;
                            int boxY = (ih - INDICATOR_BOX_SIZE) / 2;
                            Color boxColor = style.labelFontColor;
                            cellDraw.drawRect(boxX, boxY, boxX + INDICATOR_BOX_SIZE - 1, boxY + INDICATOR_BOX_SIZE - 1, boxColor);
                            int midY = boxY + INDICATOR_BOX_SIZE / 2;
                            int midX = boxX + INDICATOR_BOX_SIZE / 2;
                            cellDraw.line(boxX + 2, midY, boxX + INDICATOR_BOX_SIZE - 3, midY, boxColor);
                            if (!item->isExpanded()) {
                                cellDraw.line(midX, boxY + 2, midX, boxY + INDICATOR_BOX_SIZE - 3, boxColor);
                            }
                        }
                        contentX = relBase + indent + CELL_PADDING;
                    }

                    // If no custom itemWidget is set in this cell, render icon + text
                    if (!itemWidget(item, col) && static_cast<size_t>(col) < item->myColumns.size()) {
                        const auto& colData = item->myColumns[static_cast<size_t>(col)];
                        if (!colData.icon.isEmpty()) {
                            int iconY = (ih - colData.icon.height()) / 2;
                            cellDraw.bltAlpha(colData.icon, contentX, iconY);
                            contentX += colData.icon.width() + ICON_SPACING;
                        }
                        if (colData.text.notEmpty()) {
                            if (item->isDisabled()) {
                                myFont.setColor(style.tabDisabledFontColor);
                            } else if (colData.hasTextColor && !isSel) {
                                myFont.setColor(colData.textColor);
                            } else {
                                myFont.setColor(style.labelFontColor);
                            }
                            Size s = myFont.measure(WideString(colData.text));
                            cellDraw.print(myFont, contentX, (ih - s.height) / 2, colData.text);
                        }
                    }
                }
            }
            colX += colW;
        }

        if (vpW > 0) {
            client.line(0, y + ih - 1, vpW - 1, y + ih - 1, dividerColor);
        }
        y += ih;
    }

    // Corner square when both scrollbars are visible
    if (vscroll && hscroll && vscroll->isVisible() && hscroll->isVisible()) {
        Size cs = clientSize();
        client.fillRect(cs.width - SB_THICKNESS, cs.height - SB_THICKNESS, cs.width - 1, cs.height - 1,
                        style.frameBackgroundColor);
    }
}

void TreeWidget::resizeEvent(ResizeEvent* event)
{
    updateScrollbars();
    updateItemWidgets();
    needsRedraw();
    Frame::resizeEvent(event);
}

void TreeWidget::valueChangedEvent(Event* event, int value)
{
    if (event->widget() == vscroll || event->widget() == hscroll) {
        updateItemWidgets();
        needsRedraw();
    } else {
        Frame::valueChangedEvent(event, value);
    }
}

void TreeWidget::mouseDownEvent(MouseEvent* event)
{
    if (event->widget() != this) {
        Frame::mouseDownEvent(event);
        return;
    }

    int hh = headerHeight();
    int vpW = viewportWidth();
    int vpH = viewportHeight();

    // Header column divider resize
    if (!myHeaderHidden && event->p.y >= 0 && event->p.y < hh && event->p.x < vpW) {
        int divCol = headerDividerAtX(event->p.x);
        if (divCol >= 0) {
            resizingColumn = divCol;
            resizeStartX = event->p.x;
            resizeStartWidth = columnWidth(divCol);
            GetWindowManager()->grabMouse(this);
            return;
        }
    }

    if (event->p.x >= 0 && event->p.x < vpW && event->p.y >= hh && event->p.y < hh + vpH) {
        int ih = itemHeight();
        int startRow = vscroll ? vscroll->position() : 0;
        size_t rowIdx = static_cast<size_t>(startRow + (event->p.y - hh) / ih);
        if (rowIdx < visibleRows.size()) {
            TreeWidgetItem* item = visibleRows[rowIdx].item;
            int depth = visibleRows[rowIdx].depth;
            int rowY = hh + static_cast<int>(rowIdx - static_cast<size_t>(startRow)) * ih;

            if (hasIndicator(item)) {
                Rect ind = indicatorRect(rowY, depth);
                // Slightly generous hit area around the indicator box
                if (event->p.x >= ind.left() - 3 && event->p.x < ind.left() + ind.width() + 3 &&
                    event->p.y >= ind.top() - 3 && event->p.y < ind.top() + ind.height() + 3) {
                    item->setExpanded(!item->isExpanded());
                    return;
                }
            }

            if (!item->isDisabled()) {
                int col = columnAtX(event->p.x);
                if (col >= 0) myCurrentColumn = col;
                setCurrentItem(item);
            }
        }
    }
    Frame::mouseDownEvent(event);
}

void TreeWidget::mouseUpEvent(MouseEvent* event)
{
    if (resizingColumn >= 0) {
        resizingColumn = -1;
        GetWindowManager()->releaseMouse(this);
    }
    Frame::mouseUpEvent(event);
}

void TreeWidget::mouseMoveEvent(MouseEvent* event)
{
    if (resizingColumn >= 0) {
        int delta = event->p.x - resizeStartX;
        setColumnWidth(resizingColumn, resizeStartWidth + delta);
        return;
    }

    int hh = headerHeight();
    int vpW = viewportWidth();
    int vpH = viewportHeight();

    if (event->widget() == this && event->p.x >= 0 && event->p.x < vpW && event->p.y >= hh && event->p.y < hh + vpH) {
        int ih = itemHeight();
        int startRow = vscroll ? vscroll->position() : 0;
        size_t rowIdx = static_cast<size_t>(startRow + (event->p.y - hh) / ih);
        TreeWidgetItem* hovered = (rowIdx < visibleRows.size()) ? visibleRows[rowIdx].item : nullptr;
        if (hovered != mouseOverItem) {
            mouseOverItem = hovered;
            needsRedraw();
        }
    } else if (mouseOverItem != nullptr) {
        mouseOverItem = nullptr;
        needsRedraw();
    }
    Frame::mouseMoveEvent(event);
}

void TreeWidget::mouseLeaveEvent(MouseEvent* event)
{
    if (mouseOverItem != nullptr) {
        mouseOverItem = nullptr;
        needsRedraw();
    }
    Frame::mouseLeaveEvent(event);
}

void TreeWidget::mouseDblClickEvent(MouseEvent* event)
{
    if (event->widget() == this) {
        int hh = headerHeight();
        int vpW = viewportWidth();
        int vpH = viewportHeight();
        if (event->p.x >= 0 && event->p.x < vpW && event->p.y >= hh && event->p.y < hh + vpH) {
            int ih = itemHeight();
            int startRow = vscroll ? vscroll->position() : 0;
            size_t rowIdx = static_cast<size_t>(startRow + (event->p.y - hh) / ih);
            if (rowIdx < visibleRows.size()) {
                TreeWidgetItem* item = visibleRows[rowIdx].item;
                if (item->childCount() > 0) {
                    item->setExpanded(!item->isExpanded());
                }
            }
        }
    }
    Frame::mouseDblClickEvent(event);
}

void TreeWidget::mouseWheelEvent(MouseEvent* event)
{
    if (vscroll && vscroll->isVisible()) {
        vscroll->mouseWheelEvent(event);
    }
}

void TreeWidget::keyDownEvent(KeyEvent* event)
{
    if (visibleRows.empty()) {
        Frame::keyDownEvent(event);
        return;
    }

    int curIdx = findVisibleRowIndex(myCurrentItem);
    if (event->key == KeyEvent::KEY_DOWN) {
        int nextIdx = (curIdx < 0) ? 0 : std::min(curIdx + 1, static_cast<int>(visibleRows.size()) - 1);
        setCurrentItem(visibleRows[static_cast<size_t>(nextIdx)].item);
        event->accept();
        return;
    } else if (event->key == KeyEvent::KEY_UP) {
        int prevIdx = (curIdx < 0) ? 0 : std::max(curIdx - 1, 0);
        setCurrentItem(visibleRows[static_cast<size_t>(prevIdx)].item);
        event->accept();
        return;
    } else if (event->key == KeyEvent::KEY_RIGHT && myCurrentItem) {
        if (myCurrentItem->childCount() > 0) {
            if (!myCurrentItem->isExpanded()) {
                myCurrentItem->setExpanded(true);
            } else {
                setCurrentItem(myCurrentItem->child(0));
            }
        }
        event->accept();
        return;
    } else if (event->key == KeyEvent::KEY_LEFT && myCurrentItem) {
        if (myCurrentItem->isExpanded() && myCurrentItem->childCount() > 0) {
            myCurrentItem->setExpanded(false);
        } else if (myCurrentItem->parent()) {
            setCurrentItem(myCurrentItem->parent());
        }
        event->accept();
        return;
    }
    Frame::keyDownEvent(event);
}

void TreeWidget::lostFocusEvent(FocusEvent* event)
{
    if (resizingColumn >= 0) {
        resizingColumn = -1;
        GetWindowManager()->releaseMouse(this);
    }
    Widget* new_widget = event->newWidget();
    if (new_widget && (new_widget == this || new_widget->isChildOf(this))) {
        event->accept(false);
        return;
    }
    event->accept(true);
    FocusEvent new_event(Event::FocusOut, this, new_widget);
    Frame::lostFocusEvent(&new_event);
}

} // namespace ppltk
