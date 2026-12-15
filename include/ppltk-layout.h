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
#ifndef _PPLTK_LAYOUT_INCLUDE
#define _PPLTK_LAYOUT_INCLUDE

#include <pplib/types/string.h>
#include <pplib/grafix/rect.h>
#include <pplib/grafix/size.h>

#include <list>
#include <vector>

namespace ppltk
{

class Widget;
class Layout;

class Margins
{
private:
    int _left, _right, _top, _bottom;

public:
    Margins();
    Margins(int left, int top, int right, int bottom);
    int left() const;
    int right() const;
    int top() const;
    int bottom() const;
    bool isNull() const;

    void set(int left, int top, int right, int bottom);
    void setLeft(int left);
    void setRight(int right);
    void setTop(int top);
    void setBottom(int bottom);
    Margins& operator*=(int factor);
    Margins& operator*=(float factor);
    Margins& operator+=(const Margins& other);
    Margins& operator+=(int value);
    Margins& operator-=(const Margins& other);
    Margins& operator-=(int value);
    Margins& operator/=(int divisor);
    Margins& operator/=(float divisor);
};

bool operator!=(const Margins& m1, const Margins& m2);
bool operator==(const Margins& m1, const Margins& m2);
Margins operator*(const Margins& margins, int factor);
Margins operator*(int factor, const Margins& margins);
Margins operator*(const Margins& margins, float factor);
Margins operator*(float factor, const Margins& margins);
Margins operator+(const Margins& m1, const Margins& m2);
Margins operator+(const Margins& m1, int value);
Margins operator+(int value, const Margins& m1);
Margins operator-(const Margins& m1, const Margins& m2);
Margins operator-(const Margins& lhs, int rhs);
Margins operator/(const Margins& margins, int divisor);
Margins operator/(const Margins& margins, float divisor);
Margins operator|(const Margins& m1, const Margins& m2);

class LayoutItem
{
public:
    virtual ~LayoutItem() = default;

    virtual pplib::grafix::Size sizeHint() const = 0;
    virtual pplib::grafix::Size minimumSize() const = 0;
    virtual pplib::grafix::Size maximumSize() const = 0;
    virtual SizePolicy sizePolicy() const = 0;
    virtual void setGeometry(const pplib::grafix::Rect& rect) = 0;
    virtual bool isEmpty() const;

    virtual Widget* widget() const;
    virtual Layout* layout() const;
    virtual bool isSpacer() const;
};

class WidgetItem : public LayoutItem
{
private:
    Widget* myWidget;

public:
    explicit WidgetItem(Widget* widget);
    ~WidgetItem() override = default;

    pplib::grafix::Size sizeHint() const override;
    pplib::grafix::Size minimumSize() const override;
    pplib::grafix::Size maximumSize() const override;
    SizePolicy sizePolicy() const override;
    void setGeometry(const pplib::grafix::Rect& rect) override;
    Widget* widget() const override;
};

class SpacerItem : public LayoutItem
{
public:
    int width;
    int height;
    SizePolicy::Policy hPolicy;
    SizePolicy::Policy vPolicy;
    int hStretch;
    int vStretch;

    SpacerItem();
    SpacerItem(int size);
    SpacerItem(int width, int height, SizePolicy::Policy hPolicy = SizePolicy::Fixed, SizePolicy::Policy vPolicy = SizePolicy::Fixed,
               int hStretch = 1, int vStretch = 1);
    ~SpacerItem() override = default;

    pplib::grafix::Size sizeHint() const override;
    pplib::grafix::Size minimumSize() const override;
    pplib::grafix::Size maximumSize() const override;
    SizePolicy sizePolicy() const override;
    void setGeometry(const pplib::grafix::Rect& rect) override;
    bool isSpacer() const override;
};

class Layout : public LayoutItem
{
    friend class Widget;

private:
    Widget* myParent;
    Margins myMargins;
    bool isValid;

protected:
    virtual void attachWidgetsToParent(Widget* parent) = 0;

public:
    Layout(Widget* parent = nullptr);
    ~Layout() override;
    Widget* parent() const;
    void setParentWidget(Widget* parent);

    void setContentsMargins(int left, int top, int right, int bottom);
    void setContentsMargins(const Margins& margins);
    const Margins& contentsMargins() const;
    void invalidate();
    void recalculate();

    virtual void update(const pplib::grafix::Rect& rect) = 0;
    virtual int count() const = 0;

    SizePolicy sizePolicy() const override;
    void setGeometry(const pplib::grafix::Rect& rect) override;
    Layout* layout() const override;
};

class BoxLayout : public Layout
{
public:
    enum class Direction
    {
        LeftToRight = 0,
        TopToBottom = 2
    };

private:
    std::vector<LayoutItem*> item_list;
    Direction myDirection;
    int mySpacing;

protected:
    void attachWidgetsToParent(Widget* parent) override;

public:
    BoxLayout(Direction dir, Widget* parent = nullptr);
    ~BoxLayout() override;
    void addItem(LayoutItem* item);
    void addWidget(Widget* widget);
    void addLayout(Layout* layout);
    void addSpacing(int size);
    void addStretch(int stretch = 1);
    void addSpacer(SpacerItem* spacer);

    void setSpacing(int spacing);
    int spacing() const;
    Direction direction() const;
    int count() const override;
    void update(const pplib::grafix::Rect& rect) override;
    pplib::grafix::Size sizeHint() const override;
    pplib::grafix::Size maximumSize() const override;
    pplib::grafix::Size minimumSize() const override;
};

class HBoxLayout : public BoxLayout
{
public:
    HBoxLayout();
    HBoxLayout(Widget* parent);
    ~HBoxLayout() override;
};

class VBoxLayout : public BoxLayout
{
public:
    VBoxLayout();
    VBoxLayout(Widget* parent);
    ~VBoxLayout() override;
};

class GridLayout : public Layout
{
    friend class FormLayout;

private:
    struct Cell
    {
        LayoutItem* item;
        int row;
        int col;
        int rowSpan;
        int colSpan;
    };

    std::vector<Cell> cells;
    std::vector<int> rowStretches;
    std::vector<int> colStretches;
    std::vector<int> rowMinHeights;
    std::vector<int> colMinWidths;
    int myHSpacing;
    int myVSpacing;
    int myRowCount;
    int myColCount;

    void ensureRowSize(int row);
    void ensureColSize(int col);

protected:
    void attachWidgetsToParent(Widget* parent) override;

public:
    GridLayout();
    GridLayout(Widget* parent);
    ~GridLayout() override;

    void addItem(LayoutItem* item, int row, int col, int rowSpan = 1, int colSpan = 1);
    void addWidget(Widget* widget, int row, int col, int rowSpan = 1, int colSpan = 1);
    void addLayout(Layout* layout, int row, int col, int rowSpan = 1, int colSpan = 1);

    void setHorizontalSpacing(int spacing);
    int horizontalSpacing() const;
    void setVerticalSpacing(int spacing);
    int verticalSpacing() const;
    void setSpacing(int spacing);

    void setRowStretch(int row, int stretch);
    int rowStretch(int row) const;
    void setColumnStretch(int col, int stretch);
    int columnStretch(int col) const;

    void setRowMinimumHeight(int row, int minHeight);
    int rowMinimumHeight(int row) const;
    void setColumnMinimumWidth(int col, int minWidth);
    int columnMinimumWidth(int col) const;

    int rowCount() const;
    int columnCount() const;

    int count() const override;
    void update(const pplib::grafix::Rect& rect) override;
    pplib::grafix::Size sizeHint() const override;
    pplib::grafix::Size maximumSize() const override;
    pplib::grafix::Size minimumSize() const override;
};

class FormLayout : public Layout
{
private:
    GridLayout myGrid;

protected:
    void attachWidgetsToParent(Widget* parent) override;

public:
    FormLayout();
    FormLayout(Widget* parent);
    ~FormLayout() override;

    void addRow(Widget* label, Widget* field);
    void addRow(Widget* label, Layout* field);
    void addRow(LayoutItem* label, LayoutItem* field);
    void setHorizontalSpacing(int spacing);
    void setVerticalSpacing(int spacing);
    void setSpacing(int spacing);
    int rowCount() const;

    void update(const pplib::grafix::Rect& rect) override;
    int count() const override;
    pplib::grafix::Size sizeHint() const override;
    pplib::grafix::Size maximumSize() const override;
    pplib::grafix::Size minimumSize() const override;
};

} // namespace ppltk

#endif
