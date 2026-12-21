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
#include <pplib/core/functions.h>

namespace ppltk
{

using namespace pplib;
using namespace pplib::grafix;

static const int DROPDOWN_BUTTON_WIDTH = 20;
static const int DROPDOWN_BUTTON_SPACING = 4;
static const int DEFAULT_MAX_VISIBLE_ITEMS = 10;
static const int DROPDOWN_ITEM_HEIGHT = 30; // ListWidget verwendet eine fixe Zeilenhöhe von 30px

ComboBox::ComboBox(int x, int y, int width, int height)
    : ppltk::Widget()
{
    setName("ComboBox");
    setFocusPolicy(StrongFocus);
    selection = NULL;
    create(x, y, width, height);
    ppltk::WindowManager* wm = ppltk::GetWindowManager();
    myCurrentIndex = 0;
    max_visible_items = DEFAULT_MAX_VISIBLE_ITEMS;

    dropdown_button = new ppltk::Label(width - DROPDOWN_BUTTON_WIDTH - DROPDOWN_BUTTON_SPACING, 0, DROPDOWN_BUTTON_WIDTH, height);
    dropdown_button->setIcon(wm->ButtonSymbols.getDrawable(4));
    dropdown_button->setEventHandler(this);
    this->addChild(dropdown_button);
}

ComboBox::~ComboBox()
{
    if (selection) delete selection;
}

String ComboBox::widgetType() const
{
    return String("ComboBox");
}

pplib::grafix::Size ComboBox::sizeHint() const
{
    const ppltk::WidgetStyle& style = ppltk::GetWidgetStyle();
    pplib::grafix::Font f = style.buttonFont;
    pplib::grafix::Size ts = f.measure(WideString("Ag"));
    int h = ts.height + 8;
    if (h < 24) h = 24;
    int maxW = f.measure(WideString(myCurrentText)).width;
    for (const auto& item : items) {
        int iw = f.measure(WideString(item.text)).width;
        if (iw > maxW) maxW = iw;
    }
    int w = maxW + 32;
    if (w < 80) w = 80;
    pplib::grafix::Size s(w, h);
    return s;
}

pplib::grafix::Size ComboBox::minimumSizeHint() const
{
    const ppltk::WidgetStyle& style = ppltk::GetWidgetStyle();
    pplib::grafix::Size ts = style.buttonFont.measure(WideString("Ag"));
    int h = ts.height + 8;
    if (h < 24) h = 24;
    pplib::grafix::Size s(100, h);
    return s;
}

void ComboBox::setCurrentText(const pplib::String& text)
{
    if (text != myCurrentText) {
        std::list<ComboBoxItem>::iterator it;
        for (it = items.begin(); it != items.end(); ++it) {
            if ((*it).text == text) {
                myCurrentIndex = (*it).index;
                myCurrentText = (*it).text;
                myCurrentIdentifier = (*it).identifier;
                needsRedraw();
            }
        }
    }
}

pplib::String ComboBox::currentText() const
{
    return myCurrentText;
}

pplib::String ComboBox::currentIdentifier() const
{
    return myCurrentIdentifier;
}

void ComboBox::setCurrentIndex(size_t index)
{
    if (index >= items.size()) return;
    std::list<ComboBoxItem>::iterator it;
    for (it = items.begin(); it != items.end(); ++it) {
        if ((*it).index == index) {
            myCurrentIndex = index;
            myCurrentText = (*it).text;
            myCurrentIdentifier = (*it).identifier;
            needsRedraw();
        }
    }
}

void ComboBox::setCurrentIdentifier(const pplib::String& identifier)
{
    std::list<ComboBoxItem>::iterator it;
    for (it = items.begin(); it != items.end(); ++it) {
        if ((*it).identifier == identifier) {
            myCurrentIndex = (*it).index;
            myCurrentText = (*it).text;
            myCurrentIdentifier = (*it).identifier;
            needsRedraw();
        }
    }
}

size_t ComboBox::currentIndex() const
{
    return myCurrentIndex;
}

void ComboBox::addItem(const pplib::String& text, const pplib::String& identifier)
{
    ComboBoxItem item;
    item.text = text;
    item.identifier = identifier;
    item.index = items.size();
    items.push_back(item);
    if (items.size() == 1) setCurrentIndex(0);
    needsRedraw();
}

void ComboBox::sortItems(SortOrder sort)
{
    pplib::String current = currentIdentifier();
    std::map<pplib::String, ComboBoxItem> sorted;
    for (auto it = items.begin(); it != items.end(); ++it) {
        sorted.insert(std::pair<pplib::String, ComboBoxItem>(it->text, *it));
    }
    items.clear();
    if (sort == SortOrder::AscendingOrder) {
        for (auto it = sorted.begin(); it != sorted.end(); ++it) {
            it->second.index = items.size();
            items.push_back(it->second);
        }
    } else {
        for (auto it = sorted.rbegin(); it != sorted.rend(); ++it) {
            it->second.index = items.size();
            items.push_back(it->second);
        }
    }
    setCurrentIdentifier(current);
    needsRedraw();
}

void ComboBox::clear()
{
    myCurrentText.clear();
    myCurrentIdentifier.clear();
    items.clear();
    if (selection) delete selection;
    selection = NULL;
    ppltk::WindowManager* wm = ppltk::GetWindowManager();
    dropdown_button->setIcon(wm->ButtonSymbols.getDrawable(4));

    needsRedraw();
}

void ComboBox::paint(pplib::grafix::Drawable& draw)
{
    const ppltk::WidgetStyle& style = ppltk::GetWidgetStyle();
    int w = width() - 1;
    int h = height() - 1;
    draw.cls(style.comboBoxBackgroundColor);
    draw.drawRect(0, 0, w, h, hasFocus() ? style.focusBorderColor : style.frameBorderColorLight);
    pplib::grafix::Font myFont = style.buttonFont;
    myFont.setColor(style.labelFontColor);
    myFont.setOrientation(pplib::grafix::Font::TOP);
    pplib::grafix::Size s = myFont.measure(WideString(myCurrentText));
    draw.print(myFont, 4, (draw.height() - s.height) >> 1, myCurrentText);
}

void ComboBox::mouseWheelEvent(ppltk::MouseEvent* event)
{
    //printf ("Wheel: %d\n", event->wheel.y);
    if (event->wheel.y < 0 && myCurrentIndex < items.size() - 1) {
        setCurrentIndex(myCurrentIndex + 1);
        ppltk::Event ev(ppltk::Event::ValueChanged);
        ev.setWidget(this);
        valueChangedEvent(&ev, myCurrentIndex);

    } else if (event->wheel.y > 0 && myCurrentIndex > 0) {
        setCurrentIndex(myCurrentIndex - 1);
        ppltk::Event ev(ppltk::Event::ValueChanged);
        ev.setWidget(this);
        valueChangedEvent(&ev, myCurrentIndex);
    }
}

void ComboBox::setMaxVisibleItems(int maxItems)
{
    if (maxItems < 1) maxItems = 1;
    max_visible_items = maxItems;
}

int ComboBox::maxVisibleItems() const
{
    return max_visible_items;
}

void ComboBox::openSelection()
{
    if (selection != NULL || items.empty()) return;
    // we need the absolute coordinates of this widget on window
    // and create a new Frame with window as parent and topmost
    pplib::grafix::Point p = absolutePosition();
    ppltk::Widget* window = getTopmostParent();
    size_t count = items.size();
    if (static_cast<int>(count) > max_visible_items) count = max_visible_items;
    int listHeight = static_cast<int>(count) * DROPDOWN_ITEM_HEIGHT;
    // Standard ist Aufklappen nach unten. Reicht der Platz darunter nicht aus
    // und oben ist Platz, dann nach oben aufklappen.
    int spaceBelow = (window->absolutePosition().y + window->height()) - static_cast<int>(p.y) - this->height();
    int y;
    if (spaceBelow < listHeight && static_cast<int>(p.y) - listHeight >= 0) {
        y = static_cast<int>(p.y) - listHeight;
    } else {
        y = static_cast<int>(p.y) + this->height();
    }
    ppltk::WindowManager* wm = ppltk::GetWindowManager();
    selection = new ListWidget(p.x, y, this->width(), listHeight);
    selection->setTopmost(true);
    selection->setEventHandler(this);
    std::list<ComboBoxItem>::const_iterator it;
    for (it = items.begin(); it != items.end(); ++it) {
        selection->add((*it).text, (*it).identifier);
    }
    selection->setCurrentIndex(myCurrentIndex);
    window->addChild(selection);
    dropdown_button->setIcon(wm->ButtonSymbols.getDrawable(3));
    wm->setMouseFocus(selection);
}

void ComboBox::closeSelection()
{
    if (selection == NULL) return;
    selection->deleteLater();
    selection = NULL;
    ppltk::WindowManager* wm = ppltk::GetWindowManager();
    dropdown_button->setIcon(wm->ButtonSymbols.getDrawable(4));
    needsRedraw();
}

void ComboBox::mouseDownEvent(ppltk::MouseEvent* event)
{
    if (event->widget() == this || event->widget() == dropdown_button) {
        if (selection) {
            closeSelection();
        } else {
            openSelection();
        }
    } else {
        EventHandler::mouseDownEvent(event);
    }
}

void ComboBox::keyDownEvent(KeyEvent* event)
{
    if (!event->isAccepted()) {
        if (selection == NULL) {
            // Aufklappen mit Enter, Leertaste, Runter oder F4 (wie in Qt)
            if (event->key == KeyEvent::KEY_RETURN || event->key == KeyEvent::KEY_SPACE || event->key == KeyEvent::KEY_DOWN ||
                event->key == KeyEvent::KEY_F4) {
                openSelection();
                event->accept();
                return;
            }
        } else {
            switch (event->key) {
            case KeyEvent::KEY_ESCAPE:
                closeSelection();
                event->accept();
                return;
            case KeyEvent::KEY_RETURN:
            case KeyEvent::KEY_SPACE: {
                size_t oldIndex = myCurrentIndex;
                setCurrentIndex(selection->currentIndex());
                closeSelection();
                if (oldIndex != myCurrentIndex) {
                    ppltk::Event ev(ppltk::Event::ValueChanged);
                    ev.setWidget(this);
                    valueChangedEvent(&ev, myCurrentIndex);
                }
                event->accept();
                return;
            }
            case KeyEvent::KEY_DOWN:
                if (selection->currentIndex() + 1 < items.size()) {
                    selection->setCurrentIndex(selection->currentIndex() + 1);
                }
                event->accept();
                return;
            case KeyEvent::KEY_UP:
                if (selection->currentIndex() > 0) {
                    selection->setCurrentIndex(selection->currentIndex() - 1);
                }
                event->accept();
                return;
            default:
                break;
            }
        }
    }
    KeyEvent new_event = *event;
    new_event.setWidget(this);
    EventHandler::keyDownEvent(&new_event);
}

void ComboBox::valueChangedEvent(ppltk::Event* event, int value)
{
    //printf("ComboBox::valueChangedEvent\n");
    if (selection != NULL && event->widget() == selection) {
        setCurrentIndex(selection->currentIndex());
        closeSelection();
        ppltk::Event ev(ppltk::Event::ValueChanged);
        ev.setWidget(this);
        valueChangedEvent(&ev, myCurrentIndex);
    } else {
        EventHandler::valueChangedEvent(event, value);
    }
}

void ComboBox::lostFocusEvent(ppltk::FocusEvent* event)
{
    //pplib::PrintDebug("ComboBox::lostFocusEvent\n");
    if (selection != NULL && event->newWidget() != selection && event->newWidget() != this && event->newWidget() != dropdown_button &&
        !event->newWidget()->isChildOf(selection)) {
        //pplib::PrintDebug("delete\n");
        closeSelection();
    }
}

void ComboBox::resizeEvent(ResizeEvent* event)
{
    //pplib::PrintDebug("ComboBox::resizeEvent\n");
    if (dropdown_button) dropdown_button->setX(width() - DROPDOWN_BUTTON_WIDTH - DROPDOWN_BUTTON_SPACING);

    EventHandler::resizeEvent(event);
}

} // namespace ppltk
