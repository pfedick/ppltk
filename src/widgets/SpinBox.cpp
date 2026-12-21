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
#include <pplib/core/regex.h>
#include <pplib/core/functions.h>

namespace ppltk
{

using namespace pplib;
using namespace pplib::grafix;

namespace
{

constexpr int SpinButtonWidth = 25;
constexpr int SpinBoxMinimumHeight = 26;
constexpr int LineInputMargin = 6; // linker und rechter Client-Offset des LineInput-Rahmens
constexpr size_t SpinBoxMinimumCharacters = 1;
constexpr size_t SpinBoxPreferredCharacters = 3;

const String& spinBoxCandidates()
{
    static const String candidates = "-0123456789";
    return candidates;
}

char widestCharacter(const Font& font)
{
    const String& candidates = spinBoxCandidates();
    char widest = '0';
    int maxWidth = 0;
    for (size_t i = 0; i < candidates.length(); ++i) {
        char c = candidates[i];
        Size s = font.measure(WideString(String(&c, 1)));
        if (s.width > maxWidth) {
            maxWidth = s.width;
            widest = c;
        }
    }
    return widest;
}

size_t integerPartDigits(double value)
{
    double v = value < 0 ? -value : value;
    if (v < 1.0) return 1;
    size_t digits = 0;
    while (v >= 1.0) {
        v /= 10.0;
        ++digits;
    }
    return digits;
}

pplib::grafix::Size spinBoxSizeHint(const Font& font, int inputHeight, size_t characters, size_t minimumCharacters)
{
    size_t count = characters < minimumCharacters ? minimumCharacters : characters;
    String sample;
    sample.repeat(widestCharacter(font), count);
    Size text = font.measure(sample.toWideString());

    int width = text.width + LineInputMargin + SpinButtonWidth;
    int height = inputHeight > SpinBoxMinimumHeight ? inputHeight : SpinBoxMinimumHeight;
    return pplib::grafix::Size(width, height);
}

} // namespace

AbstractSpinBox::AbstractSpinBox()
{
    setName("AbstractSpinBox");
    up_button = NULL;
    down_button = NULL;
    text_input = NULL;
    createUi();
    setSizePolicy(SizePolicy::Fixed, SizePolicy::Fixed);
}

AbstractSpinBox::~AbstractSpinBox()
{
    if (text_input) delete text_input;
    if (up_button) delete up_button;
    if (down_button) delete down_button;
}

AbstractSpinBox::AbstractSpinBox(int x, int y, int width, int height, const String& text)
{
    create(x, y, width, height);
    up_button = NULL;
    down_button = NULL;
    text_input = NULL;
    createUi();
    setSizePolicy(SizePolicy::Fixed, SizePolicy::Fixed);
    resizeUi();
    text_input->setText(text);
}

void AbstractSpinBox::createUi()
{
    ppltk::WindowManager* wm = ppltk::GetWindowManager();
    text_input = new LineInput();
    text_input->setEventHandler(this);
    addChild(text_input);
    up_button = new Button();
    up_button->setEventHandler(this);
    // Die Bedienung läuft über mouseDownEvent(); die Buttons dürfen keine Tab-Stops sein,
    // sonst würde der Tab-Focus über den Event-Handler immer wieder hierher zurückgeworfen.
    up_button->setFocusPolicy(Button::ClickFocus);
    addChild(up_button);
    down_button = new Button();
    down_button->setEventHandler(this);
    down_button->setFocusPolicy(Button::ClickFocus);
    addChild(down_button);
    if (wm) {
        const WidgetStyle& style = GetWidgetStyle();
        //const WidgetStyle& style=GetWidgetStyle();
        up_button->setIcon(wm->ButtonSymbols.getDrawable(22, style.buttonSymbolColor));
        down_button->setIcon(wm->ButtonSymbols.getDrawable(23, style.buttonSymbolColor));
    }
}

void AbstractSpinBox::resizeEvent(ResizeEvent* event)
{
    resizeUi();
}

void AbstractSpinBox::resizeUi()
{
    Rect client = this->clientRect();
    text_input->setSize(client.width() - SpinButtonWidth, client.height());
    text_input->setPos(client.left(), client.top());

    up_button->setSize(SpinButtonWidth, client.height() / 2);
    up_button->setPos(client.width() - SpinButtonWidth, client.top());

    down_button->setSize(SpinButtonWidth, client.height() / 2);
    down_button->setPos(client.width() - SpinButtonWidth, client.top() + client.height() / 2);
}

const Color& AbstractSpinBox::color() const
{
    return text_input->color();
}

void AbstractSpinBox::setColor(const Color& c)
{
    text_input->setColor(c);
}

void AbstractSpinBox::setBackgroundColor(const pplib::grafix::Color& color)
{
    text_input->setBackgroundColor(color);
}

const Color& AbstractSpinBox::backgroundColor() const
{
    return text_input->backgroundColor();
}

const Font& AbstractSpinBox::font() const
{
    return text_input->font();
}

void AbstractSpinBox::setFont(const Font& font)
{
    text_input->setFont(font);
}

void AbstractSpinBox::setText(const String& value)
{
    text_input->setText(value);
    Event new_event(Event::TextChanged);
    new_event.setWidget(this);
    EventHandler::textChangedEvent(&new_event, value);
}

String AbstractSpinBox::text() const
{
    return String(text_input->text());
}

String AbstractSpinBox::widgetType() const
{
    return "AbstractSpinBox";
}

pplib::grafix::Size AbstractSpinBox::sizeHint() const
{
    int h = 26;
    if (text_input) {
        Size ts = text_input->sizeHint();
        if (ts.isValid() && ts.height > h) h = ts.height;
    }
    pplib::grafix::Size s(118, h);
    pplib::grafix::Size min = minSize();
    if (s.width < min.width) s.width = min.width;
    if (s.height < min.height) s.height = min.height;
    return s;
}

pplib::grafix::Size AbstractSpinBox::minimumSizeHint() const
{
    int h = 26;
    if (text_input) {
        Size ts = text_input->minimumSizeHint();
        if (ts.isValid() && ts.height > h) h = ts.height;
    }
    pplib::grafix::Size s(78, h);
    pplib::grafix::Size min = minSize();
    if (s.width < min.width) s.width = min.width;
    if (s.height < min.height) s.height = min.height;
    return s;
}

void AbstractSpinBox::debugEvent(const pplib::String& name, Event* event)
{
    return;
    Widget* w = event->widget();
    pplib::String wname = "unknown";
    if (w == this)
        wname = "AbstractSpinBox";
    else if (w == up_button)
        wname = "UpButton";
    else if (w == down_button)
        wname = "DownButton";
    else if (w == text_input)
        wname = "TextInput";

    printf("Event [%s]: %s\n", (const char*)wname, (const char*)name);
}

void AbstractSpinBox::setInputValidator(InputValidator* validator)
{
    text_input->setInputValidator(validator);
}

void AbstractSpinBox::paint(Drawable& draw)
{
}

void AbstractSpinBox::mouseDownEvent(MouseEvent* event)
{
    debugEvent("AbstractSpinBox::mouseDownEvent", event);
    Widget* w = event->widget();
    if (w == up_button)
        stepUp();
    else if (w == down_button)
        stepDown();
    GetWindowManager()->setKeyboardFocus(text_input);
}

void AbstractSpinBox::gotFocusEvent(FocusEvent* event)
{
    debugEvent("AbstractSpinBox::gotFocusEvent", event);
    GetWindowManager()->setKeyboardFocus(text_input);
}

void AbstractSpinBox::lostFocusEvent(FocusEvent* event)
{
    debugEvent("AbstractSpinBox::lostFocusEvent", event);
}

void AbstractSpinBox::textInputEvent(TextInputEvent* event)
{
    debugEvent("AbstractSpinBox::textInputEvent", event);
}

void AbstractSpinBox::keyDownEvent(KeyEvent* event)
{
    debugEvent("AbstractSpinBox::keyDownEvent", event);
    if (!event->isAccepted() && (event->key == KeyEvent::KEY_UP || event->key == KeyEvent::KEY_DOWN)) {
        if (event->key == KeyEvent::KEY_UP) {
            stepUp();
        } else {
            stepDown();
        }
        event->accept();
        return;
    }
    KeyEvent new_event = *event;
    new_event.setWidget(this);
    EventHandler::keyDownEvent(&new_event);
}

void AbstractSpinBox::keyUpEvent(KeyEvent* event)
{
    debugEvent("AbstractSpinBox::keyUpEvent", event);
}

void AbstractSpinBox::textChangedEvent(Event* event, const String& text)
{
    debugEvent("AbstractSpinBox::textChangedEvent", event);
    Event new_event = *event;
    new_event.setWidget(this);
    EventHandler::textChangedEvent(&new_event, text);
}

SpinBox::SpinBox()
{
    setName("SpinBox");
    my_value = 0;
    step_size = 1;
    min = 0;
    max = 0;
    setInputValidator(this);
}

SpinBox::SpinBox(int x, int y, int width, int height, int64_t value)
    : AbstractSpinBox(x, y, width, height)
{
    my_value = 0;
    step_size = 1;
    min = 0;
    max = 0;
    setInputValidator(this);
    if (value < min) min = value;
    if (value > max) max = value;
    setValue(value);
}

String SpinBox::widgetType() const
{
    return "SpinBox";
}

void SpinBox::setValue(int64_t new_value)
{
    if (new_value < min || new_value > max) return;
    if (new_value == value() && this->text().notEmpty()) return;
    my_value = new_value;
    setText(pplib::ToString("%ld", new_value));
}

int64_t SpinBox::value() const
{
    return text().toInt64();
}

void SpinBox::setMinimum(int64_t value)
{
    min = value;
    if (my_value < min) my_value = min;
}

void SpinBox::setMaximum(int64_t value)
{
    max = value;
    if (my_value > max) my_value = max;
}

void SpinBox::setLimits(int64_t min, int64_t max)
{
    setMinimum(min);
    setMaximum(max);
}

int64_t SpinBox::minimum() const
{
    return min;
}

int64_t SpinBox::maximum() const
{
    return max;
}

void SpinBox::setStepSize(int64_t value)
{
    step_size = value;
}

int64_t SpinBox::stepSize() const
{
    return step_size;
}

void SpinBox::stepUp()
{
    int64_t v = value() + step_size;
    if (v > max) v = max;
    setValue(v);
}

void SpinBox::stepDown()
{
    int64_t v = value() - step_size;
    if (v < min) v = min;
    setValue(v);
}

bool SpinBox::validateText(const pplib::WideString& text)
{
    pplib::String t = text;
    if (t.isEmpty() || pplib::RegEx::match("^-?[0-9]*$", t)) {
        int64_t v = text.toInt64();
        if (v >= min && v <= max) return true;
        return false;
    }
    return false;
}

bool SpinBox::validateInput(const pplib::WideString& text)
{
    pplib::String t = text;
    if (t.isEmpty() || pplib::RegEx::match("^-?[0-9]*$", t)) {
        return true;
    }
    return false;
}

void SpinBox::textChangedEvent(Event* event, const String& text)
{
    Event new_event = *event;
    new_event.setWidget(this);
    EventHandler::valueChangedEvent(&new_event, text.toInt64());
}

pplib::grafix::Size SpinBox::sizeHint() const
{
    String minimumText = String::format("%lld", static_cast<long long>(min));
    String maximumText = String::format("%lld", static_cast<long long>(max));
    size_t characters = minimumText.length();
    if (maximumText.length() > characters) characters = maximumText.length();

    int inputHeight = 0;
    if (text_input) {
        Size s = text_input->sizeHint();
        if (s.isValid()) inputHeight = s.height;
    }
    return spinBoxSizeHint(font(), inputHeight, characters, SpinBoxPreferredCharacters);
}

pplib::grafix::Size SpinBox::minimumSizeHint() const
{
    int inputHeight = 0;
    if (text_input) {
        Size s = text_input->minimumSizeHint();
        if (s.isValid()) inputHeight = s.height;
    }
    return spinBoxSizeHint(font(), inputHeight, 0, SpinBoxMinimumCharacters);
}

DoubleSpinBox::DoubleSpinBox()
{
    setName("DoubleSpinBox");
    my_value = 0.0f;
    my_decimals = 2;
    step_size = 1;
    min = 0;
    max = 0;
    setValue(0);
    setInputValidator(this);
}

DoubleSpinBox::DoubleSpinBox(int x, int y, int width, int height, double value, int decimals)
    : AbstractSpinBox(x, y, width, height)
{
    setName("DoubleSpinBox");
    my_decimals = decimals;
    step_size = 1;
    min = 0;
    max = 0;
    my_value = 0.0f;
    if (value < min) min = value;
    if (value > max) max = value;
    setValue(value);
    setInputValidator(this);
}

String DoubleSpinBox::widgetType() const
{
    return "DoubleSpinBox";
}

void DoubleSpinBox::setValue(double new_value)
{
    if (new_value < min || new_value > max) return;
    if (new_value == value() && this->text().notEmpty()) return;
    my_value = new_value;
    pplib::String format;
    format.setf("%%0.%df", my_decimals);
    setText(pplib::ToString((const char*)format, new_value));

    Event new_event(Event::ValueChanged);
    new_event.setWidget(this);
    EventHandler::valueChangedEvent(&new_event, new_value);
}

double DoubleSpinBox::value() const
{
    return text().toDouble();
}

void DoubleSpinBox::setMinimum(double value)
{
    min = value;
    if (my_value < min) setValue(min);
}

void DoubleSpinBox::setMaximum(double value)
{
    max = value;
    if (my_value > max) setValue(max);
}

void DoubleSpinBox::setLimits(double min, double max)
{
    setMinimum(min);
    setMaximum(max);
}

void DoubleSpinBox::setDecimals(uint32_t decimals)
{
    if (decimals == my_decimals) return;
    my_decimals = decimals;
    this->needsRedraw();
}

int DoubleSpinBox::decimals() const
{
    return my_decimals;
}

double DoubleSpinBox::minimum() const
{
    return min;
}

double DoubleSpinBox::maximum() const
{
    return max;
}

void DoubleSpinBox::setStepSize(double value)
{
    step_size = value;
}

double DoubleSpinBox::stepSize() const
{
    return step_size;
}

void DoubleSpinBox::stepUp()
{
    double v = value() + step_size;
    if (v > max) v = max;
    setValue(v);
}

void DoubleSpinBox::stepDown()
{
    double v = value() - step_size;
    if (v < min) v = min;
    setValue(v);
}

bool DoubleSpinBox::validateText(const pplib::WideString& text)
{
    pplib::String t = text;
    if (t.isEmpty() || pplib::RegEx::match("^-?[0-9\\.,]*$", t)) {
        double v = text.toDouble();
        if (v >= min && v <= max) return true;
    }
    return false;
}

bool DoubleSpinBox::validateInput(const pplib::WideString& text)
{
    pplib::String t = text;
    if (t.isEmpty() || pplib::RegEx::match("^-?[0-9\\.,]*$", t)) {
        return true;
    }
    return false;
}

void DoubleSpinBox::textChangedEvent(Event* event, const String& text)
{
    Event new_event = *event;
    new_event.setWidget(this);
    EventHandler::valueChangedEvent(&new_event, text.toDouble());
}

pplib::grafix::Size DoubleSpinBox::sizeHint() const
{
    size_t intDigits = integerPartDigits(min);
    size_t maxIntDigits = integerPartDigits(max);
    if (maxIntDigits > intDigits) intDigits = maxIntDigits;
    size_t decimals = my_decimals > 0 ? (size_t)my_decimals : 0;

    // Vorzeichen + Ganzzahlstelle(n) + Dezimaltrennzeichen + Nachkommastellen
    size_t characters = 1 + intDigits + decimals;
    if (decimals > 0) ++characters;

    int inputHeight = 0;
    if (text_input) {
        Size s = text_input->sizeHint();
        if (s.isValid()) inputHeight = s.height;
    }
    return spinBoxSizeHint(font(), inputHeight, characters, 1 + decimals + (decimals > 0 ? 1 : 0));
}

pplib::grafix::Size DoubleSpinBox::minimumSizeHint() const
{
    size_t decimals = my_decimals > 0 ? (size_t)my_decimals : 0;

    int inputHeight = 0;
    if (text_input) {
        Size s = text_input->minimumSizeHint();
        if (s.isValid()) inputHeight = s.height;
    }
    // Vorzeichen + eine Ganzzahlstelle + Dezimaltrennzeichen + Nachkommastellen
    size_t characters = decimals > 0 ? 3 + decimals : 2 + decimals;
    return spinBoxSizeHint(font(), inputHeight, characters, characters);
}

} // namespace ppltk
