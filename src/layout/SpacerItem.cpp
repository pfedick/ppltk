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
#include "ppltk-layout.h"

namespace ppltk
{

using namespace pplib;
using namespace pplib::grafix;

SpacerItem::SpacerItem()
{
    width = 0;
    height = 0;
    hPolicy = SizePolicy::Maximum;
    vPolicy = SizePolicy::Maximum;
}

SpacerItem::SpacerItem(int size)
{
    width = size;
    height = size;
    hPolicy = SizePolicy::Fixed;
    vPolicy = SizePolicy::Fixed;
}

SpacerItem::SpacerItem(int width, int height, SizePolicy::Policy hPolicy, SizePolicy::Policy vPolicy)
{
    this->width = width;
    this->height = height;
    this->hPolicy = hPolicy;
    this->vPolicy = vPolicy;
}

Size SpacerItem::sizeHint() const
{
    return Size(width, height);
}

Size SpacerItem::minimumSize() const
{
    return Size(hPolicy == SizePolicy::Fixed ? width : 0, vPolicy == SizePolicy::Fixed ? height : 0);
}

Size SpacerItem::maximumSize() const
{
    return Size(hPolicy == SizePolicy::Fixed ? width : 65535, vPolicy == SizePolicy::Fixed ? height : 65535);
}

SizePolicy SpacerItem::sizePolicy() const
{
    SizePolicy p;
    p.HorizontalPolicy = hPolicy;
    p.VerticalPolicy = vPolicy;
    return p;
}

void SpacerItem::setGeometry(const Rect& rect)
{
    (void)rect;
}

bool SpacerItem::isSpacer() const
{
    return true;
}

} // namespace ppltk