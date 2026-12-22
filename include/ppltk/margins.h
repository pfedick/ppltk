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
#ifndef _PPLTK_MARGINS_H
#define _PPLTK_MARGINS_H

#include <pplib/types/string.h>
#include <pplib/grafix/rect.h>
#include <pplib/grafix/size.h>

namespace ppltk
{
class Margins
{
private:
    int _left, _right, _top, _bottom;

public:
    Margins();
    Margins(int left, int top, int right, int bottom);
    inline int left() const
    {
        return _left;
    }
    inline int right() const
    {
        return _right;
    }
    inline int top() const
    {
        return _top;
    }
    inline int bottom() const
    {
        return _bottom;
    }
    bool isNull() const;

    inline void set(int left, int top, int right, int bottom)
    {
        _left = left;
        _top = top;
        _right = right;
        _bottom = bottom;
    }

    inline void setLeft(int left)
    {
        _left = left;
    }
    inline void setRight(int right)
    {
        _right = right;
    }
    inline void setTop(int top)
    {
        _top = top;
    }
    inline void setBottom(int bottom)
    {
        _bottom = bottom;
    }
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

} // namespace ppltk

#endif // _PPLTK_MARGINS_H