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

namespace ppltk
{
using namespace pplib;
using namespace pplib::grafix;

static const int SPACING = 4;

SpinBoxWithSlider::SpinBoxWithSlider(int x, int y, int width, int height, int spinbox_width, double value, int decimals)
{
    create(x, y, width, height);
    if (spinbox_width + SPACING > width) spinbox_width = width - SPACING;
    setName("SpinBoxWithSlider");
    setFocusPolicy(NoFocus);
    spinbox = new DoubleSpinBox(0, 0, spinbox_width, height, value, decimals);
    spinbox->setEventHandler(this);
    addChild(spinbox);
    slider = new DoubleHorizontalSlider(spinbox_width + SPACING, 0, width - spinbox_width - SPACING, height);
    slider->setValue(value);
    slider->setEventHandler(this);
    addChild(slider);
}

SpinBoxWithSlider::~SpinBoxWithSlider()
{
}

String SpinBoxWithSlider::widgetType() const
{
    return "SpinBoxWithSlider";
}

void SpinBoxWithSlider::setSpinBoxWidth(int width)
{
    int widget_width = this->width();
    if (width + SPACING > widget_width) width = widget_width - SPACING;
    spinbox->setWidth(width);
    slider->setX(width + SPACING);
    slider->setWidth(widget_width - width - SPACING);
}

void SpinBoxWithSlider::setMinimum(double value)
{
    spinbox->setMinimum(value);
    slider->setMinimum(value);
}

void SpinBoxWithSlider::setMaximum(double value)
{
    spinbox->setMaximum(value);
    slider->setMaximum(value);
}

void SpinBoxWithSlider::setLimits(double minimum, double maximum)
{
    spinbox->setLimits(minimum, maximum);
    slider->setLimits(minimum, maximum);
}

void SpinBoxWithSlider::setValue(double value)
{
    spinbox->setValue(value);
    slider->setValue(value);
}

void SpinBoxWithSlider::setDecimals(int decimals)
{
    spinbox->setDecimals(decimals);
}

void SpinBoxWithSlider::setStepSize(double step)
{
    spinbox->setStepSize(step);
    slider->setSteps(step);
}

double SpinBoxWithSlider::value() const
{
    return spinbox->value();
}

double SpinBoxWithSlider::minimum() const
{
    return spinbox->minimum();
}

double SpinBoxWithSlider::maximum() const
{
    return spinbox->maximum();
}

double SpinBoxWithSlider::stepSize() const
{
    return spinbox->stepSize();
}

int SpinBoxWithSlider::decimals() const
{
    return spinbox->decimals();
}

void SpinBoxWithSlider::valueChangedEvent(ppltk::Event* event, double value)
{
    if (event->widget() == spinbox)
        slider->setValue(value);
    else if (event->widget() == slider)
        spinbox->setValue(value);

    ppltk::Event ev(ppltk::Event::ValueChanged);
    ev.setWidget(this);
    EventHandler::valueChangedEvent(&ev, value);
}

pplib::grafix::Size SpinBoxWithSlider::sizeHint() const
{
    pplib::grafix::Size s = spinbox->sizeHint();
    s.width += SPACING;
    s.width += slider->sizeHint().width;
    if (s.height < slider->sizeHint().height) s.height = slider->sizeHint().height;
    return s;
}

pplib::grafix::Size SpinBoxWithSlider::minimumSizeHint() const
{
    pplib::grafix::Size s = spinbox->minimumSizeHint();
    s.width += SPACING;
    s.width += slider->minimumSizeHint().width;
    if (s.height < slider->minimumSizeHint().height) s.height = slider->minimumSizeHint().height;
    return s;
}

} // namespace ppltk