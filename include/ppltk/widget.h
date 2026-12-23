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

#ifndef _PPLTK_WIDGET_H
#define _PPLTK_WIDGET_H

#include <list>
#include <pplib/grafix/size.h>
#include <pplib/grafix/point.h>
#include <pplib/grafix/rect.h>
#include <pplib/grafix/image.h>
#include <pplib/grafix/color.h>
#include <pplib/grafix/rgbformat.h>

#include "ppltk/eventhandler.h"
#include "ppltk/sizepolicy.h"

using namespace pplib;
using namespace pplib::grafix;

namespace ppltk
{

class Layout;

class LayoutParameters
{
public:
    Layout* myLayout;
    bool isValid;

    LayoutParameters()
    {
        isValid = true;
        myLayout = nullptr;
    }
};

class Widget : public EventHandler
{
    friend class WindowManager;

private:
    Widget* parent;
    LayoutParameters layoutParams;

    Image drawbuffer;
    SizePolicy mySizePolicy;
    // Surface		*surface;
    RGBFormat format;
    Point p;
    Size s;
    Size MaxSize, MinSize;
    struct ClientOffset
    {
        int left = 0;
        int top = 0;
        int right = 0;
        int bottom = 0;
    } myClientOffset;
    std::list<Widget*> childs;
    uint32_t lockcount;
    bool visible;
    bool enabled;
    bool needsredraw;
    bool child_needsredraw;
    bool topMost;
    bool transparent;
    bool deleteRequested;
    bool modal;
    bool use_own_drawbuffer;
    bool depug_paint;
    bool myEnterAdvancesFocus;
    int myFocusPolicy;
    String myName;
    void updateDrawbuffer();
    void markWidgetsAboveForRedraw(Widget* widget);
    void sendResizeEvent();

public:
    enum FocusPolicy
    {
        NoFocus = 0,
        ClickFocus = 1,
        TabFocus = 2,
        StrongFocus = ClickFocus | TabFocus
    };

    Widget();
    Widget(int x, int y, int width, int height);
    virtual ~Widget();
    size_t numChilds() const;
    void printChildsTree(int level = 0) const;
    std::list<Widget*>::iterator childsBegin();
    std::list<Widget*>::iterator childsEnd();
    std::list<Widget*>::const_iterator childsBegin() const;
    std::list<Widget*>::const_iterator childsEnd() const;

    void deleteLater();
    Widget* getParent() const;
    Widget* getTopmostParent() const;

    void setUseOwnDrawbuffer(bool enable);
    bool usesOwnDrawbuffer() const;
    void destroyChilds();

    const Point& pos() const;
    Point absolutePosition() const;
    const Size& size() const;
    Rect rect() const;
    Rect clientRect() const;
    Size clientSize() const;
    const Size maxSize() const;
    const Size minSize() const;
    void setMaxSize(const Size& s);
    void setMaxSize(int width = 65535, int height = 65535);
    void setMinSize(const Size& s);
    void setMinSize(int width = 0, int height = 0);
    const SizePolicy& sizePolicy() const;
    void setSizePolicy(const SizePolicy& policy);
    void setSizePolicy(SizePolicy::Policy horizontal, SizePolicy::Policy vertical);

    FocusPolicy focusPolicy() const;
    void setFocusPolicy(FocusPolicy policy);
    bool isTabStop() const;
    bool enterAdvancesFocus() const;
    void setEnterAdvancesFocus(bool enable);

    int width() const;
    int height() const;
    int x() const;
    int y() const;
    void create(int x, int y, int width, int height);
    void setX(int x);
    void setY(int y);
    void setPos(int x, int y);
    void setPos(const Point& p);
    void setWidth(int width);
    void setHeight(int height);
    void setSize(int width, int height);
    void setSize(const Size& s);
    void setTopmost(bool flag);
    void setClientOffset(int left, int top, int right, int bottom);

    void setDebugPaint(bool debug);

    void setTransparent(bool flag);
    bool isTransparent() const;
    void setEnabled(bool flag);
    bool isEnabled() const;
    void setVisible(bool flag);
    bool isVisible() const;
    void setFocus();
    bool hasFocus() const;

    void setModal(bool flag);
    bool isModal() const;

    Drawable drawable(const Drawable& parent) const;
    Drawable clientDrawable(const Drawable& parent) const;

    void addChild(Widget* w);
    void removeChild(Widget* w);

    void needsRedraw();
    void childNeedsRedraw();
    void parentMustRedraw();
    void geometryChanged();
    virtual void childResizedEvent(ppltk::ResizeEvent* event);
    void toTop(Widget* w = NULL);
    void toTop(Widget& w);
    void draw(Drawable& d);
    void redraw(Drawable& d);
    bool redrawRequired() const;
    void setName(const String& name);
    const String& name() const;

    bool isChildOf(Widget* other) const;

    virtual String widgetType() const;
    virtual void paint(Drawable& draw);

    // Layout
    void setLayout(Layout* layout);
    Layout* layout() const;
    void invalidateLayout();
    void recalculateLayout();
    virtual pplib::grafix::Size sizeHint() const;
    virtual pplib::grafix::Size minimumSizeHint() const;
};

} // namespace ppltk

#endif // _PPLTK_WIDGET_H