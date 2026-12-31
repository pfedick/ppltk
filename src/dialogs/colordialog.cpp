#include "ppltk.h"
#include "ppltk/dialog.h"
#include "ppltk/layout.h"

#include <cmath>

namespace ppltk
{
using namespace pplib;
using namespace pplib::grafix;

// Farbumrechnung im Bereichsschema des Windows-ChooseColor-Dialogs:
// Farbton 0..239, Saeettigung und Helligkeit 0..240, RGB je Kanal 0..255.
// Gerechnet wird mit Standard-HSL (Farbton 0..360, S/L 0..1) und
// Umrechnung der Bereichsgroessen.

static Color hslToRgb(double hue, double sat, double lum)
{
    double c = (1 - fabs(2 * lum - 1)) * sat;
    double hp = hue / 60.0;
    double x = c * (1 - fabs(fmod(hp, 2.0) - 1.0));
    double r1 = 0, g1 = 0, b1 = 0;

    if (hp < 1) {
        r1 = c;
        g1 = x;
    } else if (hp < 2) {
        r1 = x;
        g1 = c;
    } else if (hp < 3) {
        g1 = c;
        b1 = x;
    } else if (hp < 4) {
        g1 = x;
        b1 = c;
    } else if (hp < 5) {
        r1 = x;
        b1 = c;
    } else {
        r1 = c;
        b1 = x;
    }

    double m = lum - c / 2;
    auto clamp255 = [](double v) -> uint8_t {
        int i = (int)floor(v * 255.0 + 0.5);
        if (i < 0) i = 0;
        if (i > 255) i = 255;
        return (uint8_t)i;
    };
    return Color(clamp255(r1 + m), clamp255(g1 + m), clamp255(b1 + m));
}

// Umrechnung RGB -> (hue 0..239, sat 0..240, lum 0..240).
// Wird ab Charge 3 von ColorDialog verwendet.
[[maybe_unused]] static void rgbToHsl(uint8_t r8, uint8_t g8, uint8_t b8, int& hue, int& sat, int& lum)
{
    double r = r8 / 255.0, g = g8 / 255.0, b = b8 / 255.0;
    double max = fmax(r, fmax(g, b));
    double min = fmin(r, fmin(g, b));
    double d = max - min;
    double l = (max + min) / 2.0;
    double h = 0, s = 0;

    if (d > 0) {
        s = (l < 0.5) ? d / (max + min) : d / (2.0 - max - min);
        if (max == r)
            h = fmod(60.0 * ((g - b) / d), 360.0);
        else if (max == g)
            h = 60.0 * ((b - r) / d) + 120.0;
        else
            h = 60.0 * ((r - g) / d) + 240.0;
        if (h < 0) h += 360.0;
    }

    hue = (int)floor(h * 240.0 / 360.0 + 0.5);
    if (hue > 239) hue = 239;
    sat = (int)floor(s * 240.0 + 0.5);
    if (sat > 240) sat = 240;
    lum = (int)floor(l * 240.0 + 0.5);
    if (lum > 240) lum = 240;
}


// Grundfarben wie im Windows-Farbdialog: Spalten = Farbspektrum
// (Rot ueber Gelb/Gruen/Cyan/Blau bis Pink), Zeilen = zunehmend
// dunkler, letzte Zeile Graubuene plus Schwarz/Weiss.
static const pplib::grafix::Color BasicColors[6][8] = {
    { Color(0xFF, 0x80, 0x80), Color(0xFF, 0xFF, 0x80), Color(0x80, 0xFF, 0x80), Color(0x00, 0xFF, 0x80),
      Color(0x80, 0xFF, 0xFF), Color(0x00, 0x80, 0xFF), Color(0xFF, 0x80, 0xC0), Color(0xFF, 0x80, 0xFF) },
    { Color(0xFF, 0x00, 0x00), Color(0xFF, 0xFF, 0x00), Color(0x80, 0xFF, 0x00), Color(0x00, 0xFF, 0x40),
      Color(0x00, 0xFF, 0xFF), Color(0x00, 0x80, 0xC0), Color(0x80, 0x80, 0xC0), Color(0xFF, 0x00, 0xFF) },
    { Color(0x80, 0x40, 0x40), Color(0xFF, 0x80, 0x40), Color(0x00, 0xFF, 0x00), Color(0x00, 0x80, 0x80),
      Color(0x00, 0x40, 0x80), Color(0x80, 0x80, 0xFF), Color(0x80, 0x00, 0x40), Color(0xFF, 0x00, 0x80) },
    { Color(0x80, 0x00, 0x00), Color(0xFF, 0x80, 0x00), Color(0x00, 0x80, 0x00), Color(0x00, 0x80, 0x40),
      Color(0x00, 0x00, 0xFF), Color(0x00, 0x00, 0xA0), Color(0x80, 0x00, 0x80), Color(0x80, 0x00, 0xFF) },
    { Color(0x40, 0x00, 0x00), Color(0x80, 0x40, 0x00), Color(0x00, 0x40, 0x00), Color(0x00, 0x40, 0x40),
      Color(0x00, 0x00, 0x80), Color(0x00, 0x00, 0x40), Color(0x40, 0x00, 0x40), Color(0x80, 0x00, 0x40) },
    { Color(0x00, 0x00, 0x00), Color(0x80, 0x80, 0x00), Color(0x80, 0x80, 0x40), Color(0x80, 0x80, 0x80),
      Color(0x40, 0x80, 0x80), Color(0xC0, 0xC0, 0xC0), Color(0x40, 0x00, 0x40), Color(0xFF, 0xFF, 0xFF) },
};

// Helper-Widgets des ColorDialogs (Implementierungsdetails,
// keine oeffentliche API). Farbmodel wie Win32 ChooseColor:
// Farbton 0..239, Saeettigung/Helligkeit 0..240, RGB je Kanal 0..255.

// Die Farbverlaechsflaeche zeigt Farbton/Saettigung bei fester
// Anzeigehelligkeit (mittlere Helligkeit); die gewaehlte Helligkeit
// liefert die Luminanzleiste, damit der Verlauf nicht mitabdunkelt.
static const int SQUARE_DISPLAY_LUM = 120;

class ColorSquareWidget : public Widget
{
private:
    int myHue;        // 0..239
    int mySaturation; // 0..240
    bool drag_started;
    pplib::grafix::Image gradient; // Zwischenspeicher fuer den Verlauf
    void updateFromPosition(const pplib::grafix::Point& p);
    void notifyChanged();
    void rebuildGradient();

public:
    ColorSquareWidget(int x, int y, int width, int height);
    ~ColorSquareWidget();

    void setHue(int hue);        // 0..239
    void setSaturation(int sat); // 0..240
    int hue() const;
    int saturation() const;

    void paint(pplib::grafix::Drawable& draw) override;
    void mouseDownEvent(ppltk::MouseEvent* event) override;
    void mouseUpEvent(ppltk::MouseEvent* event) override;
    void mouseMoveEvent(ppltk::MouseEvent* event) override;
    void lostFocusEvent(ppltk::FocusEvent* event) override;
};

class LuminanceBarWidget : public Widget
{
private:
    int myHue;        // 0..239 (nur fuer die Darstellung des Verlaufs)
    int mySaturation; // 0..240 (nur fuer die Darstellung des Verlaufs)
    int myLightness;  // 0..240
    bool drag_started;
    pplib::grafix::Image gradient; // Zwischenspeicher fuer den Verlauf
    int gradient_hue;              // Farbton, mit dem der Verlauf gebaut wurde
    int gradient_sat;              // Saeettigung, mit der der Verlauf gebaut wurde
    void updateFromPosition(const pplib::grafix::Point& p);
    void notifyChanged();
    void rebuildGradient();

public:
    LuminanceBarWidget(int x, int y, int width, int height);
    ~LuminanceBarWidget();

    void setLightness(int light); // 0..240
    void setHue(int hue);         // 0..239, nur Darstellung
    void setSaturation(int sat);  // 0..240, nur Darstellung
    int lightness() const;

    void paint(pplib::grafix::Drawable& draw) override;
    void mouseDownEvent(ppltk::MouseEvent* event) override;
    void mouseUpEvent(ppltk::MouseEvent* event) override;
    void mouseMoveEvent(ppltk::MouseEvent* event) override;
    void lostFocusEvent(ppltk::FocusEvent* event) override;
};

class ColorPaletteWidget : public Widget
{
private:
    std::vector<pplib::grafix::Color> colors;
    int myColumns, myRows;
    int cellSize; // Kantenlaenge einer Farbprobe in Pixel
    int spacing;  // Abstand zwischen den Proben

    // Liefert Spalte/Zeile unter Pixel p oder {-1,-1}, wenn p nicht
    // auf einer Farbprobe liegt.
    void cellAt(const pplib::grafix::Point& p, int& x, int& y) const;

public:
    ColorPaletteWidget(int x, int y, int columns, int rows,
                       int cellSize = 16, int spacing = 2);
    ~ColorPaletteWidget();

    void setColors(const std::vector<pplib::grafix::Color>& colors);
    // Liefert true, wenn p auf einer Farbprobe liegt.
    bool colorAt(const pplib::grafix::Point& p, int& index) const;
    pplib::grafix::Color colorAt(int index) const;
    size_t count() const;
    void paint(pplib::grafix::Drawable& draw) override;
};

ColorSquareWidget::ColorSquareWidget(int x, int y, int width, int height)
    : Widget(x, y, width, height)
{
    myHue = 0;
    mySaturation = 0;
    drag_started = false;
    rebuildGradient();
}

ColorSquareWidget::~ColorSquareWidget()
{
}

void ColorSquareWidget::setHue(int hue)
{
    if (hue < 0) hue = 0;
    if (hue > 239) hue = 239;
    if (hue != myHue) {
        myHue = hue;
        needsRedraw();
    }
}

void ColorSquareWidget::setSaturation(int sat)
{
    if (sat < 0) sat = 0;
    if (sat > 240) sat = 240;
    if (sat != mySaturation) {
        mySaturation = sat;
        needsRedraw();
    }
}

int ColorSquareWidget::hue() const
{
    return myHue;
}

int ColorSquareWidget::saturation() const
{
    return mySaturation;
}

// X-Achse: Farbton (0 links, 239 rechts), Y-Achse: Saeettigung
// (240 oben, 0 unten).
void ColorSquareWidget::updateFromPosition(const pplib::grafix::Point& p)
{
    int w = width() - 1;
    int h = height() - 1;
    int hue = (w > 0) ? (p.x * 239) / w : 0;
    int sat = (h > 0) ? ((h - p.y) * 240) / h : 0;
    setHue(hue);
    setSaturation(sat);
    notifyChanged();
}

void ColorSquareWidget::notifyChanged()
{
    // Die Flaeche zeigt nur Farbton und Saeettigung bei fester
    // Anzeigehelligkeit; die gewaehlte Helligkeit kommt aus der Leiste.
    ppltk::Event ev(ppltk::Event::ValueChanged);
    ev.setCustomId(0); // Hue/Sat-Aenderungen
    ev.setWidget(this);
    EventHandler::valueChangedEvent(&ev, (double)myHue);
}

void ColorSquareWidget::rebuildGradient()
{
    int w = width();
    int h = height();
    gradient.create(w, h);
    for (int y = 0; y < h; y++) {
        int sat = (h > 1) ? ((h - 1 - y) * 240) / (h - 1) : 240;
        for (int x = 0; x < w; x++) {
            int hue = (w > 1) ? (x * 239) / (w - 1) : 0;
            pplib::grafix::Color c = hslToRgb(hue * 360.0 / 240.0, sat / 240.0, SQUARE_DISPLAY_LUM / 240.0);
            gradient.putPixel(x, y, c);
        }
    }
}

void ColorSquareWidget::paint(pplib::grafix::Drawable& draw)
{
    // Der Verlauf wird bei einer Groessenaenderung (z.B. durch das
    // Layout) neu aufgebaut, sonst deckt der Cache nur den alten
    // Bereich ab und der Rand bleibt ungemalt.
    if ((int)gradient.width() != width() || (int)gradient.height() != height()) {
        rebuildGradient();
    }
    draw.blt(gradient, 0, 0);
    // Marker fuer die aktuelle Position
    int w = width(), h = height();
    int mx = (w > 1) ? (myHue * (w - 1)) / 239 : 0;
    int my = (h > 1) ? h - 1 - (mySaturation * (h - 1)) / 240 : 0;
    pplib::grafix::Color black(0, 0, 0, 255);
    pplib::grafix::Color white(255, 255, 255, 255);
    draw.line(mx - 5, my, mx + 6, my, black);
    draw.line(mx - 5, my + 1, mx + 6, my + 1, white);
    draw.line(mx, my - 5, mx, my + 6, black);
    draw.line(mx + 1, my - 5, mx + 1, my + 6, white);
}

void ColorSquareWidget::mouseDownEvent(ppltk::MouseEvent* event)
{
    if (event->button == MouseState::Left) {
        drag_started = true;
        updateFromPosition(event->p);
        ppltk::GetWindowManager()->grabMouse(this);
    }
}

void ColorSquareWidget::mouseUpEvent(ppltk::MouseEvent* event)
{
    if (drag_started) {
        drag_started = false;
        ppltk::GetWindowManager()->releaseMouse(this);
    }
}

void ColorSquareWidget::mouseMoveEvent(ppltk::MouseEvent* event)
{
    if (drag_started) {
        updateFromPosition(event->p);
    }
}

void ColorSquareWidget::lostFocusEvent(ppltk::FocusEvent* event)
{
    if (drag_started) {
        drag_started = false;
        ppltk::GetWindowManager()->releaseMouse(this);
    }
}

LuminanceBarWidget::LuminanceBarWidget(int x, int y, int width, int height)
    : Widget(x, y, width, height)
{
    myHue = 0;
    mySaturation = 240;
    myLightness = 120;
    drag_started = false;
    gradient_hue = -1;
    gradient_sat = -1;
    rebuildGradient();
}

LuminanceBarWidget::~LuminanceBarWidget()
{
}

void LuminanceBarWidget::setLightness(int light)
{
    if (light < 0) light = 0;
    if (light > 240) light = 240;
    if (light != myLightness) {
        myLightness = light;
        needsRedraw();
    }
}

void LuminanceBarWidget::setHue(int hue)
{
    if (hue < 0) hue = 0;
    if (hue > 239) hue = 239;
    if (hue != myHue) {
        myHue = hue;
        rebuildGradient();
        needsRedraw();
    }
}

void LuminanceBarWidget::setSaturation(int sat)
{
    if (sat < 0) sat = 0;
    if (sat > 240) sat = 240;
    if (sat != mySaturation) {
        mySaturation = sat;
        rebuildGradient();
        needsRedraw();
    }
}

int LuminanceBarWidget::lightness() const
{
    return myLightness;
}

// Vertikal: Helligkeit 240 oben, 0 unten.
void LuminanceBarWidget::updateFromPosition(const pplib::grafix::Point& p)
{
    int h = height() - 1;
    int lum = (h > 0) ? ((h - p.y) * 240) / h : 0;
    setLightness(lum);
    notifyChanged();
}

void LuminanceBarWidget::notifyChanged()
{
    pplib::grafix::Color c = hslToRgb(myHue * 360.0 / 240.0, mySaturation / 240.0, myLightness / 240.0);
    ppltk::Event ev(ppltk::Event::ValueChanged);
    ev.setCustomId(1); // Helligkeits-Aenderungen
    ev.setWidget(this);
    EventHandler::valueChangedEvent(&ev, (double)c.red());
}

void LuminanceBarWidget::rebuildGradient()
{
    int w = width();
    int h = height();
    gradient.create(w, h);
    for (int y = 0; y < h; y++) {
        int lum = (h > 1) ? ((h - 1 - y) * 240) / (h - 1) : 240;
        pplib::grafix::Color c = hslToRgb(myHue * 360.0 / 240.0, mySaturation / 240.0, lum / 240.0);
        for (int x = 0; x < w; x++) {
            gradient.putPixel(x, y, c);
        }
    }
    gradient_hue = myHue;
    gradient_sat = mySaturation;
}

void LuminanceBarWidget::paint(pplib::grafix::Drawable& draw)
{
    // Neu bauen bei Farbton/Saettigung-Wechsel und wenn sich die
    // Groesse geaendert hat (Layout), sonst bleibt ein Rand ungemalt.
    if (gradient_hue != myHue || gradient_sat != mySaturation ||
        (int)gradient.width() != width() || (int)gradient.height() != height()) {
        rebuildGradient();
    }
    draw.blt(gradient, 0, 0);
    // Marker fuer die aktuelle Position
    int w = width(), h = height();
    int my = (h > 1) ? h - 1 - (myLightness * (h - 1)) / 240 : 0;
    pplib::grafix::Color black(0, 0, 0, 255);
    pplib::grafix::Color white(255, 255, 255, 255);
    draw.line(0, my, w - 1, my, black);
    draw.line(0, my + 1, w - 1, my + 1, white);
}

void LuminanceBarWidget::mouseDownEvent(ppltk::MouseEvent* event)
{
    if (event->button == MouseState::Left) {
        drag_started = true;
        updateFromPosition(event->p);
        ppltk::GetWindowManager()->grabMouse(this);
    }
}

void LuminanceBarWidget::mouseUpEvent(ppltk::MouseEvent* event)
{
    if (drag_started) {
        drag_started = false;
        ppltk::GetWindowManager()->releaseMouse(this);
    }
}

void LuminanceBarWidget::mouseMoveEvent(ppltk::MouseEvent* event)
{
    if (drag_started) {
        updateFromPosition(event->p);
    }
}

void LuminanceBarWidget::lostFocusEvent(ppltk::FocusEvent* event)
{
    if (drag_started) {
        drag_started = false;
        ppltk::GetWindowManager()->releaseMouse(this);
    }
}

ColorPaletteWidget::ColorPaletteWidget(int x, int y, int columns, int rows, int cellSize, int spacing)
    : Widget(x, y,
             columns * cellSize + (columns - 1) * spacing,
             rows * cellSize + (rows - 1) * spacing)
{
    myColumns = columns;
    myRows = rows;
    this->cellSize = cellSize;
    this->spacing = spacing;
}

ColorPaletteWidget::~ColorPaletteWidget()
{
}

void ColorPaletteWidget::setColors(const std::vector<pplib::grafix::Color>& colors)
{
    this->colors = colors;
    needsRedraw();
}

// Liefert die Zeile/Spalte unter Pixel p (widget-lokal) oder false,
// wenn p ausserhalb des Rasters liegt.
void ColorPaletteWidget::cellAt(const pplib::grafix::Point& p, int& x, int& y) const
{
    int step = cellSize + spacing;
    x = -1;
    y = -1;
    if (p.x < 0 || p.y < 0) return;
    int cx = p.x / step;
    int cy = p.y / step;
    // Klick muss auf der Farbprobe selbst liegen, nicht im Abstand
    if (p.x - cx * step >= cellSize || p.y - cy * step >= cellSize) return;
    if (cx >= myColumns || cy >= myRows) return;
    x = cx;
    y = cy;
}

bool ColorPaletteWidget::colorAt(const pplib::grafix::Point& p, int& index) const
{
    int x, y;
    cellAt(p, x, y);
    if (x < 0 || y < 0) return false;
    index = y * myColumns + x;
    if (index >= (int)colors.size()) return false;
    return true;
}

pplib::grafix::Color ColorPaletteWidget::colorAt(int index) const
{
    if (index < 0 || index >= (int)colors.size())
        return pplib::grafix::Color(0, 0, 0, 255);
    return colors[index];
}

size_t ColorPaletteWidget::count() const
{
    return colors.size();
}

void ColorPaletteWidget::paint(pplib::grafix::Drawable& draw)
{
    // Zellrahmen wie Frame::Upset: heller Rand oben/links,
    // Schatten unten/rechts -> 3D-Effekt wie im Windows-Dialog.
    const WidgetStyle& wstyle = GetWidgetStyle();
    const Color& light = wstyle.frameBorderColorLight;
    const Color& shadow = wstyle.frameBorderColorShadow;
    int step = cellSize + spacing;
    for (int y = 0; y < myRows; y++) {
        for (int x = 0; x < myColumns; x++) {
            int index = y * myColumns + x;
            int x1 = x * step;
            int y1 = y * step;
            int x2 = x1 + cellSize - 1;
            int y2 = y1 + cellSize - 1;
            Color c = (index < (int)colors.size()) ? colors[index] : Color(0, 0, 0, 255);
            draw.fillRect(x1, y1, x2, y2, c);
            draw.line(x1, y1, x2, y1, light);
            draw.line(x1, y1, x1, y2, light);
            draw.line(x1, y2, x2, y2, shadow);
            draw.line(x2, y1, x2, y2, shadow);
        }
    }
}

ColorDialog::ColorDialog(ppltk::Window* parent, int width, int height)
    : Dialog(parent, width, height, Dialog::None)
{
    custom_id = 0;
    my_state = DialogState::Open;
    updating = false;
    myColor = pplib::grafix::Color(0, 0, 0, 255);
    rgbToHsl(0, 0, 0, myHue, mySat, myLum);

    setWindowTitle("Farbwahl");
    ppltk::WindowManager* wm = ppltk::GetWindowManager();
    setWindowIcon(wm->Toolbar.getDrawable(32));

    int square_size = 240;
    int bar_width = 19;

    ColorSquareWidget* square_widget = new ColorSquareWidget(0, 0, square_size, square_size);
    square_widget->setEventHandler(this);
    square = square_widget;
    LuminanceBarWidget* bar_widget = new LuminanceBarWidget(0, 0, bar_width, square_size);
    bar_widget->setEventHandler(this);
    bar = bar_widget;
    add_color_button = new Button(0, 0, 150, 30, "Farben hinzufügen");
    add_color_button->setEventHandler(this);
    ok_button = new Button(0, 0, 100, 30, "OK");
    ok_button->setIcon(wm->Toolbar.getDrawable(24));
    ok_button->setEventHandler(this);
    cancel_button = new Button(0, 0, 100, 30, "Abbrechen");
    cancel_button->setIcon(wm->Toolbar.getDrawable(25));
    cancel_button->setEventHandler(this);
    preview_frame = new Frame(0, 0, 60, 40, Frame::BorderStyle::Upset);

    ColorPaletteWidget* basic_widget = new ColorPaletteWidget(0, 0, 8, 6, 20, 2);
    basic_widget->setEventHandler(this);
    std::vector<pplib::grafix::Color> basic;
    for (int row = 0; row < 6; row++) {
        for (int col = 0; col < 8; col++) {
            basic.push_back(BasicColors[row][col]);
        }
    }
    basic_widget->setColors(basic);
    basic_palette = basic_widget;

    ColorPaletteWidget* custom_widget = new ColorPaletteWidget(0, 0, 8, 2, 20, 2);
    custom_widget->setEventHandler(this);
    custom_palette = custom_widget;
    refreshCustomPalette();

    Label* hue_label = new Label(0, 0, 90, 28, "Farbton:");
    Label* sat_label = new Label(0, 0, 90, 28, "Saettigung:");
    Label* lum_label = new Label(0, 0, 90, 28, "Helligkeit:");
    Label* red_label = new Label(0, 0, 90, 28, "Rot:");
    Label* green_label = new Label(0, 0, 90, 28, "Gruen:");
    Label* blue_label = new Label(0, 0, 90, 28, "Blau:");

    const int field_width = 220;
    const int spinbox_width = 60;
    hue_spin = new SpinBoxWithSlider(0, 0, field_width, 28, spinbox_width, 0, 0);
    saturation_spin = new SpinBoxWithSlider(0, 0, field_width, 28, spinbox_width, 0, 0);
    lightness_spin = new SpinBoxWithSlider(0, 0, field_width, 28, spinbox_width, 0, 0);
    red_spin = new SpinBoxWithSlider(0, 0, field_width, 28, spinbox_width, 0, 0);
    green_spin = new SpinBoxWithSlider(0, 0, field_width, 28, spinbox_width, 0, 0);
    blue_spin = new SpinBoxWithSlider(0, 0, field_width, 28, spinbox_width, 0, 0);
    hue_spin->setLimits(0, 239);
    saturation_spin->setLimits(0, 240);
    lightness_spin->setLimits(0, 240);
    red_spin->setLimits(0, 255);
    green_spin->setLimits(0, 255);
    blue_spin->setLimits(0, 255);
    hue_spin->setStepSize(1);
    saturation_spin->setStepSize(1);
    lightness_spin->setStepSize(1);
    red_spin->setStepSize(1);
    green_spin->setStepSize(1);
    blue_spin->setStepSize(1);
    hue_spin->setEventHandler(this);
    saturation_spin->setEventHandler(this);
    lightness_spin->setEventHandler(this);
    red_spin->setEventHandler(this);
    green_spin->setEventHandler(this);
    blue_spin->setEventHandler(this);

    // Rechte Spalte: Picker oben, Felder darunter, Buttons unten
    ppltk::HBoxLayout* pickerRow = new ppltk::HBoxLayout();
    pickerRow->setSpacing(6);
    pickerRow->addWidget(square);
    pickerRow->addWidget(bar);

    // Formular-Layout: Label in Spalte 1, SpinBoxWithSlider in Spalte 2
    // (Strecke Spalte 2, damit die Slider den Platz fuellen).
    ppltk::FormLayout* fieldsForm = new ppltk::FormLayout();
    fieldsForm->setHorizontalSpacing(8);
    fieldsForm->setVerticalSpacing(4);
    fieldsForm->addRow(hue_label, hue_spin);
    fieldsForm->addRow(sat_label, saturation_spin);
    fieldsForm->addRow(lum_label, lightness_spin);
    fieldsForm->addRow(red_label, red_spin);
    fieldsForm->addRow(green_label, green_spin);
    fieldsForm->addRow(blue_label, blue_spin);

    ppltk::HBoxLayout* previewRow = new ppltk::HBoxLayout();
    previewRow->setSpacing(10);
    preview_frame->setSizePolicy(ppltk::SizePolicy::Fixed, ppltk::SizePolicy::Fixed);
    previewRow->addWidget(preview_frame);
    previewRow->addLayout(fieldsForm);

    ppltk::VBoxLayout* rightBox = new ppltk::VBoxLayout();
    rightBox->setSpacing(8);
    rightBox->addLayout(pickerRow);
    rightBox->addLayout(previewRow);
    rightBox->addStretch();

    ppltk::HBoxLayout* buttonRow = new ppltk::HBoxLayout();
    buttonRow->setSpacing(8);
    ok_button->setSizePolicy(ppltk::SizePolicy::Fixed, ppltk::SizePolicy::Fixed);
    cancel_button->setSizePolicy(ppltk::SizePolicy::Fixed, ppltk::SizePolicy::Fixed);
    buttonRow->addWidget(ok_button);
    buttonRow->addStretch();
    buttonRow->addWidget(cancel_button);
    rightBox->addLayout(buttonRow);

    // Linke Spalte: Paletten
    Label* basic_label = new Label(0, 0, 142, 24, "Grundfarben:");
    Label* custom_label = new Label(0, 0, 142, 24, "Benutzerdefinierte Farben:");
    basic_label->setSizePolicy(ppltk::SizePolicy::Fixed, ppltk::SizePolicy::Fixed);
    custom_label->setSizePolicy(ppltk::SizePolicy::Fixed, ppltk::SizePolicy::Fixed);

    ppltk::VBoxLayout* leftBox = new ppltk::VBoxLayout();
    leftBox->setSpacing(4);
    leftBox->addWidget(basic_label);
    leftBox->addWidget(basic_palette);
    leftBox->addWidget(custom_label);
    leftBox->addWidget(custom_palette);
    leftBox->addWidget(add_color_button);
    leftBox->addStretch();

    ppltk::HBoxLayout* mainRow = new ppltk::HBoxLayout();
    mainRow->setSpacing(16);
    mainRow->addLayout(leftBox);
    mainRow->addLayout(rightBox);

    ppltk::VBoxLayout* mainLayout = new ppltk::VBoxLayout();
    mainLayout->setContentsMargins(10, 8, 10, 8);
    mainLayout->addLayout(mainRow);

    setLayout(mainLayout);
    syncWidgets();
}

ColorDialog::~ColorDialog()
{
}

ColorDialog::DialogState ColorDialog::state() const
{
    return my_state;
}

const pplib::grafix::Color& ColorDialog::selectedColor() const
{
    return myColor;
}

void ColorDialog::setColor(const pplib::grafix::Color& color)
{
    updateColorRGB(color.red(), color.green(), color.blue());
}

namespace
{
// Gemeinsamer Speicher fuer die benutzerdefinierten Farben (analog
// dem statischen lpCustColors-Array von Win32).
std::vector<pplib::grafix::Color>& customColorStore()
{
    static std::vector<pplib::grafix::Color> list;
    if (list.empty()) {
        list.assign(ColorDialog::MaxCustomColors, pplib::grafix::Color(0, 0, 0, 255));
    }
    return list;
}
} // namespace

const std::vector<pplib::grafix::Color>& ColorDialog::customColors()
{
    return customColorStore();
}

void ColorDialog::addCustomColor(const pplib::grafix::Color& color)
{
    // Ringpuffer: die Felder werden von vorn gefuellt, bei voller
    // Liste von vorn ueberschrieben.
    std::vector<pplib::grafix::Color>& list = customColorStore();
    static size_t next_slot = 0;
    list[next_slot] = color;
    next_slot = (next_slot + 1) % list.size();
}

void ColorDialog::updateColorHSL(int h, int s, int l)
{
    if (updating) return;
    if (h < 0) h = 0;
    if (h > 239) h = 239;
    if (s < 0) s = 0;
    if (s > 240) s = 240;
    if (l < 0) l = 0;
    if (l > 240) l = 240;
    myHue = h;
    mySat = s;
    myLum = l;
    myColor = hslToRgb(h * 360.0 / 240.0, s / 240.0, l / 240.0);
    syncWidgets();
}

void ColorDialog::updateColorRGB(int r, int g, int b)
{
    if (updating) return;
    if (r < 0) r = 0;
    if (r > 255) r = 255;
    if (g < 0) g = 0;
    if (g > 255) g = 255;
    if (b < 0) b = 0;
    if (b > 255) b = 255;
    myColor = pplib::grafix::Color((uint8_t)r, (uint8_t)g, (uint8_t)b, 255);
    rgbToHsl((uint8_t)r, (uint8_t)g, (uint8_t)b, myHue, mySat, myLum);
    syncWidgets();
}

void ColorDialog::syncWidgets()
{
    updating = true;
    ColorSquareWidget* sq = (ColorSquareWidget*)square;
    LuminanceBarWidget* lm = (LuminanceBarWidget*)bar;
    sq->setHue(myHue);
    sq->setSaturation(mySat);
    lm->setHue(myHue);
    lm->setSaturation(mySat);
    lm->setLightness(myLum);
    hue_spin->setValue(myHue);
    saturation_spin->setValue(mySat);
    lightness_spin->setValue(myLum);
    red_spin->setValue(myColor.red());
    green_spin->setValue(myColor.green());
    blue_spin->setValue(myColor.blue());
    preview_frame->setBackgroundColor(myColor);
    updating = false;
}

void ColorDialog::refreshCustomPalette()
{
    ((ColorPaletteWidget*)custom_palette)->setColors(customColors());
}

void ColorDialog::setDialogState(DialogState state)
{
    my_state = state;
}

void ColorDialog::mouseDownEvent(ppltk::MouseEvent* event)
{
    Dialog::mouseDownEvent(event);
}

void ColorDialog::mouseUpEvent(ppltk::MouseEvent* event)
{
    Dialog::mouseUpEvent(event);
}

void ColorDialog::mouseMoveEvent(ppltk::MouseEvent* event)
{
    Dialog::mouseMoveEvent(event);
}

void ColorDialog::mouseClickEvent(ppltk::MouseEvent* event)
{
    Widget* w = event->widget();
    int index = -1;
    pplib::grafix::Color c;

    if (w == basic_palette) {
        if (((ColorPaletteWidget*)basic_palette)->colorAt(event->p, index)) {
            c = ((ColorPaletteWidget*)basic_palette)->colorAt(index);
            updateColorRGB(c.red(), c.green(), c.blue());
        }
        return;
    }
    if (w == custom_palette) {
        ColorPaletteWidget* cp = (ColorPaletteWidget*)custom_palette;
        if (cp->colorAt(event->p, index) && (size_t)index < cp->count()) {
            c = cp->colorAt(index);
            updateColorRGB(c.red(), c.green(), c.blue());
        }
        return;
    }
    if (w == add_color_button) {
        addCustomColor(myColor);
        refreshCustomPalette();
        return;
    }
    if (w == ok_button) {
        setDialogState(DialogState::OK);
        ppltk::Event ev(ppltk::Event::Close);
        ev.setWidget(this);
        EventHandler::closeEvent(&ev);
        return;
    }
    if (w == cancel_button) {
        setDialogState(DialogState::Aborted);
        ppltk::Event ev(ppltk::Event::Close);
        ev.setWidget(this);
        EventHandler::closeEvent(&ev);
        return;
    }
    Dialog::mouseClickEvent(event);
}

void ColorDialog::valueChangedEvent(ppltk::Event* event, double value)
{
    if (updating) return;
    Widget* w = event->widget();
    if (w == square) {
        ColorSquareWidget* sq = (ColorSquareWidget*)square;
        updateColorHSL(sq->hue(), sq->saturation(), myLum);
    } else if (w == bar) {
        LuminanceBarWidget* lm = (LuminanceBarWidget*)bar;
        updateColorHSL(myHue, mySat, lm->lightness());
    } else if (w == hue_spin) {
        updateColorHSL((int)value, mySat, myLum);
    } else if (w == saturation_spin) {
        updateColorHSL(myHue, (int)value, myLum);
    } else if (w == lightness_spin) {
        updateColorHSL(myHue, mySat, (int)value);
    } else if (w == red_spin || w == green_spin || w == blue_spin) {
        updateColorRGB((int)red_spin->value(), (int)green_spin->value(), (int)blue_spin->value());
    } else {
        Dialog::valueChangedEvent(event, value);
    }
}

void ColorDialog::keyDownEvent(ppltk::KeyEvent* event)
{
    if (event->key == KeyEvent::KEY_RETURN) {
        setDialogState(DialogState::OK);
        ppltk::Event ev(ppltk::Event::Close);
        ev.setWidget(this);
        EventHandler::closeEvent(&ev);
    }
}

void ColorDialog::closeEvent(ppltk::Event* event)
{
    setDialogState(DialogState::Aborted);
    ppltk::Event ev(ppltk::Event::Close);
    ev.setWidget(this);
    EventHandler::closeEvent(&ev);
}

} // namespace ppltk