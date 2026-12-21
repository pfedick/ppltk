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

#ifndef _PPLTK_INCLUDE
#define _PPLTK_INCLUDE

#include <pplib/core/baseexception.h>
#include <pplib/core/resource.h>
#include <pplib/exceptions.h>
#include <pplib/types/string.h>
#include <pplib/types/widestring.h>
#include <pplib/grafix.h>

#include <list>
#include <map>
#include <vector>

namespace ppltk
{

PPLIBEXCEPTION(NoWindowManagerException, Exception);
PPLIBEXCEPTION(DuplicateWindowManagerException, Exception);
PPLIBEXCEPTION(InitializationException, Exception);
PPLIBEXCEPTION(ExistingPrimaryWindowException, Exception);
PPLIBEXCEPTION(WindowCreateException, Exception);
PPLIBEXCEPTION(WindowAlreadyCreatedException, Exception);
PPLIBEXCEPTION(SurfaceCreateException, Exception);
PPLIBEXCEPTION(EventLoopException, Exception);
PPLIBEXCEPTION(UnknownEventException, Exception);
PPLIBEXCEPTION(NoWindowException, Exception);
PPLIBEXCEPTION(SDLException, Exception);

using namespace pplib;
using namespace pplib::grafix;

pplib::Resource* GetPPLTKResource();

enum class SortOrder
{
    AscendingOrder = 0,
    DescendingOrder = 1
};

class WidgetStyle
{
private:
public:
    enum PredefinedStyle
    {
        Light = 0,
        Dark = 1
    };
    WidgetStyle(PredefinedStyle style = Light);
    void setStyle(PredefinedStyle style);
    Color windowBackgroundColor;
    Color frameBackgroundColor;
    Color frameBorderColorLight;
    Color frameBorderColorShadow;
    Color labelFontColor;
    Font labelFont;
    Color buttonBackgroundColor;
    Color buttonFontColor;
    Font buttonFont;
    Color surfaceBackgroundColor;
    Color inputFontColor;
    Font inputFont;
    Color inputBackgroundColor;
    Color inputInvalidBackgroundColor;
    Color inputSelectedBackgroundColor;
    Color sliderHighlightColor;
    Color sliderSelectedColor;
    Color buttonSymbolColor;
    Color tabNonSelectedBackgroundColor;
    Color tabDisabledFontColor;
    Color listBackgroundColor;
    Color comboBoxBackgroundColor;
    Color focusBorderColor;
};

class Widget;

class Event
{
    friend class EventHandler;

public:
    enum Type
    {
        Unknown = 0,
        MouseEnter,
        MouseMove,
        MouseLeave,
        MouseDown,
        MouseUp,
        MouseDblClick,
        MouseWheel,
        KeyDown,
        KeyUp,
        Show,
        Close,
        Resize,
        Move,
        FocusIn,
        FocusOut,
        GeometryChanged,
        Quit,
        ValueChanged,
        Toggled,
        TextChanged,
        SelectionChanged,
        GameControllerAxisMotion,
        GameControllerButtonDown,
        GameControllerButtonUp,
        GameControllerDeviceAdded,
        GameControllerDeviceRemoved,
        CurrentChanged,
        DropFileEvent,
        DropTextEvent
    };

private:
    Type t;
    bool accepted;
    bool ignored;
    Widget* eventWidget;
    int custom_id;

public:
    Event();
    Event(Type t);
    virtual ~Event();

    Type type() const;
    void setType(Type t);
    void setCustomId(int id);
    void ignore();
    void accept();
    bool isIgnored() const;
    bool isAccepted() const;
    int customId() const;
    String name() const;
    Widget* widget() const;
    void setWidget(Widget* w);
};

class KeyEvent : public Event
{
public:
    enum keycode
    {
        KEY_UNKNOWN = 0,
        KEY_0 = 1,
        KEY_1 = 2,
        KEY_2 = 3,
        KEY_3 = 4,
        KEY_4 = 5,
        KEY_5 = 6,
        KEY_6 = 7,
        KEY_7 = 8,
        KEY_8 = 9,
        KEY_9 = 10,
        KEY_a = 11,
        KEY_b = 12,
        KEY_c = 13,
        KEY_d = 14,
        KEY_e = 15,
        KEY_f = 16,
        KEY_g = 17,
        KEY_h = 18,
        KEY_i = 19,
        KEY_j = 20,
        KEY_k = 21,
        KEY_l = 22,
        KEY_m = 23,
        KEY_n = 24,
        KEY_o = 25,
        KEY_p = 26,
        KEY_q = 27,
        KEY_r = 28,
        KEY_s = 29,
        KEY_t = 30,
        KEY_u = 31,
        KEY_v = 32,
        KEY_w = 33,
        KEY_x = 34,
        KEY_y = 35,
        KEY_z = 36,
        KEY_NUMPAD_0 = 100,
        KEY_NUMPAD_1 = 101,
        KEY_NUMPAD_2 = 102,
        KEY_NUMPAD_3 = 103,
        KEY_NUMPAD_4 = 104,
        KEY_NUMPAD_5 = 105,
        KEY_NUMPAD_6 = 106,
        KEY_NUMPAD_7 = 107,
        KEY_NUMPAD_8 = 108,
        KEY_NUMPAD_9 = 109,
        KEY_NUMPAD_PERIOD = 110,
        KEY_NUMPAD_EQUALS = 111,
        KEY_NUMPAD_DIVIDE = 112,
        KEY_NUMPAD_MULTIPLY = 113,
        KEY_NUMPAD_MINUS = 114,
        KEY_NUMPAD_PLUS = 115,
        KEY_NUMPAD_ENTER = 116,
        KEY_NUMPAD_COMMA = 117,
        KEY_RETURN = 128,
        KEY_ESCAPE = 129,
        KEY_BACKSPACE = 130,
        KEY_TAB = 131,
        KEY_SPACE = 132,
        KEY_CAPSLOCK = 133,
        KEY_F1 = 134,
        KEY_F2 = 135,
        KEY_F3 = 136,
        KEY_F4 = 137,
        KEY_F5 = 138,
        KEY_F6 = 139,
        KEY_F7 = 140,
        KEY_F8 = 141,
        KEY_F9 = 142,
        KEY_F10 = 143,
        KEY_F11 = 144,
        KEY_F12 = 145,
        KEY_PRINTSCREEN = 146,
        KEY_SCROLLLOCK = 147,
        KEY_PAUSE = 148,
        KEY_INSERT = 149,
        KEY_HOME = 150,
        KEY_PAGEUP = 151,
        KEY_DELETE = 152,
        KEY_END = 153,
        KEY_PAGEDOWN = 154,
        KEY_RIGHT = 155,
        KEY_LEFT = 156,
        KEY_DOWN = 157,
        KEY_UP = 158,
        KEY_NUMLOCK = 159,
        KEY_F13 = 160,
        KEY_F14 = 161,
        KEY_F15 = 162,
        KEY_F16 = 163,
        KEY_F17 = 164,
        KEY_F18 = 165,
        KEY_F19 = 166,
        KEY_F20 = 167,
        KEY_F21 = 168,
        KEY_F22 = 169,
        KEY_F23 = 170,
        KEY_F24 = 171,
        KEY_LEFTCTRL = 224,
        KEY_LEFTSHIFT = 225,
        KEY_LEFTALT = 226,
        KEY_LEFTGUI = 227,
        KEY_RIGHTCTRL = 224,
        KEY_RIGHTSHIFT = 225,
        KEY_RIGHTALT = 226,
        KEY_RIGHTGUI = 227,
        KEY_MODE = 257,
    };

    enum keymodifier
    {
        KEYMOD_NONE = 0,
        KEYMOD_LEFTSHIFT = 0x0001,
        KEYMOD_RIGHTSHIFT = 0x0002,
        KEYMOD_LEFTCTRL = 0x0004,
        KEYMOD_RIGHTCTRL = 0x0008,
        KEYMOD_LEFTALT = 0x0010,
        KEYMOD_RIGHTALT = 0x0020,
        KEYMOD_LEFTGUI = 0x0040,
        KEYMOD_RIGHTGUI = 0x0080,
        KEYMOD_MODIFIER = 0x00ff,
        KEYMOD_NUM = 0x0100,
        KEYMOD_CAPS = 0x0200,
        KEYMOD_MODE = 0x0400,

        KEYMOD_SHIFT = KEYMOD_LEFTSHIFT | KEYMOD_RIGHTSHIFT,
        KEYMOD_CTRL = KEYMOD_LEFTCTRL | KEYMOD_RIGHTCTRL,
        KEYMOD_ALT = KEYMOD_LEFTALT | KEYMOD_RIGHTALT,
        KEYMOD_GUI = KEYMOD_LEFTGUI | KEYMOD_RIGHTGUI,
    };
    KeyEvent();
    int key;
    int modifier;
    bool repeat;
};

class TextInputEvent : public Event
{
public:
    WideString text;
};

class MouseState
{
public:
    MouseState();
    enum MouseButton
    {
        Left = 1,
        Middle = 2,
        Right = 4,
        WheelUp = 8,
        WheelDown = 16,
        X1 = 32,
        X2 = 64
    };
    Point p;
    Point wheel;
    MouseButton buttonMask;
    MouseButton button;
    int keyModifier;
    uint8_t clicks;
};

class MouseEvent : public Event, public MouseState
{
private:
public:
};

class ResizeEvent : public Event
{
public:
    ResizeEvent();
    int width, height;
};

class FocusEvent : public Event
{
private:
    Widget* new_widget;
    bool bAccepted;

public:
    FocusEvent(Event::Type t, Widget* old_widget, Widget* new_widget);
    Widget* oldWidget() const;
    Widget* newWidget() const;
    void accept(bool flag);
    bool accepted() const;
};

class GameControllerAxisEvent : public Event
{
public:
    int which;
    int axis;
    int value;
};

class GameControllerButtonEvent : public Event
{
public:
    int which;
    int button;
    int state;
};

class GameControllerEvent : public Event
{
public:
    int which;
};

class DropEvent : public Event
{
public:
    pplib::String text;
    pplib::String source;
    pplib::grafix::Point p;
};

class EventHandler
{
private:
    EventHandler* handler;

public:
    EventHandler();
    virtual ~EventHandler();
    void setEventHandler(EventHandler* handler);

    virtual void closeEvent(Event* event);
    virtual void quitEvent(Event* event);
    virtual void resizeEvent(ResizeEvent* event);

    virtual void mouseMoveEvent(MouseEvent* event);
    virtual void mouseDownEvent(MouseEvent* event);
    virtual void mouseUpEvent(MouseEvent* event);
    virtual void mouseDblClickEvent(MouseEvent* event);
    virtual void mouseClickEvent(MouseEvent* event);
    virtual void mouseEnterEvent(MouseEvent* event);
    virtual void mouseLeaveEvent(MouseEvent* event);
    virtual void mouseWheelEvent(MouseEvent* event);
    virtual void geometryChangedEvent(Event* event);

    virtual void gotFocusEvent(FocusEvent* event);
    virtual void lostFocusEvent(FocusEvent* event);

    virtual void keyDownEvent(KeyEvent* event);
    virtual void keyUpEvent(KeyEvent* event);
    virtual void textInputEvent(TextInputEvent* event);

    virtual void timerEvent(Event* event);

    virtual void valueChangedEvent(Event* event, int value);
    virtual void valueChangedEvent(Event* event, double value);
    virtual void valueChangedEvent(Event* event, int64_t value);
    virtual void toggledEvent(Event* event, bool checked);
    virtual void textChangedEvent(Event* event, const pplib::String& text);
    virtual void selectionChangedEvent(Event* event);
    virtual void currentChanged(Event* event, int index);

    virtual void gameControllerAxisMotionEvent(GameControllerAxisEvent* event);
    virtual void gameControllerButtonDownEvent(GameControllerButtonEvent* event);
    virtual void gameControllerButtonUpEvent(GameControllerButtonEvent* event);
    virtual void gameControllerDeviceAdded(GameControllerEvent* event);
    virtual void gameControllerDeviceRemoved(GameControllerEvent* event);

    virtual void dropEvent(DropEvent* event);
};

typedef struct PRIV_SURFACE_FUNCTIONS
{
    void (*lock)(void* privatedata, Drawable& draw);
    void (*unlock)(void* privatedata);
    void (*destroy)(void* privatedata);
    void (*update)(void* privatedata, const Drawable& source);
} PRIV_SURFACE_FUNCTIONS;

class Surface
{
private:
    PRIV_SURFACE_FUNCTIONS* fn;
    void* privatedata;
    int myFlags;
    int w, h;
    RGBFormat myFormat;

public:
    enum SurfaceFlags
    {
        Hardware = 0x00000001,
        Lockable = 0x00000002,
        VideoMemory = 0x00000004,
        ZBuffer = 0x00000008,
        StencilBuffer = 0x00000010,
        SoftwareVertexProcessing = 0x00000020,
        Multithreaded = 0x00000040,
        FPUPreserve = 0x00000080,
        OpenGL = 0x00000100,
        Texture = 0x00000200,
        DefaultSurface = Hardware | Lockable | VideoMemory,
    };
    Surface();
    ~Surface();
    bool isLoackable() const;
    void lock(Drawable& draw);
    void unlock();
    void update(const Drawable& source);
    SurfaceFlags flags() const;
    const RGBFormat& rgbFormat() const;
    int width() const;
    int height() const;

    void setFlags(SurfaceFlags flags);
    void setRGBFormat(const RGBFormat& format);
    void setSize(int width, int height);
    void setPrivateData(void* data, PRIV_SURFACE_FUNCTIONS* fn);
    void* getPrivateData();
};

class SizePolicy
{
public:
    enum Policy
    {
        Fixed = 0,
        Minimum = 1,
        Maximum = 2,
    };

    Policy HorizontalPolicy;
    Policy VerticalPolicy;
    int HorizontalStretch;
    int VerticalStretch;
    SizePolicy();
};

class Layout;

class LayoutParameters
{
public:
    Layout* myLayout;
    // Layout* myParentLayout;
    bool isValid;

    LayoutParameters()
    {
        isValid = true;
        myLayout = NULL;
        // myParentLayout=NULL;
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

class WindowManager;
class Window;

typedef struct PRIV_WINDOW_FUNCTIONS
{
    void (*setWindowTitle)(void* privatedata, const String& Title);
    void (*setWindowIcon)(void* privatedata, const Drawable& Icon);
    void (*createSurface)(void* privatedata);
    void (*createTexture)(void* privatedata);
    Drawable (*lockWindowSurface)(void* privatedata);
    void (*unlockWindowSurface)(void* privatedata);
    void (*drawWindowSurface)(void* privatedata);
    void* (*getRenderer)(void* privatedata);
    void* (*getSDLWindow)(void* privatedata);
    void (*clearScreen)(void* privatedata);
    void (*presentScreen)(void* privatedata);
} PRIV_WINDOW_FUNCTIONS;

class Window : public Widget
{
    friend class WindowManager;

private:
    void* privateData;
    pplib::grafix::Drawable* useWidgetDrawbuffer;
    PRIV_WINDOW_FUNCTIONS* fn;
    WindowManager* wm;
    Widget* keyfocus;
    uint32_t windowFlags;
    String WindowTitle;
    Image WindowIcon;
    RGBFormat WindowRGBFormat;
    Color myBackground;

    MouseState mouseState;
    bool uiSizeIsFixed;
    Size myUiSize;
    Size myWindowSize;
    std::vector<Widget*> myTabOrder;

public:
    enum WindowFlags
    {
        NoBorder = 0x00000001,
        Resizeable = 0x00000002,
        Maximized = 0x00000004,
        Minimized = 0x00000008,
        TopMost = 0x00000010,
        Fullscreen = 0x00000020,
        FullscreenDesktop = 0x00000040,
        WaitVsync = 0x00200000,
        ZBuffer = 0x00400000,
        StencilBuffer = 0x00800000,
        SoftwareVertexProcessing = 0x01000000,
        OpenGL = 0x08000000,
        DefaultWindow = WaitVsync,
        DefaultFullscreen = NoBorder | WaitVsync | Fullscreen | TopMost,
        DefaultFullscreenDesktop = NoBorder | WaitVsync | FullscreenDesktop | TopMost,
    };

    enum class WindowMode
    {
        Window = 0,
        Fullscreen,
        FullscreenDesktop
    };

    class DisplayMode
    {
    public:
        DisplayMode();
        DisplayMode(const pplib::grafix::RGBFormat& format, int width, int height, int refresh_rate);
        pplib::grafix::RGBFormat format;
        int width;
        int height;
        int refresh_rate;
    };

    Window();
    ~Window();
    uint32_t flags() const;
    void setWindowSize(int width, int height);
    void setWindowSize(const Size& size);
    const Size& windowSize() const;
    void enableFixedUiSize(bool enable, int width = 0, int height = 0);
    bool hasFixedUiSize() const;
    const Size& uiSize() const;
    void setFlags(uint32_t flags);
    const String& windowTitle() const;
    void setWindowTitle(const String& title);
    const Drawable& windowIcon() const;
    void setWindowIcon(const Drawable& icon);
    const RGBFormat& rgbFormat() const;
    void setRGBFormat(const RGBFormat& format);
    void setWidgetDrawbuffer(pplib::grafix::Drawable* drawbuffer);
    pplib::grafix::Drawable* getWidgetDrawbuffer();

    void setPos(int x, int y);
    void setPos(const Point& p);

    const Color& backgroundColor() const;
    void setBackgroundColor(const Color& c);

    void setWindowDisplayMode(const DisplayMode& mode);

    void drawWidgets();
    void redrawWidgets();

    void* getPrivateData();
    void setPrivateData(void* data, WindowManager* wm, PRIV_WINDOW_FUNCTIONS* fn);

    void* getRenderer();
    void* getSDLWindow();
    void clearScreen();
    void presentScreen();
    MouseState getMouseState();

    void setTabOrder(Widget* first, Widget* second);
    void removeFromTabOrder(Widget* w);
    Widget* findNextFocusWidget(Widget* current, bool forward = true) const;

    virtual String widgetType() const;
    virtual void paint(Drawable& draw);
};

class WindowManager
{
private:
    WidgetStyle Style;
    Widget* LastMouseDown;
    Widget* LastMouseEnter;
    Widget* LastMouseFocus;

    MouseEvent clickEvent;
    int clickCount;
    int doubleClickIntervall;

    Widget* KeyboardFocus;
    Widget* GameControllerFocus;
    Widget* grabMouseWidget;
    void updateButtonSymbols();
    void deferedDeleteWidgets(Widget* widget);

public:
    ImageList ButtonSymbols;
    ImageList Toolbar;

    WindowManager();
    virtual ~WindowManager();
    const WidgetStyle& getWidgetStyle() const;
    void setWidgetStyle(const WidgetStyle& style);
    void dispatchMouseEvent(Window* window, MouseEvent& event);
    void dispatchClickEvent(Window* window);
    void setDoubleClickIntervall(int ms);
    void setKeyboardFocus(Widget* w);
    void setGameControllerFocus(Widget* w);
    void setMouseFocus(Widget* w);
    void grabMouse(Widget* w);
    void releaseMouse(Widget* w);
    void unregisterWidget(Widget* w);
    void handleTabNavigation(Window* window, KeyEvent& event, Widget* keyFocusWidget);
    Widget* getKeyboardFocus() const;
    Widget* getGameControllerFocus() const;
    int getDoubleClickIntervall() const;
    Widget* findMouseWidget(Widget* window, Point& p);

    virtual void createWindow(Window& w) = 0;
    virtual void destroyWindow(Window& w) = 0;
    virtual void setWindowPosition(Window& w, int x, int y) = 0;
    virtual void resizeWindow(Window& w, int width, int height) = 0;
    virtual void setWindowDisplayMode(Window& w, const Window::DisplayMode& mode) = 0;

    virtual const Size& desktopResolution() const = 0;
    virtual const RGBFormat& desktopRGBFormat() const = 0;

    virtual MouseState getMouseState() const = 0;
    virtual void getMouseState(Point& p, int& buttonMask) const = 0;
    virtual void startEventLoop() = 0;
    virtual void handleEvents() = 0;
    virtual size_t numWindows() = 0;
    virtual void startClickEvent(Window* win) = 0;
    virtual int startTimer(Widget* w, int intervall) = 0;
    virtual void removeTimer(int timer_id) = 0;
    // virtual void createSurface(Widget &w, int width, int height, const RGBFormat &format=RGBFormat(), int
    // flags=Surface::DefaultSurface) = 0;

    virtual void setClipboardText(const pplib::String& text) = 0;
    virtual bool hasClipboardText() const = 0;
    virtual String getClipboardText() const = 0;
};

WindowManager* GetWindowManager();
const WidgetStyle& GetWidgetStyle();

class WindowManager_SDL2 : public WindowManager
{
private:
    RGBFormat screenRGBFormat;
    Size screenSize;
    int screenRefreshRate;

    std::list<Window*> windows;
    Window* lastWindowEnterEvent;

    void DispatchSdlActiveEvent(void* e);
    void DispatchSdlKeyEvent(void* e);
    void DispatchMouseEvent(void* e);
    void DispatchKeyEvent(void* e);
    void DispatchSdlResizeEvent(void* e);
    void DispatchEvent(void* e);
    void DispatchQuitEvent(void* e);

    void DispatchWindowEvent(void* e);

    Window* getWindow(uint32_t id);

public:
    WindowManager_SDL2();
    ~WindowManager_SDL2();
    // virtual void createSurface(Widget &w, int width, int height, const RGBFormat &format=RGBFormat(), int
    // flags=Surface::DefaultSurface);
    virtual void createWindow(Window& w);
    virtual void destroyWindow(Window& w);
    virtual void setWindowPosition(Window& w, int x, int y);
    virtual void resizeWindow(Window& w, int width, int height);
    virtual void setWindowDisplayMode(Window& w, const Window::DisplayMode& mode);

    virtual const Size& desktopResolution() const;
    virtual const RGBFormat& desktopRGBFormat() const;
    virtual MouseState getMouseState() const;
    virtual void getMouseState(Point& p, int& buttonMask) const;
    virtual void startEventLoop();
    virtual void handleEvents();
    virtual size_t numWindows();
    virtual void startClickEvent(Window* win);

    virtual void setClipboardText(const pplib::String& text);
    virtual bool hasClipboardText() const;
    virtual String getClipboardText() const;

    int startTimer(Widget* w, int intervall);
    void removeTimer(int timer_id);

    void changeWindowMode(Window& w, Window::WindowMode mode);
    Window::WindowMode getWindowMode(Window& w);
    void* getSDLWindow(Window& w);
};

class WindowManager_SDL3 : public WindowManager
{
private:
    RGBFormat screenRGBFormat;
    Size screenSize;
    int screenRefreshRate;

    std::list<Window*> windows;
    Window* lastWindowEnterEvent;
    void* gpu_device;
    bool use_gpu_api;

    void DispatchSdlActiveEvent(void* e);
    void DispatchSdlKeyEvent(void* e);
    void DispatchMouseEvent(void* e);
    void DispatchKeyEvent(void* e);
    void DispatchSdlResizeEvent(void* e);
    void DispatchEvent(void* e);
    void DispatchQuitEvent(void* e);

    void DispatchWindowEvent(void* e);

    Window* getWindow(uint32_t id);
    void createWindowWithRenderer(void* context, uint32_t wf, pplib::grafix::Size& ui_size);
    void createWindowWithGPU(void* context, const pplib::grafix::Size& ui_size);

public:
    WindowManager_SDL3();
    ~WindowManager_SDL3();
    // virtual void createSurface(Widget &w, int width, int height, const RGBFormat &format=RGBFormat(), int
    // flags=Surface::DefaultSurface);
    virtual void createWindow(Window& w);
    virtual void destroyWindow(Window& w);
    virtual void setWindowPosition(Window& w, int x, int y);
    virtual void resizeWindow(Window& w, int width, int height);
    virtual void setWindowDisplayMode(Window& w, const Window::DisplayMode& mode);

    virtual const Size& desktopResolution() const;
    virtual const RGBFormat& desktopRGBFormat() const;
    virtual MouseState getMouseState() const;
    virtual void getMouseState(Point& p, int& buttonMask) const;
    virtual void startEventLoop();
    virtual void handleEvents();
    virtual size_t numWindows();
    virtual void startClickEvent(Window* win);

    virtual void setClipboardText(const pplib::String& text);
    virtual bool hasClipboardText() const;
    virtual String getClipboardText() const;

    void enableGPURenderer(void* gpu);
    void useGPUAPI(void* gpu);
    int startTimer(Widget* w, int intervall);
    void removeTimer(int timer_id);

    void changeWindowMode(Window& w, Window::WindowMode mode);
    Window::WindowMode getWindowMode(Window& w);
    void* getSDLWindow(Window& w);
    void* getBackbufferTexture(Window& w);

    void updateGPUTexture(Window& w, void* cmdbuf);
    void* getGPUTexture(Window& w);
};

class Button : public Widget
{
private:
    Font myFont;
    String Text;
    Image Icon;
    Color foreground, background;
    bool isDown;
    bool is_checkable;
    bool is_checked;

public:
    Button(const String& text = String(), const Drawable& icon = Drawable());
    Button(int x, int y, int width, int height, const String& text = String(), const Drawable& icon = Drawable());
    virtual ~Button();
    const String& text() const;
    void setText(const String& text);
    const Drawable& icon() const;
    void setIcon(const Drawable& icon);
    int style() const;
    const Color& color() const;
    void setColor(const Color& c);
    const Color& backgroundColor() const;
    void setBackgroundColor(const Color& c);
    const Font& font() const;
    void setFont(const Font& font);

    bool isCheckable() const;
    void setCheckable(bool);
    bool isChecked() const;
    void setChecked(bool);

    String widgetType() const override;
    void paint(Drawable& draw) override;
    pplib::grafix::Size sizeHint() const override;
    pplib::grafix::Size minimumSizeHint() const override;
    void mouseDownEvent(MouseEvent* event) override;
    void mouseUpEvent(MouseEvent* event) override;
    void mouseLeaveEvent(MouseEvent* event) override;
    void keyDownEvent(KeyEvent* event) override;
};

class Frame : public Widget
{
private:
    int myBorderStyle;
    Color myBackground, myBorderColorLight, myBorderColorShadow;

public:
    enum BorderStyle
    {
        NoBorder = 0,
        Normal,
        Upset,
        Inset
    };
    Frame(BorderStyle style = Upset);
    Frame(int x, int y, int width, int height, BorderStyle style = Upset);
    ~Frame();
    BorderStyle borderStyle() const;
    void setBorderStyle(BorderStyle s);
    const Color& backgroundColor() const;
    void setBackgroundColor(const Color& c);
    const Color& borderColorLight() const;
    void setBorderColorLight(const Color& c);
    const Color& borderColorShadow() const;
    void setBorderColorShadow(const Color& c);

    String widgetType() const override;
    void paint(Drawable& draw) override;
};

class Label : public Frame
{
private:
    String myText;
    Font myFont;
    Image myIcon;
    Color myColor;

public:
    Label(const String& text = String(), BorderStyle style = NoBorder);
    Label(int x, int y, int width, int height, const String& text = String(), BorderStyle style = NoBorder);
    ~Label();
    const String& text() const;
    void setText(const String& text);
    const Drawable& icon() const;
    void setIcon(const Drawable& icon);
    const Color& color() const;
    void setColor(const Color& c);
    const Font& font() const;
    void setFont(const Font& font);

    String widgetType() const override;
    void paint(Drawable& draw) override;
    pplib::grafix::Size sizeHint() const override;
    pplib::grafix::Size minimumSizeHint() const override;
};

class TabWidget : public Widget
{
private:
    class TabItem
    {
    public:
        String label;
        Image icon;
        bool enabled;
        bool visible;
        Widget* widget;
        int x1, x2;
        TabItem(const String& label, const Drawable& icon, Widget* widget);
    };
    Font myFont;
    std::vector<TabItem> myTabs;
    int myIndex;
    int tabHeight;
    Widget* current_widget;

    void emmitCurrentChanged();
    void updateCurrentWidget();
    int drawTab(Drawable& draw, TabItem& tab, int x, const WidgetStyle& wstyle);

public:
    TabWidget();
    TabWidget(int x, int y, int width, int height);
    ~TabWidget();

    void clear();
    void removeTab(int index);
    int indexOf(Widget* widget) const;

    int addTab(Widget* page, const String& label, const Drawable& icon = Drawable());
    int addTab(const String& label, const Drawable& icon = Drawable());
    int insertTab(int index, Widget* page, const String& label, const Drawable& icon = Drawable());
    int insertTab(int index, const String& label, const Drawable& icon = Drawable());
    int count() const;
    int currentIndex() const;
    Widget* currentWidget() const;
    const String& tabText(int index) const;
    const Drawable& tabIcon(int index) const;
    Widget* getWidget(int index) const;
    bool isTabVisible(int index) const;
    bool isTabEnabled(int index) const;

    const Font& font() const;
    void setFont(const Font& font);

    void setCurrentIndex(int index);
    void setCurrentWidget(Widget* widget);
    void setTabText(int index, const String& label);
    void setTabIcon(int index, const Drawable& icon);
    void setTabVisible(int index, bool visible);
    void setTabEnabled(int index, bool enabled);

    String widgetType() const override;
    void paint(Drawable& draw) override;
    pplib::grafix::Size sizeHint() const override;
    pplib::grafix::Size minimumSizeHint() const override;
    void mouseDownEvent(MouseEvent* event) override;
    void resizeEvent(ResizeEvent* event) override;
};

class VerticalDivider : public Widget
{
public:
    VerticalDivider();
    VerticalDivider(int x, int y, int width, int height);

    String widgetType() const override;
    void paint(Drawable& draw) override;
    pplib::grafix::Size sizeHint() const override;
    pplib::grafix::Size minimumSizeHint() const override;
};

class HorizontalDivider : public Widget
{
public:
    HorizontalDivider();
    HorizontalDivider(int x, int y, int width, int height);

    String widgetType() const override;
    void paint(Drawable& draw) override;
    pplib::grafix::Size sizeHint() const override;
    pplib::grafix::Size minimumSizeHint() const override;
};

class InputValidator
{
public:
    virtual bool validateText(const pplib::WideString& text) = 0;
    virtual bool validateInput(const pplib::WideString& text) = 0;
};

class LineInput : public Frame
{
private:
    class Selection
    {
    public:
        int x1;
        int x2;
        int start, end;

        Selection();
        bool exists() const;
        void clear();
        void begin(int position);
    };
    WideString myText;
    WideString validatedText;
    Font myFont;
    Color myColor;
    Color myBackgroundColor;
    size_t cursorpos;
    size_t startpos;
    Selection selection;
    int cursorx;
    int cursory;
    int cursorwidth;
    bool blinker;
    bool drag_started;
    bool overwrite;
    int drag_start_position;
    int timerId;
    InputValidator* validator;

    void calcSelectionPosition();
    void calcCursorPosition();
    int calcPosition(int x);
    int getDrawStartPositionOfChar(size_t pos);
    void validateAndSendEvent(const WideString& text);
    void deleteSelection();

public:
    LineInput();
    LineInput(int x, int y, int width, int height, const String& text = String());
    ~LineInput();
    const WideString& text() const;
    void setText(const String& text);
    const Color& color() const;
    void setColor(const Color& c);
    const Font& font() const;
    void setFont(const Font& font);
    const Color& backgroundColor() const;
    void setBackgroundColor(const Color& c);

    void setInputValidator(InputValidator* validator);

    String widgetType() const override;
    void paint(Drawable& draw) override;
    pplib::grafix::Size sizeHint() const override;
    pplib::grafix::Size minimumSizeHint() const override;

    virtual void mouseDownEvent(MouseEvent* event) override;
    virtual void mouseMoveEvent(ppltk::MouseEvent* event) override;
    virtual void mouseUpEvent(ppltk::MouseEvent* event) override;
    virtual void gotFocusEvent(FocusEvent* event) override;
    virtual void lostFocusEvent(FocusEvent* event) override;
    virtual void textInputEvent(TextInputEvent* event) override;
    virtual void keyDownEvent(KeyEvent* event) override;
    virtual void keyUpEvent(KeyEvent* event) override;
    virtual void timerEvent(Event* event) override;
    void mouseDblClickEvent(MouseEvent* event) override;
};

class Scrollbar : public ppltk::Widget
{
private:
    ppltk::Button* up_button;
    ppltk::Button* down_button;
    int mySize;
    int pos;
    int myVisibleItems;

    pplib::grafix::Rect slider_pos;
    bool drag_started;
    int drag_offset;
    pplib::grafix::Point drag_start_pos;

public:
    Scrollbar(int x, int y, int width, int height);
    ~Scrollbar();
    void setSize(int size);
    void setPosition(int position);
    void setVisibleItems(int items);
    int position() const;
    int visibleItems() const;
    int size() const;

    virtual pplib::String widgetType() const override;
    virtual void paint(pplib::grafix::Drawable& draw) override;
    void mouseDownEvent(ppltk::MouseEvent* event) override;
    void mouseUpEvent(ppltk::MouseEvent* event) override;
    void lostFocusEvent(ppltk::FocusEvent* event) override;
    void mouseMoveEvent(ppltk::MouseEvent* event) override;
    void mouseWheelEvent(ppltk::MouseEvent* event) override;
    void resizeEvent(ppltk::ResizeEvent* event) override;
};

class TextEdit : public Frame
{
private:
    class Selection
    {
    public:
        int start, end;

        Selection();
        bool exists() const;
        void clear();
        void begin(int position);
        void update_right(int position);
        void update_left(int position);
        void go(int start, int end);
    };

    class CacheItem
    {
    public:
        wchar_t letter;
        pplib::grafix::Point p;
        pplib::grafix::Size size;
        int line;
    };

    pplib::WideString myText;
    pplib::WideString validatedText;
    pplib::grafix::Font myFont;
    pplib::grafix::Color myColor;
    pplib::WideString placeholder;
    Scrollbar* vertical_scrollbar;

    std::map<size_t, CacheItem> position_cache;
    bool cache_is_valid;

    size_t cursorpos;
    Selection selection;
    int cursorx;
    int cursory;
    int cursorwidth;
    int line_height;
    int cache_line_width;
    bool blinker;
    bool drag_started;
    bool overwrite;
    int drag_start_position;
    int timerId;
    int total_lines;
    int current_line;
    int visible_lines;
    int first_cursor_up_down_x;
    InputValidator* validator;

    void calcCursorPosition();
    int calcPosition(const pplib::grafix::Point& p);
    pplib::grafix::Point getDrawStartPositionOfChar(size_t pos);
    void validateAndSendEvent(const WideString& text);
    void deleteSelection();
    void addToCache(const pplib::WideString& word, int x, int y, int line);
    void invalidateCache();
    void rebuildCache(int width);
    void paintSelection(Drawable& draw);
    void enableScrollbar(bool enable);
    void updateScrollbar();
    void moveScrollbarToCursor();

public:
    TextEdit();
    TextEdit(int x, int y, int width, int height, const String& text = String());
    ~TextEdit();

    void setText(const pplib::WideString& text);
    void setText(const pplib::String& text);
    const pplib::WideString& text() const;

    void setPlaceholderText(const pplib::String& text);
    const pplib::String& placeholderText() const;
    const Font& font() const;
    void setFont(const Font& font);
    void setColor(const pplib::grafix::Color& color);
    const pplib::grafix::Color& color() const;

    void setInputValidator(InputValidator* validator);

    String widgetType() const override;
    void paint(Drawable& draw) override;
    pplib::grafix::Size sizeHint() const override;
    pplib::grafix::Size minimumSizeHint() const override;

    void mouseDownEvent(MouseEvent* event) override;
    void mouseMoveEvent(ppltk::MouseEvent* event) override;
    void mouseUpEvent(ppltk::MouseEvent* event) override;
    void mouseWheelEvent(ppltk::MouseEvent* event) override;
    void gotFocusEvent(FocusEvent* event) override;
    void lostFocusEvent(FocusEvent* event) override;
    void textInputEvent(TextInputEvent* event) override;
    void keyDownEvent(KeyEvent* event) override;
    void keyUpEvent(KeyEvent* event) override;
    void timerEvent(Event* event) override;
    void mouseDblClickEvent(MouseEvent* event) override;
    void resizeEvent(ResizeEvent* event) override;
    void valueChangedEvent(ppltk::Event* event, int value) override;
};

class CheckBox : public ppltk::Label
{
private:
    bool ischecked;

public:
    CheckBox();
    CheckBox(int x, int y, int width, int height, const pplib::String& text = pplib::String(), bool checked = false);
    ~CheckBox();
    bool checked() const;
    void setChecked(bool checked);

    pplib::String widgetType() const override;
    void paint(pplib::grafix::Drawable& draw) override;
    pplib::grafix::Size sizeHint() const override;
    pplib::grafix::Size minimumSizeHint() const override;
    void mouseDownEvent(ppltk::MouseEvent* event) override;
    void keyDownEvent(ppltk::KeyEvent* event) override;
};

class RadioButton : public ppltk::Label
{
private:
    bool ischecked;

public:
    RadioButton();
    RadioButton(int x, int y, int width, int height, const pplib::String& text = pplib::String(), bool checked = false);
    ~RadioButton();
    bool checked() const;
    void setChecked(bool checked);
    pplib::String widgetType() const override;
    void paint(pplib::grafix::Drawable& draw) override;
    pplib::grafix::Size sizeHint() const override;
    pplib::grafix::Size minimumSizeHint() const override;
    void mouseDownEvent(ppltk::MouseEvent* event) override;
    void keyDownEvent(ppltk::KeyEvent* event) override;
};

class ListWidget : public ppltk::Frame
{
public:
    class ListWidgetItem
    {
    public:
        pplib::String text;
        pplib::String identifier;
        size_t index;
    };

private:
    Scrollbar* scrollbar;
    pplib::String myCurrentText;
    pplib::String myCurrentIdentifier;
    size_t myCurrentIndex;
    size_t visibleItems;
    int mouseOverIndex;
    bool sortingEnabled;

    std::list<ListWidgetItem> items;
    std::map<pplib::String, const ListWidgetItem&> sorted_items;

    void updateSortedItems();

public:
    ListWidget(int x, int y, int width, int height);
    // Hoehe einer Listenzeile, abgeleitet von der Font-Hoehe des Styles
    static int itemHeight();
    void setCurrentText(const pplib::String& text);
    pplib::String currentText() const;
    pplib::String currentIdentifier() const;

    void setCurrentIndex(size_t index);
    size_t currentIndex() const;

    const std::list<ListWidgetItem>& getItems() const;
    bool hasIdentifier(const pplib::String& identifier) const;
    bool hasText(const pplib::String& text) const;
    void setSortingEnabled(bool enable);
    bool isSortingEnabled() const;
    void sortItems(SortOrder sort = SortOrder::AscendingOrder);

    void clear();
    void addItem(const pplib::String& text, const pplib::String& identifier = pplib::String());

    void add(const pplib::String& text, const pplib::String& identifier = pplib::String())
    {
        addItem(text, identifier);
    }

    void addItems(const std::list<pplib::String>& items)
    {
        for (const auto& item : items) {
            addItem(item);
        }
    }

    void remove(size_t index);
    void remove(const pplib::String& identifier);

    pplib::String widgetType() const override;
    void paint(pplib::grafix::Drawable& draw) override;
    pplib::grafix::Size sizeHint() const override;
    pplib::grafix::Size minimumSizeHint() const override;
    void valueChangedEvent(ppltk::Event* event, int value) override;
    void mouseDownEvent(ppltk::MouseEvent* event) override;
    void mouseWheelEvent(ppltk::MouseEvent* event) override;
    void lostFocusEvent(ppltk::FocusEvent* event) override;
    void mouseMoveEvent(ppltk::MouseEvent* event) override;
    void resizeEvent(ResizeEvent* event) override;
};

class ComboBox : public ppltk::Widget
{
private:
    ppltk::Label* dropdown_button;
    pplib::String myCurrentText;
    pplib::String myCurrentIdentifier;
    size_t myCurrentIndex;

    class ComboBoxItem
    {
    public:
        pplib::String text;
        pplib::String identifier;
        size_t index;
    };
    std::list<ComboBoxItem> items;

    ListWidget* selection;
    int max_visible_items; // Maximal sichtbare Listenelemente beim Aufklappen

    void openSelection();
    void closeSelection();

public:
    ComboBox(int x, int y, int width, int height);
    ~ComboBox();

    void setCurrentText(const pplib::String& text);
    void setCurrentIdentifier(const pplib::String& identifier);
    pplib::String currentText() const;
    pplib::String currentIdentifier() const;
    void sortItems(SortOrder sort = SortOrder::AscendingOrder);

    void setCurrentIndex(size_t index);
    size_t currentIndex() const;

    void clear();

    void addItem(const pplib::String& text, const pplib::String& identifier = pplib::String());
    void add(const pplib::String& text, const pplib::String& identifier = pplib::String())
    {
        addItem(text, identifier);
    }

    void setMaxVisibleItems(int maxItems);
    int maxVisibleItems() const;

    pplib::String widgetType() const override;
    void paint(pplib::grafix::Drawable& draw) override;
    pplib::grafix::Size sizeHint() const override;
    pplib::grafix::Size minimumSizeHint() const override;
    void keyDownEvent(KeyEvent* event) override;
    void mouseDownEvent(ppltk::MouseEvent* event) override;
    void mouseWheelEvent(ppltk::MouseEvent* event) override;
    void valueChangedEvent(ppltk::Event* event, int value) override;
    void lostFocusEvent(ppltk::FocusEvent* event) override;
    void resizeEvent(ResizeEvent* event) override;
};

class AbstractSpinBox : public Widget
{
protected:
    LineInput* text_input;

private:
    // Image img_up, img_down;
    Button* up_button;
    Button* down_button;

    void createUi();
    void resizeUi();
    void debugEvent(const pplib::String& name, Event* event);

public:
    AbstractSpinBox();
    AbstractSpinBox(int x, int y, int width, int height, const String& text = String());
    ~AbstractSpinBox();

    void resizeEvent(ResizeEvent* event) override;

    const Color& color() const;
    void setColor(const Color& c);
    const Font& font() const;
    void setFont(const Font& font);

    void setBackgroundColor(const pplib::grafix::Color& color);
    const Color& backgroundColor() const;

    void setText(const String& value);
    String text() const;

    void setInputValidator(InputValidator* validator);

    // virtual bool validateText(const pplib::WideString& text)=0;

    String widgetType() const override;
    void paint(Drawable& draw) override;
    void mouseDownEvent(MouseEvent* event) override;
    void gotFocusEvent(FocusEvent* event) override;
    void lostFocusEvent(FocusEvent* event) override;
    void textInputEvent(TextInputEvent* event) override;
    void keyDownEvent(KeyEvent* event) override;
    void keyUpEvent(KeyEvent* event) override;
    void textChangedEvent(Event* event, const String& text) override;

    pplib::grafix::Size sizeHint() const override = 0;
    pplib::grafix::Size minimumSizeHint() const override = 0;

    virtual void stepUp() = 0;
    virtual void stepDown() = 0;
};

class SpinBox : public AbstractSpinBox, public InputValidator
{
private:
    int64_t my_value;
    int64_t step_size;
    int64_t min, max;

public:
    SpinBox();
    SpinBox(int x, int y, int width, int height, int64_t value = 0);
    virtual String widgetType() const override;

    void setValue(int64_t value);
    int64_t value() const;
    void setMinimum(int64_t value);
    void setMaximum(int64_t value);
    void setLimits(int64_t min, int64_t max);
    int64_t minimum() const;
    int64_t maximum() const;
    void setStepSize(int64_t value);
    int64_t stepSize() const;

    void stepUp() override;
    void stepDown() override;

    bool validateText(const pplib::WideString& text) override;
    bool validateInput(const pplib::WideString& text) override;
    void textChangedEvent(Event* event, const String& text) override;
    pplib::grafix::Size sizeHint() const override;
    pplib::grafix::Size minimumSizeHint() const override;
};

class DoubleSpinBox : public AbstractSpinBox, public InputValidator
{
private:
    uint32_t my_decimals;
    double my_value;
    double step_size;
    double min, max;

public:
    DoubleSpinBox();
    DoubleSpinBox(int x, int y, int width, int height, double value = 0.0f, int decimals = 2);
    virtual String widgetType() const override;

    void setValue(double value);
    double value() const;
    void setMinimum(double value);
    void setMaximum(double value);
    void setLimits(double min, double max);
    double minimum() const;
    double maximum() const;
    void setStepSize(double value);
    double stepSize() const;
    void setDecimals(uint32_t decimals);
    int decimals() const;

    void stepUp() override;
    void stepDown() override;

    bool validateText(const pplib::WideString& text) override;
    bool validateInput(const pplib::WideString& text) override;
    void textChangedEvent(Event* event, const String& text) override;
    pplib::grafix::Size sizeHint() const override;
    pplib::grafix::Size minimumSizeHint() const override;
};

class AbstractSlider : public ppltk::Widget
{
private:
    int64_t min;
    int64_t max;
    int64_t current_value;
    int64_t my_steps;

protected:
    virtual void sliderValueChanged(int64_t value) = 0;

public:
    AbstractSlider(int x, int y, int width, int height);

    void setMinimum(int64_t value);
    void setMaximum(int64_t value);
    void setLimits(int64_t min, int64_t max);
    void setValue(int64_t value);
    void setSteps(int64_t value);

    int64_t value() const;
    int64_t minimum() const;
    int64_t maximum() const;
    int64_t stepSize() const;
    int64_t steps() const;

    String widgetType() const override;
};

class DoubleAbstractSlider : public ppltk::Widget
{
private:
    double min;
    double max;
    double current_value;
    double my_steps;

protected:
    virtual void sliderValueChanged(double value) = 0;

public:
    DoubleAbstractSlider(int x, int y, int width, int height);

    void setMinimum(double value);
    void setMaximum(double value);
    void setLimits(double min, double max);
    void setValue(double value);
    void setSteps(double value);

    double value() const;
    double minimum() const;
    double maximum() const;
    double stepSize() const;
    double steps() const;

    String widgetType() const override;
};

class HorizontalSlider : public AbstractSlider
{
private:
    pplib::grafix::Rect slider_pos;
    bool drag_started;
    int drag_offset;
    pplib::grafix::Point drag_start_pos;

    void sliderValueChanged(int64_t value) override;

public:
    HorizontalSlider(int x, int y, int width, int height);
    ~HorizontalSlider();

    String widgetType() const override;

    void paint(pplib::grafix::Drawable& draw) override;
    pplib::grafix::Size sizeHint() const override;
    pplib::grafix::Size minimumSizeHint() const override;
    void mouseDownEvent(ppltk::MouseEvent* event) override;
    void mouseUpEvent(ppltk::MouseEvent* event) override;
    void lostFocusEvent(ppltk::FocusEvent* event) override;
    void mouseMoveEvent(ppltk::MouseEvent* event) override;
    void mouseWheelEvent(ppltk::MouseEvent* event) override;
};

class VerticalSlider : public AbstractSlider
{
private:
    pplib::grafix::Rect slider_pos;
    bool drag_started;
    int drag_offset;
    pplib::grafix::Point drag_start_pos;

    void sliderValueChanged(int64_t value) override;

public:
    VerticalSlider(int x, int y, int width, int height);
    ~VerticalSlider();

    String widgetType() const override;

    void paint(pplib::grafix::Drawable& draw) override;
    pplib::grafix::Size sizeHint() const override;
    pplib::grafix::Size minimumSizeHint() const override;
    void mouseDownEvent(ppltk::MouseEvent* event) override;
    void mouseUpEvent(ppltk::MouseEvent* event) override;
    void lostFocusEvent(ppltk::FocusEvent* event) override;
    void mouseMoveEvent(ppltk::MouseEvent* event) override;
    void mouseWheelEvent(ppltk::MouseEvent* event) override;
};

class DoubleHorizontalSlider : public DoubleAbstractSlider
{
private:
    pplib::grafix::Rect slider_pos;
    bool drag_started;
    int drag_offset;
    pplib::grafix::Point drag_start_pos;

    void sliderValueChanged(double value) override;

public:
    DoubleHorizontalSlider(int x, int y, int width, int height);
    ~DoubleHorizontalSlider();
    String widgetType() const override;

    void paint(pplib::grafix::Drawable& draw) override;
    pplib::grafix::Size sizeHint() const override;
    pplib::grafix::Size minimumSizeHint() const override;
    void mouseDownEvent(ppltk::MouseEvent* event) override;
    void mouseUpEvent(ppltk::MouseEvent* event) override;
    void lostFocusEvent(ppltk::FocusEvent* event) override;
    void mouseMoveEvent(ppltk::MouseEvent* event) override;
    void mouseWheelEvent(ppltk::MouseEvent* event) override;
};

class SpinBoxWithSlider : public Widget
{
private:
    DoubleSpinBox* spinbox;
    DoubleHorizontalSlider* slider;

protected:
    void valueChangedEvent(ppltk::Event* event, double value) override;

public:
    SpinBoxWithSlider();
    ~SpinBoxWithSlider();
    SpinBoxWithSlider(int x, int y, int width, int height, int spinbox_width, double value = 0.0f, int decimals = 2);
    String widgetType() const override;
    pplib::grafix::Size sizeHint() const override;
    pplib::grafix::Size minimumSizeHint() const override;

    void setSpinBoxWidth(int width);
    void setMinimum(double value);
    void setMaximum(double value);
    void setLimits(double min, double max);
    void setValue(double value);
    void setStepSize(double value);
    void setDecimals(int decimals);

    double value() const;
    double minimum() const;
    double maximum() const;
    double stepSize() const;
    int decimals() const;
};

} // end of namespace ppltk

#endif // _PPLTK_INCLUDE
