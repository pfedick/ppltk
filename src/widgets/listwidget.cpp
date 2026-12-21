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

namespace ppltk
{

using namespace pplib;
using namespace pplib::grafix;

static const int VERTICAL_SCROLLBAR_WIDTH = 21;
static const int VERTICAL_SCROLLBAR_SPACING = 3;

ListWidget::ListWidget(int x, int y, int width, int height)
    : ppltk::Frame(x, y, width, height)
{
    setName("ListWidget");
    setFocusPolicy(StrongFocus);
    setClientOffset(2, 2, 2, 2);
    scrollbar = NULL;
    myCurrentIndex = 0;
    scrollbar = new Scrollbar(width - VERTICAL_SCROLLBAR_WIDTH - VERTICAL_SCROLLBAR_SPACING, 0, VERTICAL_SCROLLBAR_WIDTH, height - 4);
    scrollbar->setEventHandler(this);
    this->addChild(scrollbar);
    mouseOverIndex = -1;
    visibleItems = scrollbar->height() / itemHeight();
    scrollbar->setVisible(false);
    scrollbar->setVisibleItems(visibleItems);
    sortingEnabled = false;

    const ppltk::WidgetStyle& style = ppltk::GetWidgetStyle();
    setBackgroundColor(style.listBackgroundColor);
    //printf ("visibleItems=%d\n",visibleItems);
}

pplib::String ListWidget::currentText() const
{
    return myCurrentText;
}

pplib::String ListWidget::currentIdentifier() const
{
    return myCurrentIdentifier;
}

void ListWidget::setCurrentText(const pplib::String& text)
{
    if (text != myCurrentText) {
        std::list<ListWidgetItem>::iterator it;
        for (it = items.begin(); it != items.end(); ++it) {
            if ((*it).text == text) {
                myCurrentText = (*it).text;
                myCurrentIdentifier = (*it).identifier;
                myCurrentIndex = (*it).index;
                size_t start = scrollbar->position();
                if (start + visibleItems <= myCurrentIndex) {
                    scrollbar->setPosition(myCurrentIndex);
                }
                needsRedraw();
                return;
            }
        }
    }
}

void ListWidget::setCurrentIndex(size_t index)
{
    if (index >= items.size()) return;
    std::list<ListWidgetItem>::iterator it;
    for (it = items.begin(); it != items.end(); ++it) {
        if ((*it).index == index) {
            myCurrentIndex = index;
            size_t start = scrollbar->position();
            if (start + visibleItems <= index) {
                scrollbar->setPosition(index);
            }
            myCurrentText = (*it).text;
            myCurrentIdentifier = (*it).identifier;
            needsRedraw();
            return;
        }
    }
}

size_t ListWidget::currentIndex() const
{
    return myCurrentIndex;
}

void ListWidget::addItem(const pplib::String& text, const pplib::String& identifier)
{
    ListWidgetItem item;
    item.text = text;
    item.identifier = identifier;
    item.index = items.size();
    items.push_back(item);
    if (items.size() == 1) setCurrentIndex(0);
    scrollbar->setSize((int)items.size());
    if (items.size() > visibleItems)
        scrollbar->setVisible(true);
    else
        scrollbar->setVisible(false);
    if (sortingEnabled) updateSortedItems();
    needsRedraw();
}

void ListWidget::remove(size_t index)
{
    std::list<ListWidgetItem>::iterator it;
    for (it = items.begin(); it != items.end(); ++it) {
        if ((*it).index == index) {
            items.erase(it);
            break;
        }
    }
    scrollbar->setSize((int)items.size());
    if (items.size() > visibleItems)
        scrollbar->setVisible(true);
    else
        scrollbar->setVisible(false);
    if (sortingEnabled) updateSortedItems();
    needsRedraw();
}

void ListWidget::remove(const pplib::String& identifier)
{
    std::list<ListWidgetItem>::iterator it;
    for (it = items.begin(); it != items.end(); ++it) {
        if ((*it).identifier == identifier) {
            items.erase(it);
            break;
        }
    }
    scrollbar->setSize((int)items.size());
    if (items.size() > visibleItems)
        scrollbar->setVisible(true);
    else
        scrollbar->setVisible(false);
    if (sortingEnabled) updateSortedItems();
    needsRedraw();
}

void ListWidget::clear()
{
    myCurrentText.clear();
    myCurrentIdentifier.clear();
    items.clear();
    sorted_items.clear();
    scrollbar->setPosition(0);
    scrollbar->setSize(0);
    scrollbar->setVisible(false);
    needsRedraw();
}

const std::list<ListWidget::ListWidgetItem>& ListWidget::getItems() const
{
    return items;
}

pplib::String ListWidget::widgetType() const
{
    return "ListWidget";
}

int ListWidget::itemHeight()
{
    const ppltk::WidgetStyle& style = ppltk::GetWidgetStyle();
    pplib::grafix::Font myFont = style.buttonFont;
    pplib::grafix::Size ts = myFont.measure(WideString("Ag"));
    // wie bei LineInput: Texthoehe plus Puffer, mindestens 22px
    int h = ts.height + 8;
    if (h < 22) h = 22;
    return h;
}

pplib::grafix::Size ListWidget::sizeHint() const
{
    const ppltk::WidgetStyle& style = ppltk::GetWidgetStyle();
    pplib::grafix::Font myFont = style.buttonFont;
    int w = 120;
    for (const auto& item : items) {
        pplib::grafix::Size ts = myFont.measure(WideString(item.text));
        // Textabstand links 4px plus Frame-Rand 2px je Seite
        if (ts.width + 8 > w) w = ts.width + 8;
    }
    int ih = itemHeight();
    int h = static_cast<int>(items.size()) * ih + 4; // Elementhoehe plus Frame-Rand
    int minH = 2 * ih;
    if (h < minH) h = minH; // mindestens zwei Zeilen
    pplib::grafix::Size s(w, h);
    return s;
}

pplib::grafix::Size ListWidget::minimumSizeHint() const
{
    int ih = itemHeight();
    pplib::grafix::Size s(80, 2 * ih + 4);
    return s;
}

void ListWidget::paint(pplib::grafix::Drawable& draw)
{
    ppltk::Frame::paint(draw);
    const ppltk::WidgetStyle& style = ppltk::GetWidgetStyle();
    //int h=height()-1;
    int y = 0;
    pplib::grafix::Font myFont = style.buttonFont;
    pplib::grafix::Color unevenColor = style.listBackgroundColor * 1.1f;
    pplib::grafix::Color selectionColor = style.inputSelectedBackgroundColor;
    pplib::grafix::Color mouseoverSelectionColor = style.inputSelectedBackgroundColor * 1.3f;
    pplib::grafix::Color mouseoverColor = style.listBackgroundColor * 1.7f;
    pplib::grafix::Color dividerColor = style.listBackgroundColor * 0.8f;
    std::list<ListWidgetItem>::iterator it;
    myFont.setColor(style.labelFontColor);
    myFont.setOrientation(pplib::grafix::Font::TOP);
    int ih = itemHeight();
    int start = scrollbar->position();
    //pplib::grafix::Drawable client=draw.getDrawable(1, 1, draw.width() - 2, draw.height() - 2);
    pplib::grafix::Drawable client = clientDrawable(draw);
    int w = width() - 2;
    if (scrollbar->isVisible()) w -= VERTICAL_SCROLLBAR_WIDTH;
    int c = 0;
    for (it = items.begin(); it != items.end(); ++it) {
        if (start <= c) {
            if (c == mouseOverIndex && (*it).index != myCurrentIndex)
                client.fillRect(0, y, w, y + ih, mouseoverColor);
            else if (c == mouseOverIndex && (*it).index == myCurrentIndex)
                client.fillRect(0, y, w, y + ih, mouseoverSelectionColor);
            else if ((*it).index == myCurrentIndex)
                client.fillRect(0, y, w, y + ih, selectionColor);
            else if (c & 1)
                client.fillRect(0, y, w, y + ih, unevenColor);
            else
                client.fillRect(0, y, w, y + ih, style.listBackgroundColor);
            pplib::grafix::Size s = myFont.measure(WideString((*it).text));
            client.print(myFont, 4, y + ((ih - s.height) >> 1), (*it).text);
            client.line(0, y + ih - 1, w, y + ih - 1, dividerColor);
            y += ih;
        }
        c++;
    }
}

void ListWidget::valueChangedEvent(ppltk::Event* event, int value)
{
    if (event->widget() == scrollbar) {
        this->needsRedraw();
    } else {
        EventHandler::valueChangedEvent(event, value);
    }
}

void ListWidget::mouseDownEvent(ppltk::MouseEvent* event)
{
    if (event->p.x < width() - 29 && event->widget() == this) {
        size_t index = scrollbar->position() + event->p.y / itemHeight();
        if (index > items.size()) return;
        setCurrentIndex((size_t)index);
        ppltk::Event ev(ppltk::Event::ValueChanged);
        ev.setWidget(this);
        valueChangedEvent(&ev, myCurrentIndex);
        needsRedraw();
    }
    EventHandler::mouseDownEvent(event);
}

void ListWidget::mouseWheelEvent(ppltk::MouseEvent* event)
{
    scrollbar->mouseWheelEvent(event);
    /*
	if (event->wheel.y < 0) {
		scrollbar->setPosition(scrollbar->position() + 1);
		this->needsRedraw();
	} else if (event->wheel.y > 0) {
		scrollbar->setPosition(scrollbar->position() - 1);
		this->needsRedraw();
	}
	*/
}

void ListWidget::mouseMoveEvent(ppltk::MouseEvent* event)
{
    if (event->p.x < width() - 30 && event->widget() == this) {
        //printf ("x=%d\n",event->p.x);
        mouseOverIndex = scrollbar->position() + event->p.y / itemHeight();
        this->needsRedraw();
    }
}

void ListWidget::lostFocusEvent(ppltk::FocusEvent* event)
{
    Widget* new_widget = event->newWidget();
    if (new_widget) {
        if (new_widget == this || new_widget->isChildOf(this)) {
            printf("ListWidget::lostFocusEvent, but we are still inside of childs of this widget\n");
            event->accept(false);
            return;
        }
    }
    event->accept(true);
    FocusEvent new_event(Event::FocusOut, this, new_widget);
    Frame::lostFocusEvent(&new_event);
}

bool ListWidget::hasIdentifier(const pplib::String& identifier) const
{
    for (auto it = items.begin(); it != items.end(); ++it) {
        if (it->identifier == identifier) return true;
    }
    return false;
}

bool ListWidget::hasText(const pplib::String& text) const
{
    for (auto it = items.begin(); it != items.end(); ++it) {
        if (it->text == text) return true;
    }
    return false;
}

void ListWidget::updateSortedItems()
{
    sorted_items.clear();
    for (auto it = items.begin(); it != items.end(); ++it) {
        sorted_items.insert(std::pair<pplib::String, ListWidgetItem&>(it->text, *it));
    }
}

void ListWidget::setSortingEnabled(bool enable)
{
    sortingEnabled = enable;
    if (sortingEnabled) updateSortedItems();
    needsRedraw();
}

bool ListWidget::isSortingEnabled() const
{
    return sortingEnabled;
}

void ListWidget::sortItems(SortOrder sort)
{
    size_t current = currentIndex();
    std::map<pplib::String, ListWidgetItem> sorted;
    for (auto it = items.begin(); it != items.end(); ++it) {
        sorted.insert(std::pair<pplib::String, ListWidgetItem>(it->text, *it));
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
    setCurrentIndex(current);
    needsRedraw();
}

void ListWidget::resizeEvent(ResizeEvent* event)
{
    // Scrollbar neu placieren und die Anzahl sichtbarer Elemente
    // aus der atualisierten Hoehe bestimmen, sonst passt der
    // Scrollbereich (size - visibleItems) nicht mehr zum Inhalt.
    if (scrollbar) {
        scrollbar->setX(width() - VERTICAL_SCROLLBAR_WIDTH - VERTICAL_SCROLLBAR_SPACING);
        scrollbar->setHeight(height() - 4);
        visibleItems = scrollbar->height() / itemHeight();
        scrollbar->setVisibleItems(visibleItems);
        if (items.size() > visibleItems) {
            scrollbar->setVisible(true);
        } else {
            scrollbar->setVisible(false);
        }
        needsRedraw();
    }
    EventHandler::resizeEvent(event);
}

} // namespace ppltk
