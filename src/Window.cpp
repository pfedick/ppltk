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
#include <algorithm>

namespace ppltk
{

using namespace pplib;
using namespace pplib::grafix;

static void setWindowTitle(void* privatedata, const String& Title)
{
}
static void setWindowIcon(void* privatedata, const Drawable& Icon)
{
}
static void createSurface(void* privatedata)
{
}
static void createTexture(void* privatedata)
{
}
static Drawable lockWindowSurface(void* privatedata)
{
    return Drawable();
}
static void unlockWindowSurface(void* privatedata)
{
}
static void drawWindowSurface(void* privatedata)
{
}
static void* getRenderer(void* privatedata)
{
    return NULL;
}
static void* getSDLWindow(void* privatedata)
{
    return NULL;
}
static void clearScreen(void* privatedata)
{
}
static void presentScreen(void* privatedata)
{
}

static PRIV_WINDOW_FUNCTIONS defWmFunctions = {setWindowTitle,    setWindowIcon,       createSurface,     createTexture,
                                               lockWindowSurface, unlockWindowSurface, drawWindowSurface, getRenderer,
                                               getSDLWindow,      clearScreen,         presentScreen};

Window::DisplayMode::DisplayMode()
{
    width = 0;
    height = 0;
    refresh_rate = 0;
}

Window::DisplayMode::DisplayMode(const pplib::grafix::RGBFormat& format, int width, int height, int refresh_rate)
{
    this->format = format;
    this->width = width;
    this->height = height;
    this->refresh_rate = refresh_rate;
}

Window::Window()
{
    const WidgetStyle& style = GetWidgetStyle();
    windowFlags = DefaultWindow;
    WindowTitle = "PPL7 Window";
    setName("Window");
    fn = &defWmFunctions;
    setSize(640, 480);
    privateData = NULL;
    wm = NULL;
    myBackground = style.windowBackgroundColor;
    keyfocus = this;
    uiSizeIsFixed = false;
    useWidgetDrawbuffer = NULL;
}

Window::~Window()
{
    if (wm != NULL && privateData != NULL) wm->destroyWindow(*this);
}

void Window::setWindowSize(int width, int height)
{
    myWindowSize.width = width;
    myWindowSize.height = height;
    if (!uiSizeIsFixed) {
        setSize(myWindowSize);
    }
}

void Window::setWindowSize(const Size& size)
{
    myWindowSize = size;
    if (!uiSizeIsFixed) {
        setSize(myWindowSize);
    }
}

const Size& Window::windowSize() const
{
    return myWindowSize;
}

/*!\brief Private Daten des Window-Managers
 *
 * \desc
 * Diese Funktion wird intern vom Window-Manager aufgerufen und sollte vom der Anwendung
 * nicht verwendet werden.
 *
 * \return Liefert einen Pointer auf die private Datenstruktur des Window-Managers für dieses
 * Fenster zurück
 *
 */
void* Window::getPrivateData()
{
    return privateData;
}

/*!\brief Private Daten des Window-Managers setzen
 *
 * \desc
 * Diese Funktion wird intern vom Window-Manager aufgerufen und sollte vom der Anwendung
 * nicht verwendet werden. Der Window-Manager verwendet sie, um einen Pointer auf die
 * interne Datenstruktur für das Fenster zu setzen. Der Window-Manager ist für die Freigabe des
 * Speichers verantwortlich.
 *
 * \param data Pointer auf die interne Datenstruktur
 * \param wm Pointer auf die Klasse des Window-Manager
 */
void Window::setPrivateData(void* data, WindowManager* wm, PRIV_WINDOW_FUNCTIONS* fn)
{
    privateData = data;
    this->wm = wm;
    if (fn == NULL)
        this->fn = &defWmFunctions;
    else
        this->fn = fn;
}

void* Window::getRenderer()
{
    return fn->getRenderer(privateData);
}

void* Window::getSDLWindow()
{
    return fn->getSDLWindow(privateData);
}

void Window::clearScreen()
{
    return fn->clearScreen(privateData);
}

void Window::presentScreen()
{
    return fn->presentScreen(privateData);
}

const RGBFormat& Window::rgbFormat() const
{
    return WindowRGBFormat;
}

void Window::setRGBFormat(const RGBFormat& format)
{
    WindowRGBFormat = format;
}

uint32_t Window::flags() const
{
    return windowFlags;
}

void Window::setFlags(uint32_t flags)
{
    windowFlags = flags;
}

void Window::enableFixedUiSize(bool enable, int width, int height)
{
    uiSizeIsFixed = enable;
    myUiSize.width = width;
    myUiSize.height = height;
}

bool Window::hasFixedUiSize() const
{
    return uiSizeIsFixed;
}

const Size& Window::uiSize() const
{
    if (uiSizeIsFixed) return myUiSize;
    return size();
}

const String& Window::windowTitle() const
{
    return WindowTitle;
}

void Window::setWindowTitle(const String& title)
{
    WindowTitle = title;
    fn->setWindowTitle(privateData, title);
}

const Drawable& Window::windowIcon() const
{
    return WindowIcon;
}

void Window::setWindowIcon(const Drawable& icon)
{
    WindowIcon = icon;
    fn->setWindowIcon(privateData, icon);
}

const Color& Window::backgroundColor() const
{
    return myBackground;
}

void Window::setBackgroundColor(const Color& c)
{
    myBackground = c;
    needsRedraw();
}

String Window::widgetType() const
{
    return "Window";
}

void Window::drawWidgets()
{
    recalculateLayout();
    if (useWidgetDrawbuffer) {
        //pplib::PrintDebugTime("Window::drawWidgets => useWidgetDrawbuffer\n");
        draw(*useWidgetDrawbuffer);
    } else {
        if (redrawRequired()) {
            //pplib::PrintDebugTime("Window::drawWidgets => redrawRequired\n");
            Drawable d = fn->lockWindowSurface(privateData);
            draw(d);
            fn->unlockWindowSurface(privateData);
        }
        fn->drawWindowSurface(privateData);
    }
}

MouseState Window::getMouseState()
{
    return mouseState;
}

void Window::redrawWidgets()
{
    if (redrawRequired()) {
        Drawable d = fn->lockWindowSurface(privateData);
        redraw(d);
        fn->unlockWindowSurface(privateData);
    }
    fn->drawWindowSurface(privateData);
}

void Window::paint(Drawable& draw)
{
    draw.cls(myBackground);
}

void Window::setPos(int x, int y)
{
    Widget::setPos(x, y);
    if (wm) {
        wm->setWindowPosition(*this, x, y);
    }
}

void Window::setPos(const Point& p)
{
    setPos(p.x, p.y);
}

void Window::setWindowDisplayMode(const DisplayMode& mode)
{
    if (!wm) return;
    wm->setWindowDisplayMode(*this, mode);
}

void Window::setWidgetDrawbuffer(pplib::grafix::Drawable* drawbuffer)
{
    useWidgetDrawbuffer = drawbuffer;
}

pplib::grafix::Drawable* Window::getWidgetDrawbuffer()
{
    return useWidgetDrawbuffer;
}

static void collectTabStops(const Widget* w, std::vector<Widget*>& out)
{
    if (!w->isVisible() || !w->isEnabled()) return;
    for (auto it = w->childsBegin(); it != w->childsEnd(); ++it) {
        Widget* child = *it;
        if (!child->isVisible() || !child->isEnabled()) continue;
        if (child->isTabStop()) {
            out.push_back(child);
        }
        collectTabStops(child, out);
    }
}

void Window::setTabOrder(Widget* first, Widget* second)
{
    if (!first || !second || first == second) return;
    if (myTabOrder.empty()) {
        collectTabStops(this, myTabOrder);
    }
    myTabOrder.erase(std::remove(myTabOrder.begin(), myTabOrder.end(), second), myTabOrder.end());
    auto it = std::find(myTabOrder.begin(), myTabOrder.end(), first);
    if (it != myTabOrder.end()) {
        myTabOrder.insert(it + 1, second);
    } else {
        myTabOrder.push_back(first);
        myTabOrder.push_back(second);
    }
}

void Window::removeFromTabOrder(Widget* w)
{
    if (!w || myTabOrder.empty()) return;
    myTabOrder.erase(std::remove(myTabOrder.begin(), myTabOrder.end(), w), myTabOrder.end());
}

Widget* Window::findNextFocusWidget(Widget* current, bool forward) const
{
    std::vector<Widget*> treeOrder;
    collectTabStops(this, treeOrder);
    if (treeOrder.empty()) return nullptr;

    std::vector<Widget*> ordered;
    ordered.reserve(treeOrder.size());
    for (Widget* w : myTabOrder) {
        if (std::find(treeOrder.begin(), treeOrder.end(), w) != treeOrder.end()) {
            ordered.push_back(w);
        }
    }
    for (Widget* w : treeOrder) {
        if (std::find(ordered.begin(), ordered.end(), w) == ordered.end()) {
            ordered.push_back(w);
        }
    }
    if (ordered.empty()) return nullptr;

    auto it = std::find(ordered.begin(), ordered.end(), current);
    if (it == ordered.end()) {
        return forward ? ordered.front() : ordered.back();
    }
    size_t idx = (size_t)std::distance(ordered.begin(), it);
    if (forward) {
        return ordered[(idx + 1) % ordered.size()];
    }
    return ordered[(idx + ordered.size() - 1) % ordered.size()];
}

} // namespace ppltk
