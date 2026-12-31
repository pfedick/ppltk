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

#include <stdlib.h>
#include <pplib/core.h>
#include <pplib/grafix.h>
#include "demo.h"

#include <SDL3/SDL.h>

int start(int agrc, char** argv)
{

#ifdef _WIN32
    if (setlocale(LC_CTYPE, ".UTF-8") == NULL) {
        printf("setlocale fehlgeschlagen\n");
        throw std::exception();
    }
#else
    if (setlocale(LC_CTYPE, "") == NULL) {
        printf("setlocale fehlgeschlagen\n");
        throw std::exception();
    }
#endif

    if (setlocale(LC_NUMERIC, "C") == NULL) {
        printf("setlocale fuer LC_NUMERIC fehlgeschlagen\n");
        throw std::exception();
    }

    try {
        pplib::grafix::Grafix gfx;
        ppltk::WindowManager_SDL3 wm;

        // Iterate over SDL Renderer
        int num_render_drivers = SDL_GetNumRenderDrivers();
        for (int i = 0; i < num_render_drivers; i++) {
            printf("Driver Name: %s\n", SDL_GetRenderDriver(i));
        }
        fflush(stdout);

        int num_gpu_devices = SDL_GetNumGPUDrivers();
        for (int i = 0; i < num_gpu_devices; i++) {
            printf("GPU Driver Name: %s\n", SDL_GetGPUDriver(i));
        }

        MainWindow win;
        win.create(1280, 720, false);

        // SDL_Renderer *renderer=(SDL_Renderer*)win.getRenderer();
        while (wm.numWindows() > 0) {
            win.updateFrameRate();
            win.clearScreen();
            // win.needsRedraw();
            win.drawWidgets();
            win.presentScreen();

            wm.handleEvents();
        }
    } catch (pplib::Exception& e) {
        e.print();
        return 1;
    }

    // wm.destroyWindow(MainWindow);

    return 0;
}

MainWindow::MainWindow()
{
    gfx = &pplib::grafix::GetGrafix();
    setWindowTitle("pplib8 Toolkit-Demo");
    setBackgroundColor(pplib::grafix::Color(0, 0, 0, 0));
    menue = NULL;
    fpsLabel = NULL;
    fileDialogButton = NULL;
    colorDialogButton = NULL;
    exitButton = NULL;
    fileDialog = NULL;
    colorDialog = NULL;
    colorWidget = NULL;
    testframe = NULL;
    layout_menue = NULL;
    tab = NULL;
    testframe = NULL;
    text = NULL;
    smalltext = NULL;
    scroll2 = NULL;
    treeWidget = NULL;
    input = NULL;
    Style.setStyle(ppltk::WidgetStyle::Dark);
    // Style.labelFont.setSize(20);
    wm = ppltk::GetWindowManager();
    wm->setWidgetStyle(Style);
}

MainWindow::~MainWindow()
{
    if (scroll2 && scrollContent) {
        scroll2->setContent(NULL);
        scrollContent.reset();
    }
}

void MainWindow::create(int width, int height, bool fullscreen)
{
    setWindowSize(width, height);
    // enableFixedUiSize(true, width, height);
    setBackgroundColor(pplib::grafix::Color(92, 92, 92, 92));

    pplib::String debugText;
    debugText.set("Dies ist ein Demo-Text, der über mehrere Zeilen geht.\n"
                  "Hier die zweite Zeile, danach eine Leerzeile\n\n"
                  "Und jetzt kommt ein etwas längerer Text ohne Zeilenumbruch. Dieser muss von selbst umbrechen, "
                  "insbesondere auch, wenn das Fenster verkleinert oder vergrößert wird. Mal schauen, wie gut das "
                  "klappt, wie man es rendert, und wie man da drin navigieren kann. Ok, das sollte jetzt lang "
                  "genug sein.");

    int flags = ppltk::Window::DefaultWindow;
    flags |= ppltk::Window::Resizeable;

    if (fullscreen) {
        flags = ppltk::Window::DefaultFullscreen;
    }
    setFlags(flags);
    ppltk::GetWindowManager()->createWindow(*this);

    menue = new ppltk::Frame(0, 0, this->width(), 32);
    addChild(menue);
    // pplib::grafix::Size menueSize = menue->clientSize();

    layout_menue = new ppltk::HBoxLayout();
    menue->setLayout(layout_menue);

    tab = new ppltk::TabWidget(64, 64, this->width() - 128, this->height() - 92);
    addChild(tab);

    testframe = new ppltk::Widget();
    // testframe->setTransparent(true);
    // addChild(testframe);
    tab->addTab(testframe, "Text Input", wm->Toolbar.getDrawable(68));

    ppltk::Widget* w = new ppltk::Widget();
    tab->addTab(w, "zweites Widget");
    createSecondTab(w);

    // tab->setTabEnabled(1, false);
    // tab->setTabVisible(1, false);

    w = new ppltk::Widget();
    tab->addTab(w, "drittes Widget");

    ppltk::Scrollbar* scroll = new ppltk::Scrollbar(0, 0, 25, 500);
    scroll->setSize(100);
    scroll->setVisibleItems(25);
    w->addChild(scroll);

    // Tab 4: Verschachteltes Layout-Beispiel (VBoxLayout + FormLayout + HBoxLayout)
    ppltk::Widget* layoutTab = new ppltk::Widget();
    tab->addTab(layoutTab, "Layout Demo");

    ppltk::VBoxLayout* mainVBox = new ppltk::VBoxLayout();
    mainVBox->setContentsMargins(12, 12, 12, 12);
    mainVBox->setSpacing(10);

    ppltk::FormLayout* form = new ppltk::FormLayout();
    form->setHorizontalSpacing(10);
    form->setVerticalSpacing(8);

    // Zeile 1: Vorname + Nachname
    ppltk::Label* lblVorname = new ppltk::Label(0, 0, 80, 26, "Vorname:");
    lblVorname->setSizePolicy(ppltk::SizePolicy::Fixed, ppltk::SizePolicy::Fixed);

    ppltk::HBoxLayout* nameRow = new ppltk::HBoxLayout();
    nameRow->setSpacing(8);
    ppltk::LineInput* inVorname = new ppltk::LineInput(0, 0, 120, 26, "");
    inVorname->setSizePolicy(ppltk::SizePolicy::Maximum, ppltk::SizePolicy::Fixed);
    ppltk::Label* lblNachname = new ppltk::Label(0, 0, 80, 26, "Nachname:");
    lblNachname->setSizePolicy(ppltk::SizePolicy::Fixed, ppltk::SizePolicy::Fixed);
    ppltk::LineInput* inNachname = new ppltk::LineInput(0, 0, 120, 26, "");
    inNachname->setSizePolicy(ppltk::SizePolicy::Maximum, ppltk::SizePolicy::Fixed);
    nameRow->addWidget(inVorname);
    nameRow->addWidget(lblNachname);
    nameRow->addWidget(inNachname);
    form->addRow(lblVorname, nameRow);

    // Zeile 2: Straße
    ppltk::Label* lblStrasse = new ppltk::Label(0, 0, 80, 26, "Straße:");
    lblStrasse->setSizePolicy(ppltk::SizePolicy::Fixed, ppltk::SizePolicy::Fixed);
    ppltk::LineInput* inStrasse = new ppltk::LineInput(0, 0, 200, 26, "");
    inStrasse->setSizePolicy(ppltk::SizePolicy::Maximum, ppltk::SizePolicy::Fixed);
    form->addRow(lblStrasse, inStrasse);

    // Zeile 3: PLZ + Ort
    ppltk::Label* lblPlz = new ppltk::Label(0, 0, 80, 26, "PLZ:");
    lblPlz->setSizePolicy(ppltk::SizePolicy::Fixed, ppltk::SizePolicy::Fixed);

    ppltk::HBoxLayout* cityRow = new ppltk::HBoxLayout();
    cityRow->setSpacing(8);
    ppltk::LineInput* inPlz = new ppltk::LineInput(0, 0, 70, 26, "");
    inPlz->setMinSize(70, 26);
    inPlz->setSizePolicy(ppltk::SizePolicy::Fixed, ppltk::SizePolicy::Fixed);
    ppltk::Label* lblOrt = new ppltk::Label(0, 0, 40, 26, "Ort:");
    lblOrt->setSizePolicy(ppltk::SizePolicy::Fixed, ppltk::SizePolicy::Fixed);
    ppltk::LineInput* inOrt = new ppltk::LineInput(0, 0, 150, 26, "");
    inOrt->setSizePolicy(ppltk::SizePolicy::Maximum, ppltk::SizePolicy::Fixed);
    cityRow->addWidget(inPlz);
    cityRow->addWidget(lblOrt);
    cityRow->addWidget(inOrt);
    form->addRow(lblPlz, cityRow);

    // Zeile 4: SpinBoxes
    ppltk::Label* lblAge = new ppltk::Label(0, 0, 80, 26, "Alter:");
    ppltk::HBoxLayout* spinBoxRow = new ppltk::HBoxLayout();
    ageSpinBox = new ppltk::SpinBox(0, 0, 80, 26, 42);
    ageSpinBox->setLimits(0, 2000000000);
    spinBoxRow->addWidget(ageSpinBox);

    ppltk::SpinBox* smallSpinBox = new ppltk::SpinBox(0, 0, 80, 26, 10);
    smallSpinBox->setLimits(0, 100);
    spinBoxRow->addWidget(smallSpinBox);

    doubleSpinBox = new ppltk::DoubleSpinBox(0, 0, 80, 26, 3.141592653589793, 3);
    doubleSpinBox->setLimits(0.0, 9.0);
    spinBoxRow->addWidget(doubleSpinBox);

    spinBoxWithSlider = new ppltk::SpinBoxWithSlider(0, 0, 200, 26, 80);
    spinBoxWithSlider->setLimits(0, 10);
    spinBoxRow->addWidget(spinBoxWithSlider);

    form->addRow(lblAge, spinBoxRow);

    ppltk::HBoxLayout* checkAndRadioRow = new ppltk::HBoxLayout();
    checkAndRadioRow->setSpacing(8);
    checkAndRadioRow->addWidget(new ppltk::CheckBox(0, 0, 26, 26, "Check me"));
    checkAndRadioRow->addWidget(new ppltk::CheckBox(0, 0, 26, 26, "and me"));

    checkAndRadioRow->addWidget(new ppltk::RadioButton(0, 0, 26, 26, "Select me"));
    checkAndRadioRow->addWidget(new ppltk::RadioButton(0, 0, 26, 26, "or me"));
    checkAndRadioRow->addWidget(new ppltk::RadioButton(0, 0, 26, 26, "or me"));
    checkAndRadioRow->addStretch();
    form->addRow(new ppltk::Label(0, 0, 80, 26, "Options:"), checkAndRadioRow);

    ppltk::HBoxLayout* comboBoxRow = new ppltk::HBoxLayout();
    comboBox = new ppltk::ComboBox(0, 0, 150, 26);
    comboBox->addItem("Option 1");
    comboBox->addItem("Option 2");
    comboBox->addItem("Option 3");
    comboBoxRow->addWidget(comboBox);
    form->addRow(new ppltk::Label(0, 0, 80, 26, "ComboBox:"), comboBoxRow);

    ppltk::HBoxLayout* comboBoxRow2 = new ppltk::HBoxLayout();
    comboBox2 = new ppltk::ComboBox(0, 0, 150, 26);
    comboBox2->addItem("Option A");
    comboBox2->addItem("Option B mit Parametern");
    comboBox2->addItem("Option C");
    comboBox2->addItem("Option D");
    comboBox2->addItem("Option E");
    comboBox2->addItem("Option F");
    comboBox2->addItem("Option G");
    comboBox2->addItem("Option H");
    comboBox2->addItem("Option I");
    comboBox2->addItem("Option J");
    comboBox2->addItem("Option K");
    comboBox2->addItem("Option L");
    comboBox2->addItem("Option M");
    comboBox2->addItem("Option N");
    comboBox2->addItem("Option O");

    comboBox2->setMaxVisibleItems(5);
    comboBoxRow2->addWidget(comboBox2);
    comboBoxRow2->addStretch();
    form->addRow(new ppltk::Label(0, 0, 80, 26, "ComboBox 2:"), comboBoxRow2);

    ppltk::HBoxLayout* listWidgetRow = new ppltk::HBoxLayout();
    listWidget = new ppltk::ListWidget(0, 0, 150, 100);
    listWidget->addItem("Item 1");
    listWidget->addItem("Item 2");
    listWidget->addItem("Item 3");
    listWidget->addItem("Item 4");
    listWidget->addItem("Item 5");
    listWidget->addItem("Item 6");
    listWidget->addItem("Item 7");
    listWidget->addItem("Item 8");
    listWidget->addItem("Item 9");
    listWidget->addItem("Item 10");

    listWidgetRow->addWidget(listWidget);
    form->addRow(new ppltk::Label(0, 0, 80, 26, "ListWidget:"), listWidgetRow);

    mainVBox->addLayout(form);
    mainVBox->addStretch();

    // Button-Zeile unten
    ppltk::HBoxLayout* buttonRow = new ppltk::HBoxLayout();
    buttonRow->addStretch();
    ppltk::Button* okBtn = new ppltk::Button(0, 0, 90, 28, "OK");
    okBtn->setMinSize(90, 28);
    okBtn->setSizePolicy(ppltk::SizePolicy::Fixed, ppltk::SizePolicy::Fixed);
    ppltk::Button* cancelBtn = new ppltk::Button(0, 0, 90, 28, "Abbrechen");
    cancelBtn->setMinSize(90, 28);
    cancelBtn->setSizePolicy(ppltk::SizePolicy::Fixed, ppltk::SizePolicy::Fixed);
    buttonRow->addWidget(okBtn);
    buttonRow->addSpacing(200);
    buttonRow->addWidget(cancelBtn);
    buttonRow->addStretch();

    mainVBox->addLayout(buttonRow);
    layoutTab->setLayout(mainVBox);

    // Tab 5: TreeWidget Demo
    ppltk::Widget* treeTab = new ppltk::Widget();
    tab->addTab(treeTab, "TreeWidget");
    ppltk::VBoxLayout* treeLayout = new ppltk::VBoxLayout();
    treeLayout->setContentsMargins(12, 12, 12, 12);
    treeWidget = new ppltk::TreeWidget(0, 0, 600, 400);
    treeWidget->setColumnCount(3);
    treeWidget->setHeaderLabels({ "Name", "Typ", "Option" });
    treeWidget->setColumnWidth(0, 260);
    treeWidget->setColumnWidth(1, 160);
    treeWidget->setColumnWidth(2, 180);

    ppltk::TreeWidgetItem* root1 = new ppltk::TreeWidgetItem(treeWidget, { "Projekt", "Ordner", "" });
    root1->setIcon(0, wm->Toolbar.getDrawable(32));
    root1->setExpanded(true);

    ppltk::TreeWidgetItem* child1 = new ppltk::TreeWidgetItem(root1, { "src", "Unterordner", "" });
    child1->setIcon(0, wm->Toolbar.getDrawable(32));
    child1->setExpanded(true);

    ppltk::TreeWidgetItem* file1 = new ppltk::TreeWidgetItem(child1, { "main.cpp", "C++ Quelle", "" });
    file1->setIcon(0, wm->Toolbar.getDrawable(33));
    treeWidget->setItemWidget(file1, 2, new ppltk::CheckBox(0, 0, 120, 20, "Aktiv"));

    ppltk::TreeWidgetItem* file2 = new ppltk::TreeWidgetItem(child1, { "TreeWidget.cpp", "C++ Quelle", "" });
    file2->setIcon(0, wm->Toolbar.getDrawable(33));
    ppltk::ComboBox* itemCombo = new ppltk::ComboBox(0, 0, 140, 20);
    itemCombo->addItem("Debug");
    itemCombo->addItem("Release");
    treeWidget->setItemWidget(file2, 2, itemCombo);

    ppltk::TreeWidgetItem* root2 = new ppltk::TreeWidgetItem(treeWidget, { "Dokumentation", "Ordner", "Nur Lesen" });
    root2->setIcon(0, wm->Toolbar.getDrawable(32));
    new ppltk::TreeWidgetItem(root2, { "README.md", "Markdown", "" });

    treeLayout->addWidget(treeWidget);
    treeTab->setLayout(treeLayout);

    tab->setCurrentIndex(0);

    text = new ppltk::TextEdit(0, 40, testframe->clientSize().width, testframe->clientSize().height - 40);

    text->setText(debugText);
    text->setEventHandler(this);
    testframe->addChild(text);

    input = new ppltk::LineInput(0, 0, testframe->clientSize().width, 30, "Ein einzeiliger Test Text");
    testframe->addChild(input);

    ppltk::Label* label = new ppltk::Label(0, 0, 40, 30, "FPS:");
    pplib::grafix::Size ss = label->sizeHint();
    pplib::PrintDebug("FPS Label: %d x %d\n", ss.width, ss.height);
    layout_menue->addWidget(label);

    fpsLabel = new ppltk::Label(40, 0, 80, 30, "0", ppltk::Label::Inset);
    fpsLabel->setMinSize(80, 30);
    ss = fpsLabel->sizeHint();
    pplib::PrintDebug("FPS: %d x %d\n", ss.width, ss.height);
    layout_menue->addWidget(fpsLabel);

    ppltk::SpacerItem* spacer = new ppltk::SpacerItem(0, 0, ppltk::SizePolicy::Maximum);

    layout_menue->addSpacer(spacer);

    fileDialogButton = new ppltk::Button(0, 0, 120, 30, "FileDialog", wm->Toolbar.getDrawable(32));
    fileDialogButton->setEventHandler(this);
    layout_menue->addWidget(fileDialogButton);

    colorDialogButton = new ppltk::Button(0, 0, 120, 30, "ColorDialog");
    colorDialogButton->setEventHandler(this);
    layout_menue->addWidget(colorDialogButton);

    colorWidget = new ppltk::ColorWidget(0, 0, 48, 30);
    colorWidget->setColor(pplib::grafix::Color(255, 128, 0, 255));
    layout_menue->addWidget(colorWidget);

    //layout_menue->addSpacer(new ppltk::SpacerItem());

    exitButton = new ppltk::Button(menue->width() - 100, 0, 100, 30, "Exit", wm->Toolbar.getDrawable(68));
    exitButton->setEventHandler(this);
    ss = exitButton->sizeHint();
    pplib::PrintDebug("Button Size: %dx%d\n", ss.width, ss.height);
    layout_menue->addWidget(exitButton);

    tab->setCurrentIndex(3);
}

void MainWindow::createSecondTab(Widget* tabwidget)
{
    pplib::String debugText;
    debugText.set("Dies ist ein Demo-Text, der über mehrere Zeilen geht.\n"
                  "Hier die zweite Zeile, danach eine Leerzeile\n\n"
                  "Und jetzt kommt ein etwas längerer Text ohne Zeilenumbruch. Dieser muss von selbst umbrechen, "
                  "insbesondere auch, wenn das Fenster verkleinert oder vergrößert wird. Mal schauen, wie gut das "
                  "klappt, wie man es rendert, und wie man da drin navigieren kann. Ok, das sollte jetzt lang "
                  "genug sein.");

    ppltk::HBoxLayout* mainHBox = new ppltk::HBoxLayout();
    //mainHBox->setContentsMargins(12, 12, 12, 12);
    //mainHBox->setSpacing(10);

    // Group Left bekommt stretch 1 und nimmt damit den gesamten uebrigen
    // Platz auf; die leere Group Right (stretch 0) bleibt bei ihrer sizeHint.
    ppltk::GroupBox* groupBox1 = new ppltk::GroupBox(0, 0, 200, 400, "Group Left");
    //groupBox1->setMaxSize(200, 9999999);
    mainHBox->addWidget(groupBox1, 1);

    // Die GroupBox bleibt ausserhalb der ScrollArea. Nur ihr Inhalt ist
    // bewusst groesser als der Viewport, damit beide Scroll-Achsen sichtbar sind.
    ppltk::GroupBox* groupBox2 = new ppltk::GroupBox(0, 0, 320, 400, "Group 2");
    ppltk::VBoxLayout* gb2box = new ppltk::VBoxLayout();
    groupBox2->setLayout(gb2box);

    scroll2 = new ppltk::ScrollArea(0, 0, 320, 400);
    scrollContent.reset(new ppltk::Frame(0, 0, 700, 600));
    ppltk::VBoxLayout* contentLayout = new ppltk::VBoxLayout();
    scrollContent->setLayout(contentLayout);
    contentLayout->addWidget(new ppltk::Label(0, 0, 200, 40, "ScrollArea Text"));
    ppltk::TextEdit* wide = new ppltk::TextEdit(0, 0, 700, 600);
    wide->setText(debugText);
    contentLayout->addWidget(wide);
    scroll2->setContent(scrollContent.get());
    gb2box->addWidget(scroll2);
    mainHBox->addWidget(groupBox2, 1);

    ppltk::VBoxLayout* leftVBox = new ppltk::VBoxLayout();
    groupBox1->setLayout(leftVBox);

    smalltext = new ppltk::TextEdit(0, 40, 200, 400);
    smalltext->setText(debugText);
    leftVBox->addWidget(new ppltk::Label(0, 0, 200, 40, "Small Text"));
    leftVBox->addWidget(smalltext);

    tabwidget->setLayout(mainHBox);
}

void MainWindow::closeEvent(ppltk::Event* event)
{
    if (fileDialog && event->widget() == fileDialog) {
        fileDialog->deleteLater();
        fileDialog = NULL;
        event->accept();
        return;
    }
    if (colorDialog && event->widget() == colorDialog) {
        if (colorDialog->state() == ppltk::ColorDialog::DialogState::OK) {
            pplib::grafix::Color c = colorDialog->selectedColor();
            char buf[64];
            snprintf(buf, sizeof(buf), "R:%d G:%d B:%d", c.red(), c.green(), c.blue());
            fpsLabel->setText(buf);
        }
        colorDialog->deleteLater();
        colorDialog = NULL;
        event->accept();
        return;
    }
    ppltk::WindowManager* wm = ppltk::GetWindowManager();
    wm->destroyWindow(*this);
    event->accept();
}

void MainWindow::mouseClickEvent(ppltk::MouseEvent* event)
{
    Widget* w = event->widget();
    if (w == fileDialogButton) {
        if (!fileDialog) {
            fileDialog = new ppltk::FileDialog(this, 640, 480, ppltk::FileDialog::FileMode::ExistingFile);
            fileDialog->setEventHandler(this);
            addChild(fileDialog);
        } else {
            toTop(fileDialog);
        }
        event->accept();
        return;
    }
    if (w == colorDialogButton) {
        if (!colorDialog) {
            colorDialog = new ppltk::ColorDialog(this, 560, 560);
            colorDialog->setEventHandler(this);
            addChild(colorDialog);
        } else {
            toTop(colorDialog);
        }
        event->accept();
        return;
    }
    if (w == exitButton) {
        ppltk::WindowManager* wm = ppltk::GetWindowManager();
        wm->destroyWindow(*this);
        event->accept();
    }
}

void MainWindow::resizeEvent(ppltk::ResizeEvent* event)
{

    if (tab) tab->setSize(this->width() - 128, this->height() - 92);
    if (menue) menue->setWidth(this->width());

    // if (testframe) testframe->setSize(tab->clientSize());
    if (text) text->setSize(testframe->clientSize().width, testframe->clientSize().height - 40);
    // text->setSize(200, testframe->clientSize().height - 40);
    if (input) input->setSize(testframe->clientSize().width, 30);
    // smalltext wird vom VBoxLayout der GroupBox gesized, kein manuelles Resize noetig
    event->accept();
}

void MainWindow::updateFrameRate()
{
    fps.updateFPS();
    fpsLabel->setText(pplib::ToString("%d", fps.getFPS()));
}

FrameRate::FrameRate()
{
    desiredFrameRate = 0;
    fps = 0;
    lastFpsTime = pplib::GetTime();
    framecount = 0;
}

void FrameRate::setFrameRate(int fps)
{
    desiredFrameRate = fps;
}

int FrameRate::getFPS() const
{
    return fps;
}

void FrameRate::updateFPS()
{
    framecount++;
    pplib::ppl_time_t now = pplib::GetTime();
    if (now > lastFpsTime) {
        lastFpsTime = now;
        fps = framecount;
        framecount = 0;
    }
}

#ifdef WIN32
int WinMain()
{
    return start(__argc, __argv);
}
#endif

int main(int argc, char** argv)
{
    return start(argc, argv);
}
