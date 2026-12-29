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

#ifndef _PPLTK_DIALOG_H
#define _PPLTK_DIALOG_H

#include <list>
#include <pplib/types/string.h>
#include <pplib/grafix/color.h>
#include <pplib/grafix/image.h>
#include <pplib/grafix/point.h>
#include <pplib/grafix/rect.h>
#include <pplib/grafix/size.h>
#include <ppltk/widget.h>

namespace ppltk
{

class Window;
class Button;
class Frame;
class LineInput;
class ListWidget;
class ComboBox;
class Layout;

class Dialog : public ppltk::Widget
{
public:
    enum Buttons
    {
        None = 0,
        OK = 1,
        Copy = 2,
        Paste = 4,
        CopyAndPaste = 6,
        Test = 8,
        Reset = 16
    };

private:
    pplib::String WindowTitle;
    pplib::grafix::Image WindowIcon;
    pplib::grafix::Image widget_drawable;
    pplib::grafix::Color myBackground;
    ppltk::Button* ok_button;
    ppltk::Button* copy_button;
    ppltk::Button* paste_button;
    ppltk::Button* test_button;
    ppltk::Button* reset_button;
    ppltk::Button* close_button;
    pplib::grafix::Point move_start;
    ppltk::Frame* client_frame;

    bool drag_started;
    int drag_offset;
    pplib::grafix::Point drag_start_pos;

public:
    Dialog(ppltk::Window* parent, int width, int height, int buttons = Buttons::OK);
    Dialog(int width, int height, int buttons = Buttons::OK);
    ~Dialog();

    void addChild(Widget* w);
    void removeChild(Widget* w);
    void destroyChilds();
    pplib::grafix::Rect clientRect() const;
    pplib::grafix::Size clientSize() const;
    void setLayout(Layout* layout);
    Layout* layout() const;
    void invalidateLayout();
    void recalculateLayout();

    const pplib::String& windowTitle() const;
    void setWindowTitle(const pplib::String& title);
    const pplib::grafix::Drawable& windowIcon() const;
    void setWindowIcon(const pplib::grafix::Drawable& icon);
    const pplib::grafix::Color& backgroundColor() const;
    void setBackgroundColor(const pplib::grafix::Color& c);
    void paint(pplib::grafix::Drawable& draw) override;
    void mouseDownEvent(ppltk::MouseEvent* event) override;
    virtual void dialogButtonEvent(Dialog::Buttons button);
    void mouseClickEvent(ppltk::MouseEvent* event) override;

    void mouseUpEvent(ppltk::MouseEvent* event) override;
    void lostFocusEvent(ppltk::FocusEvent* event) override;
    void mouseMoveEvent(ppltk::MouseEvent* event) override;
};

class FileDialog : public Dialog
{
public:
    enum class FileMode
    {
        AnyFile = 0,
        ExistingFile,
        Directory
    };

    enum class DialogState
    {
        Open = 0,
        OK,
        Aborted
    };

private:
    ppltk::Button* ok_button;
    ppltk::Button* cancel_button;
    ppltk::LineInput* path_lineinput;
    ppltk::LineInput* filename_lineinput;
    ppltk::ListWidget* dir_list;
    ppltk::ListWidget* file_list;
#ifdef _WIN32
    ppltk::ComboBox* drives_combobox;
#endif
    bool matchFilter(const pplib::String& filename) const;

    DialogState my_state;
    std::list<pplib::String> filter;

public:
    FileDialog(ppltk::Window* parent, int width, int height, FileMode mode = FileMode::AnyFile);
    ~FileDialog();

    int custom_id;

    pplib::String directory() const;
    pplib::String filename() const;
    DialogState state() const;

    void setFilename(const pplib::String& filename);
    void setDirectory(const pplib::String& path);
    void setFilter(const pplib::String& patternlist);

    void mouseDblClickEvent(ppltk::MouseEvent* event) override;
    void mouseDownEvent(ppltk::MouseEvent* event) override;
    void mouseClickEvent(ppltk::MouseEvent* event) override;
    void valueChangedEvent(ppltk::Event* event, int value) override;
    void keyDownEvent(ppltk::KeyEvent* event) override;
    void closeEvent(ppltk::Event* event) override;
};

} // namespace ppltk

#endif // _PPLTK_DIALOG_H
