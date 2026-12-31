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

#ifndef DEMO_H_
#define DEMO_H_

#include <memory>
#include <pplib/core/time.h>
#include "ppltk.h"
#include "ppltk/dialog.h"
#include "ppltk/groupbox.h"
#include "ppltk/layout.h"
#include "ppltk/scrollarea.h"
#include "ppltk/treewidget.h"
class FrameRate
{
private:
    int desiredFrameRate;
    int fps;
    int framecount;
    pplib::ppl_time_t lastFpsTime;

public:
    FrameRate();
    void setFrameRate(int fps);
    int getFrameCount() const;
    int getFPS() const;
    void updateFPS();
};

class MainWindow : public ppltk::Window
{
private:
    pplib::grafix::Grafix* gfx;
    ppltk::WindowManager* wm;
    ppltk::WidgetStyle Style;

    ppltk::Frame* menue;
    ppltk::Label* fpsLabel;
    ppltk::Button* fileDialogButton;
    ppltk::Button* colorDialogButton;
    ppltk::Button* exitButton;
    ppltk::FileDialog* fileDialog;
    ppltk::ColorDialog* colorDialog;
    ppltk::ColorWidget* colorWidget;
    ppltk::HBoxLayout* layout_menue;

    ppltk::TabWidget* tab;
    ppltk::Widget* testframe;
    ppltk::TextEdit* text;
    ppltk::TextEdit* smalltext;
    ppltk::ScrollArea* scroll2;
    std::unique_ptr<ppltk::Frame> scrollContent;
    ppltk::TreeWidget* treeWidget;

    ppltk::LineInput* input;
    ppltk::HorizontalSlider* slider;
    ppltk::SpinBox* ageSpinBox;
    ppltk::DoubleSpinBox* doubleSpinBox;
    ppltk::SpinBoxWithSlider* spinBoxWithSlider;
    ppltk::ComboBox *comboBox, *comboBox2;
    ppltk::ListWidget* listWidget;

    FrameRate fps;

    virtual void closeEvent(ppltk::Event* event);
    virtual void mouseClickEvent(ppltk::MouseEvent* event);
    virtual void resizeEvent(ppltk::ResizeEvent* event);

    void createSecondTab(Widget* tabwidget);

public:
    MainWindow();
    ~MainWindow();

    void create(int width, int height, bool fullscreen);
    void updateFrameRate();
};

#endif /* DEMO_H_ */
