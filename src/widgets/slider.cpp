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

#include <memory>

namespace ppltk
{

using namespace pplib;
using namespace pplib::grafix;

AbstractSlider::AbstractSlider(int x, int y, int width, int height)
    : ppltk::Widget()
{
    setName("AbstractSlider");
    create(x, y, width, height);
    setClientOffset(0, 0, 0, 0);
    min = 0;
    max = 100;
    current_value = 0;
    my_steps = 20;
}

String AbstractSlider::widgetType() const
{
    return String("AbstractSlider");
}

void AbstractSlider::setMinimum(int64_t value)
{
    min = value;
}

void AbstractSlider::setMaximum(int64_t value)
{
    max = value;
}

void AbstractSlider::setSteps(int64_t value)
{
    my_steps = value;
}

void AbstractSlider::setLimits(int64_t min, int64_t max)
{
    this->min = min;
    this->max = max;
}

void AbstractSlider::setValue(int64_t value)
{
    if (value == current_value) return;
    if (value >= min && value <= max) current_value = value;
    if (value < min) current_value = min;
    if (value > max) current_value = max;
    parentMustRedraw();
    sliderValueChanged(value);
    needsRedraw();
}

int64_t AbstractSlider::value() const
{
    return current_value;
}

int64_t AbstractSlider::minimum() const
{
    return min;
}

int64_t AbstractSlider::maximum() const
{
    return max;
}

int64_t AbstractSlider::steps() const
{
    return my_steps;
}

int64_t AbstractSlider::stepSize() const
{
    int step = (max - min) / my_steps;
    if (step < 1) step = 1;
    return step;
}

HorizontalSlider::HorizontalSlider(int x, int y, int width, int height)
    : AbstractSlider(x, y, width, height)
{
    setName("HorizontalSlider");
    setFocusPolicy(StrongFocus);
    drag_started = false;
    start_x = 0;
    spinbox = NULL;
}

HorizontalSlider::~HorizontalSlider()
{
    if (drag_started) {
        drag_started = false;
        ppltk::GetWindowManager()->releaseMouse(this);
    }
    // Spinbox wird automatisch gelöscht, wenn das Widget zerstört wird
}

String HorizontalSlider::widgetType() const
{
    return String("HorizontalSlider");
}

pplib::grafix::Size HorizontalSlider::sizeHint() const
{
    pplib::grafix::Size s(start_x + 120, 24);
    pplib::grafix::Size min = minSize();
    if (s.width < min.width) s.width = min.width;
    if (s.height < min.height) s.height = min.height;
    return s;
}

pplib::grafix::Size HorizontalSlider::minimumSizeHint() const
{
    pplib::grafix::Size s(start_x + 40, 24);
    pplib::grafix::Size min = minSize();
    if (s.width < min.width) s.width = min.width;
    if (s.height < min.height) s.height = min.height;
    return s;
}

void HorizontalSlider::enableSpinBox(bool enabled, int64_t stepsize, int width)
{
    if (spinbox) delete spinbox;
    spinbox = NULL;
    start_x = 0;
    if (enabled) {
        start_x = width + 10;
        spinbox = new SpinBox(0, 0, width, height());
        spinbox->setLimits(minimum(), maximum());
        spinbox->setStepSize(stepsize);
        spinbox->setValue(value());
        spinbox->setEventHandler(this);
        addChild(spinbox);
    }
    needsRedraw();
}

void HorizontalSlider::sliderValueChanged(int64_t value)
{
    if (spinbox) spinbox->setValue(value);
}

void HorizontalSlider::valueChangedEvent(ppltk::Event* event, int64_t value)
{
    if (event->widget() == spinbox && spinbox != NULL) {
        setValue(value);
        ppltk::Event ev(ppltk::Event::ValueChanged);
        ev.setWidget(this);
        valueChangedEvent(&ev, value);
    }
    AbstractSlider::valueChangedEvent(event, value);
}

void HorizontalSlider::paint(pplib::grafix::Drawable& draw)
{
    const ppltk::WidgetStyle& style = ppltk::GetWidgetStyle();

    bool has_focus = hasFocus();

    int y1 = draw.height() * 1 / 5;
    int y2 = draw.height() * 4 / 5;
    int h = y2 - y1;
    int draw_range = draw.width() - h - start_x;
    int slider_range = maximum() - minimum();
    int x1 = start_x + (value() - minimum()) * draw_range / slider_range;
    int x2 = x1 + h;
    slider_pos.setRect(x1, y1, h, h);

    y1 = draw.height() * 2 / 5;
    y2 = draw.height() * 3 / 5;

    draw.fillRect(start_x, y1, draw.width(), y2, style.buttonBackgroundColor);
    draw.fillRect(start_x, y1, x1, y2, style.sliderHighlightColor);

    draw.drawRect(start_x, y1, draw.width(), y2, style.frameBorderColorLight);

    y1 = draw.height() * 1 / 5;
    y2 = draw.height() * 4 / 5;

    if (has_focus) {
        draw.fillRect(x1, y1, x2, y2, style.sliderSelectedColor);
    } else {
        draw.fillRect(x1, y1, x2, y2, style.windowBackgroundColor);
    }
    draw.drawRect(x1, y1, x2, y2, style.frameBorderColorLight);
}

void HorizontalSlider::mouseDownEvent(ppltk::MouseEvent* event)
{
    if (event->buttonMask & ppltk::MouseEvent::MouseButton::Left) {
        //printf("HorizontalSlider::mouseDownEvent: %d, %d\n", event->p.x, event->p.y);
        if (event->p.inside(slider_pos)) {
            drag_started = true;
            drag_offset = event->p.x - slider_pos.left() + start_x;
            drag_start_pos = event->p;
            ppltk::GetWindowManager()->grabMouse(this);
        } else if (event->p.x < slider_pos.left() && event->p.x > start_x) {
            setValue(value() - stepSize());
            ppltk::Event ev(ppltk::Event::ValueChanged);
            ev.setWidget(this);
            valueChangedEvent(&ev, value());
        } else if (event->p.x > slider_pos.right()) {
            setValue(value() + stepSize());
            ppltk::Event ev(ppltk::Event::ValueChanged);
            ev.setWidget(this);
            valueChangedEvent(&ev, value());
        }
    }
}

void HorizontalSlider::lostFocusEvent(ppltk::FocusEvent* event)
{
    if (drag_started) {
        drag_started = false;
        ppltk::GetWindowManager()->releaseMouse(this);
    }
}

void HorizontalSlider::mouseUpEvent(ppltk::MouseEvent* event)
{
    if (drag_started) {
        drag_started = false;
        ppltk::GetWindowManager()->releaseMouse(this);
    }
}

void HorizontalSlider::mouseMoveEvent(ppltk::MouseEvent* event)
{
    if (event->buttonMask & ppltk::MouseEvent::MouseButton::Left) {
        if (drag_started) {
            int y1 = height() * 1 / 5;
            int y2 = height() * 4 / 5;
            int h = y2 - y1;
            int draw_range = width() - h - start_x;
            int64_t v = minimum() + (event->p.x - drag_offset) * (maximum() - minimum()) / draw_range;
            setValue(v);
            ppltk::Event ev(ppltk::Event::ValueChanged);
            ev.setWidget(this);
            valueChangedEvent(&ev, value());
        }
    } else if (drag_started) {
        drag_started = false;
        ppltk::GetWindowManager()->releaseMouse(this);
    }
}

void HorizontalSlider::mouseWheelEvent(ppltk::MouseEvent* event)
{
    if (event->wheel.y < 0 && value() > minimum()) {
        setValue(value() - stepSize());
        ppltk::Event ev(ppltk::Event::ValueChanged);
        ev.setWidget(this);
        valueChangedEvent(&ev, value());
    } else if (event->wheel.y > 0 && value() < maximum()) {
        setValue(value() + stepSize());
        ppltk::Event ev(ppltk::Event::ValueChanged);
        ev.setWidget(this);
        valueChangedEvent(&ev, value());
    }
}

VerticalSlider::VerticalSlider(int x, int y, int width, int height)
    : AbstractSlider(x, y, width, height)
{
    setName("VerticalSlider");
    setFocusPolicy(StrongFocus);
    drag_started = false;
    drag_offset = 0;
    start_y = 0;
    spinbox = NULL;
}

VerticalSlider::~VerticalSlider()
{
    if (drag_started) {
        drag_started = false;
        ppltk::GetWindowManager()->releaseMouse(this);
    }
}

String VerticalSlider::widgetType() const
{
    return String("VerticalSlider");
}

pplib::grafix::Size VerticalSlider::sizeHint() const
{
    pplib::grafix::Size s(24, start_y + 120);
    pplib::grafix::Size min = minSize();
    if (s.width < min.width) s.width = min.width;
    if (s.height < min.height) s.height = min.height;
    return s;
}

pplib::grafix::Size VerticalSlider::minimumSizeHint() const
{
    pplib::grafix::Size s(24, start_y + 40);
    pplib::grafix::Size min = minSize();
    if (s.width < min.width) s.width = min.width;
    if (s.height < min.height) s.height = min.height;
    return s;
}

void VerticalSlider::enableSpinBox(bool enabled, int64_t stepsize, int height)
{
    std::unique_ptr<SpinBox> old_spinbox(spinbox);
    spinbox = NULL;
    start_y = 0;
    if (enabled) {
        start_y = height + 10;
        std::unique_ptr<SpinBox> new_spinbox = std::make_unique<SpinBox>(0, 0, this->width(), height);
        new_spinbox->setLimits(minimum(), maximum());
        new_spinbox->setStepSize(stepsize);
        new_spinbox->setValue(value());
        new_spinbox->setEventHandler(this);
        addChild(new_spinbox.get());
        spinbox = new_spinbox.release();
    }
    needsRedraw();
}

void VerticalSlider::sliderValueChanged(int64_t value)
{
    if (spinbox) spinbox->setValue(this->value());
}

void VerticalSlider::valueChangedEvent(ppltk::Event* event, int64_t value)
{
    if (spinbox != NULL && event->widget() == spinbox) {
        if (value == this->value()) return;
        setValue(value);
        ppltk::Event ev(ppltk::Event::ValueChanged);
        ev.setWidget(this);
        AbstractSlider::valueChangedEvent(&ev, this->value());
        return;
    }
    AbstractSlider::valueChangedEvent(event, value);
}

void VerticalSlider::paint(pplib::grafix::Drawable& draw)
{
    const ppltk::WidgetStyle& style = ppltk::GetWidgetStyle();

    bool has_focus = hasFocus();

    int handle_x1 = draw.width() * 1 / 5;
    int handle_x2 = draw.width() * 4 / 5;
    int handle_size = handle_x2 - handle_x1;
    int track_x1 = draw.width() * 2 / 5;
    int track_x2 = draw.width() * 3 / 5;
    int draw_range = draw.height() - handle_size - start_y;
    int64_t slider_range = maximum() - minimum();
    int y1 = start_y + draw_range;
    if (draw_range > 0 && slider_range > 0) {
        y1 = start_y + draw_range - (value() - minimum()) * draw_range / slider_range;
    }
    int y2 = y1 + handle_size;
    slider_pos.setRect(handle_x1, y1, handle_size, handle_size);

    draw.fillRect(track_x1, start_y, track_x2, draw.height(), style.buttonBackgroundColor);
    draw.fillRect(track_x1, y1, track_x2, draw.height(), style.sliderHighlightColor);
    draw.drawRect(track_x1, start_y, track_x2, draw.height(), style.frameBorderColorLight);

    if (has_focus) {
        draw.fillRect(handle_x1, y1, handle_x2, y2, style.sliderSelectedColor);
    } else {
        draw.fillRect(handle_x1, y1, handle_x2, y2, style.windowBackgroundColor);
    }
    draw.drawRect(handle_x1, y1, handle_x2, y2, style.frameBorderColorLight);
}

void VerticalSlider::mouseDownEvent(ppltk::MouseEvent* event)
{
    if (event->buttonMask & ppltk::MouseEvent::MouseButton::Left) {
        if (event->p.inside(slider_pos)) {
            drag_started = true;
            drag_offset = event->p.y - slider_pos.top();
            drag_start_pos = event->p;
            ppltk::GetWindowManager()->grabMouse(this);
        } else if (event->p.y < slider_pos.top() && event->p.y >= start_y) {
            if (value() < maximum() && steps() > 0) {
                setValue(value() + stepSize());
                ppltk::Event ev(ppltk::Event::ValueChanged);
                ev.setWidget(this);
                valueChangedEvent(&ev, value());
            }
        } else if (event->p.y >= slider_pos.bottom() && event->p.y < height()) {
            if (value() > minimum() && steps() > 0) {
                setValue(value() - stepSize());
                ppltk::Event ev(ppltk::Event::ValueChanged);
                ev.setWidget(this);
                valueChangedEvent(&ev, value());
            }
        }
    }
}

void VerticalSlider::lostFocusEvent(ppltk::FocusEvent* event)
{
    if (drag_started) {
        drag_started = false;
        ppltk::GetWindowManager()->releaseMouse(this);
    }
}

void VerticalSlider::mouseUpEvent(ppltk::MouseEvent* event)
{
    if (drag_started) {
        drag_started = false;
        ppltk::GetWindowManager()->releaseMouse(this);
    }
}

void VerticalSlider::mouseMoveEvent(ppltk::MouseEvent* event)
{
    if (event->buttonMask & ppltk::MouseEvent::MouseButton::Left) {
        if (drag_started) {
            int handle_x1 = width() * 1 / 5;
            int handle_x2 = width() * 4 / 5;
            int handle_size = handle_x2 - handle_x1;
            int draw_range = height() - handle_size - start_y;
            int64_t slider_range = maximum() - minimum();
            if (draw_range > 0 && slider_range > 0) {
                int64_t v = maximum() - (event->p.y - drag_offset - start_y) * slider_range / draw_range;
                setValue(v);
                ppltk::Event ev(ppltk::Event::ValueChanged);
                ev.setWidget(this);
                valueChangedEvent(&ev, value());
            }
        }
    } else if (drag_started) {
        drag_started = false;
        ppltk::GetWindowManager()->releaseMouse(this);
    }
}

void VerticalSlider::mouseWheelEvent(ppltk::MouseEvent* event)
{
    if (event->wheel.y > 0 && value() < maximum() && steps() > 0) {
        setValue(value() + stepSize());
        ppltk::Event ev(ppltk::Event::ValueChanged);
        ev.setWidget(this);
        valueChangedEvent(&ev, value());
    } else if (event->wheel.y < 0 && value() > minimum() && steps() > 0) {
        setValue(value() - stepSize());
        ppltk::Event ev(ppltk::Event::ValueChanged);
        ev.setWidget(this);
        valueChangedEvent(&ev, value());
    }
}

} // namespace ppltk
