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
 * ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE
 * LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
 * CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
 * SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
 * INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN
 * CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
 * ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF
 * THE POSSIBILITY OF SUCH DAMAGE.
 *******************************************************************************/

#ifndef _PPLTK_TREEWIDGET_H_
#define _PPLTK_TREEWIDGET_H_

#include <list>
#include <vector>
#include <pplib/types/string.h>
#include <pplib/grafix/color.h>
#include <pplib/grafix/image.h>
#include <pplib/grafix/size.h>
#include <ppltk/widget.h>
#include <ppltk/events.h>

namespace ppltk
{

class Frame;
class Scrollbar;
class TreeWidget;

class TreeWidgetItem
{
    friend class TreeWidget;

public:
    enum class ChildIndicatorPolicy
    {
        ShowIndicator = 0,
        DontShowIndicator,
        DontShowIndicatorWhenChildless
    };

    enum ItemType
    {
        Type = 0,
        UserType = 1000
    };

private:
    struct ColumnData
    {
        pplib::String text;
        pplib::grafix::Image icon;
        Widget* widget = nullptr;
        pplib::grafix::Color textColor;
        pplib::grafix::Color backgroundColor;
        bool hasTextColor = false;
        bool hasBackgroundColor = false;
    };

    TreeWidget* myTreeWidget = nullptr;
    TreeWidgetItem* myParent = nullptr;
    std::vector<TreeWidgetItem*> myChildren;
    std::vector<ColumnData> myColumns;
    int myType = Type;
    bool myExpanded = false;
    bool myHidden = false;
    bool mySelected = false;
    bool myDisabled = false;
    ChildIndicatorPolicy myIndicatorPolicy = ChildIndicatorPolicy::DontShowIndicatorWhenChildless;
    void* myUserData = nullptr;

    void setTreeWidgetRecursive(TreeWidget* tree);
    void ensureColumn(int column);

public:
    explicit TreeWidgetItem(int type = Type);
    explicit TreeWidgetItem(const pplib::String& text, int type = Type);
    explicit TreeWidgetItem(const std::list<pplib::String>& strings, int type = Type);
    explicit TreeWidgetItem(TreeWidget* parent, int type = Type);
    TreeWidgetItem(TreeWidget* parent, const pplib::String& text, int type = Type);
    TreeWidgetItem(TreeWidget* parent, const std::list<pplib::String>& strings, int type = Type);
    explicit TreeWidgetItem(TreeWidgetItem* parent, int type = Type);
    TreeWidgetItem(TreeWidgetItem* parent, const pplib::String& text, int type = Type);
    TreeWidgetItem(TreeWidgetItem* parent, const std::list<pplib::String>& strings, int type = Type);
    virtual ~TreeWidgetItem();

    TreeWidget* treeWidget() const;
    TreeWidgetItem* parent() const;

    void addChild(TreeWidgetItem* child);
    void addChildren(const std::list<TreeWidgetItem*>& children);
    void insertChild(int index, TreeWidgetItem* child);
    void removeChild(TreeWidgetItem* child);
    TreeWidgetItem* takeChild(int index);
    int childCount() const;
    TreeWidgetItem* child(int index) const;
    int indexOfChild(TreeWidgetItem* child) const;

    void setText(int column, const pplib::String& text);
    pplib::String text(int column) const;
    void setIcon(int column, const pplib::grafix::Drawable& icon);
    const pplib::grafix::Drawable& icon(int column) const;
    void setTextColor(int column, const pplib::grafix::Color& color);
    void setBackgroundColor(int column, const pplib::grafix::Color& color);
    int columnCount() const;
    int type() const;

    void setExpanded(bool expand);
    bool isExpanded() const;
    void setHidden(bool hide);
    bool isHidden() const;
    void setSelected(bool select);
    bool isSelected() const;
    void setDisabled(bool disabled);
    bool isDisabled() const;

    void setChildIndicatorPolicy(ChildIndicatorPolicy policy);
    ChildIndicatorPolicy childIndicatorPolicy() const;

    void setUserData(void* data);
    void* userData() const;
};

class TreeWidget : public Frame
{
    friend class TreeWidgetItem;

private:
    struct VisibleRow
    {
        TreeWidgetItem* item = nullptr;
        int depth = 0;
    };

    Scrollbar* vscroll = nullptr;
    Scrollbar* hscroll = nullptr;
    std::vector<TreeWidgetItem*> topLevelItems;
    std::vector<VisibleRow> visibleRows;
    std::vector<pplib::String> headerLabels;
    std::vector<int> columnWidths;

    int myColumnCount = 1;
    int myIndentation = 20;
    bool myRootIsDecorated = true;
    bool myHeaderHidden = false;
    bool myAlternatingRowColors = true;

    TreeWidgetItem* myCurrentItem = nullptr;
    int myCurrentColumn = 0;
    TreeWidgetItem* mouseOverItem = nullptr;

    int resizingColumn = -1;
    int resizeStartX = 0;
    int resizeStartWidth = 0;

    void init();
    void rebuildVisibleRows();
    void collectVisibleRows(TreeWidgetItem* item, int depth);
    void updateScrollbars();
    void updateItemWidgets();
    void hideItemWidgetsRecursive(TreeWidgetItem* item);
    void deleteItemWidgetsRecursive(TreeWidgetItem* item);
    void onItemDestroyed(TreeWidgetItem* item);

    int headerHeight() const;
    int totalColumnsWidth() const;
    int viewportWidth() const;
    int viewportHeight() const;
    int visibleRowCountInViewport() const;
    int findVisibleRowIndex(const TreeWidgetItem* item) const;
    int columnAtX(int x) const;
    int headerDividerAtX(int x) const;
    bool hasIndicator(const TreeWidgetItem* item) const;
    pplib::grafix::Rect indicatorRect(int rowY, int depth) const;
    void setExpandedRecursive(TreeWidgetItem* item, bool expand, int maxDepth, int currentDepth);

public:
    TreeWidget();
    TreeWidget(int x, int y, int width, int height);
    ~TreeWidget() override;

    void setColumnCount(int columns);
    int columnCount() const;
    void setHeaderLabels(const std::list<pplib::String>& labels);
    void setHeaderLabel(const pplib::String& label);
    void setHeaderHidden(bool hide);
    bool isHeaderHidden() const;
    void setColumnWidth(int column, int width);
    int columnWidth(int column) const;

    void addTopLevelItem(TreeWidgetItem* item);
    void addTopLevelItems(const std::list<TreeWidgetItem*>& items);
    void insertTopLevelItem(int index, TreeWidgetItem* item);
    TreeWidgetItem* takeTopLevelItem(int index);
    int topLevelItemCount() const;
    TreeWidgetItem* topLevelItem(int index) const;
    int indexOfTopLevelItem(TreeWidgetItem* item) const;
    void clear();

    void setRootIsDecorated(bool show);
    bool rootIsDecorated() const;
    void setIndentation(int indentation);
    int indentation() const;
    void setAlternatingRowColors(bool enable);
    bool alternatingRowColors() const;
    static int itemHeight();

    void expandItem(TreeWidgetItem* item);
    void collapseItem(TreeWidgetItem* item);
    void expandAll();
    void collapseAll();
    void expandToDepth(int depth);

    TreeWidgetItem* currentItem() const;
    void setCurrentItem(TreeWidgetItem* item);
    int currentColumn() const;
    std::list<TreeWidgetItem*> selectedItems() const;
    void clearSelection();
    void scrollToItem(TreeWidgetItem* item);

    void setItemWidget(TreeWidgetItem* item, int column, Widget* widget);
    Widget* itemWidget(TreeWidgetItem* item, int column) const;
    void removeItemWidget(TreeWidgetItem* item, int column);

    pplib::String widgetType() const override;
    pplib::grafix::Size sizeHint() const override;
    pplib::grafix::Size minimumSizeHint() const override;
    void paint(pplib::grafix::Drawable& draw) override;
    void resizeEvent(ResizeEvent* event) override;
    void mouseDownEvent(MouseEvent* event) override;
    void mouseUpEvent(MouseEvent* event) override;
    void mouseMoveEvent(MouseEvent* event) override;
    void mouseLeaveEvent(MouseEvent* event) override;
    void mouseDblClickEvent(MouseEvent* event) override;
    void mouseWheelEvent(MouseEvent* event) override;
    void keyDownEvent(KeyEvent* event) override;
    void valueChangedEvent(Event* event, int value) override;
    void lostFocusEvent(FocusEvent* event) override;
};

} // namespace ppltk

#endif // _PPLTK_TREEWIDGET_H_