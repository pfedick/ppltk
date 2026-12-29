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

namespace ppltk
{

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
    ppl7::String WindowTitle;
    ppl7::grafix::Image WindowIcon;
    ppl7::grafix::Image widget_drawable;
    ppl7::grafix::Color myBackground;
    ppltk::Button* ok_button;
    ppltk::Button* copy_button;
    ppltk::Button* paste_button;
    ppltk::Button* test_button;
    ppltk::Button* reset_button;
    ppltk::Button* close_button;
    ppl7::grafix::Point move_start;
    ppltk::Frame* client_frame;

    bool drag_started;
    int drag_offset;
    ppl7::grafix::Point drag_start_pos;

public:
    Dialog(ppltk::Window* parent, int width, int height, int buttons = Buttons::OK);
    Dialog(int width, int height, int buttons = Buttons::OK);
    ~Dialog();

    void addChild(Widget* w);
    void removeChild(Widget* w);
    void destroyChilds();
    ppl7::grafix::Rect clientRect() const;
    ppl7::grafix::Size clientSize() const;

    const ppl7::String& windowTitle() const;
    void setWindowTitle(const ppl7::String& title);
    const ppl7::grafix::Drawable& windowIcon() const;
    void setWindowIcon(const ppl7::grafix::Drawable& icon);
    const ppl7::grafix::Color& backgroundColor() const;
    void setBackgroundColor(const ppl7::grafix::Color& c);
    virtual void paint(ppl7::grafix::Drawable& draw);
    virtual void mouseDownEvent(ppltk::MouseEvent* event);
    virtual void dialogButtonEvent(Dialog::Buttons button);
    void mouseClickEvent(ppltk::MouseEvent* event) override;

    virtual void mouseUpEvent(ppltk::MouseEvent* event);
    virtual void lostFocusEvent(ppltk::FocusEvent* event);
    virtual void mouseMoveEvent(ppltk::MouseEvent* event);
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
#ifdef WIN32
    ppltk::ComboBox* drives_combobox;
#endif
    bool matchFilter(const ppl7::String& filename) const;

    DialogState my_state;
    std::list<ppl7::String> filter;

public:
    FileDialog(ppltk::Window* parent, int width, int height, FileMode mode = FileMode::AnyFile);
    ~FileDialog();

    int custom_id;

    ppl7::String directory() const;
    ppl7::String filename() const;
    DialogState state() const;

    void setFilename(const ppl7::String& filename);
    void setDirectory(const ppl7::String& path);
    void setFilter(const ppl7::String& patternlist);

    void mouseDblClickEvent(ppltk::MouseEvent* event) override;
    void mouseDownEvent(ppltk::MouseEvent* event) override;
    void mouseClickEvent(ppltk::MouseEvent* event) override;
    void valueChangedEvent(ppltk::Event* event, int value) override;
    void keyDownEvent(ppltk::KeyEvent* event) override;
    void closeEvent(ppltk::Event* event) override;
};

} // namespace ppltk

#endif // _PPLTK_DIALOG_H
