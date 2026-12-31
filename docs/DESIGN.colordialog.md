# DESIGN: ColorDialog (Farbauswahl)

Stand: 2026-12-31. Status: Chargen 1–4 umgesetzt, wartet auf manuellen
Demo-Test durch den Nutzer. Helper-Widgets sind datei-lokal in
`src/dialogs/colordialog.cpp` (nicht oeffentliche API). Es existiert
noch keine Test-Infrastructure im Repo; die Farb-Umrechnung wurde per
Round-Trip-Check (9 testfarben, RGB→HSL→RGB, Fehler ≤ 2/255) verifiziert.

## Zweck

Ein modal `ColorDialog` (analog zum bestehenden `FileDialog`) zur Auswahl
einer einzelnen Farbe, orientiert am Windows-Farbauswahl-Dialog
(`ChooseColor`): Grundfarben-Raster, benutzerdefinierte Farben,
Farbton/Sättigungs-Fläche plus Helligkeitsleiste, Zahlenfelder und
Farbvorschau.

### Nicht-Ziele

- Kein Screen-Color-Picker (SDL3/Vulkan liefert keine fremden
  Bildschirmpixel; nicht trivial einzubauen).
- Kein HTML-/Hex-Eingabefeld.
- Keine Mehrfachauswahl — es wird genau eine Farbe gewählt.
- Custom Colors werden nicht persistiert (nur lebenslang der App,
  geteilt zwischen allen `ColorDialog`-Instanzen).

## Skalen und Farbmodel

Win32-konform (wie der Windows-Dialog):

- Farbton (hue): 0–239
- Sättigung (saturation): 0–240
- Helligkeit (lightness, win32 heißt es lum): 0–240
- RGB: je Kanal 0–255

Umrechnung RGB↔(H,S,L) nach dem Standardalgorithmus des Windows-Dialogs
(HSL-artig, wie in der Open-Source-Dokumentation von Wine/ReactOS
veröffentlicht; Formeln: `hsl_to_x`, `CC_HSLtoRGB`, `CC_RGBtoHSL`).
Die Formeln werden in `colordialog.cpp` nachimplementiert; pplib8 `Color`
bietet keine HSV/HSL-Konversion.

## Öffentliche Schnittstelle

In `include/ppltk/dialog.h`:

Die Helper-Widgets (`ColorSquareWidget` = Farbton-x-Saettigung-y-Flaeche,
`LuminanceBarWidget` = vertikale Helligkeitsleiste, `ColorPaletteWidget` =
Raster klickbarer Farbproben) sind **keine öffentliche API**: Sie stehen
datei-lokal in `src/dialogs/colordialog.cpp`. `ColorDialog` führt sie
als `Widget*`-Member und castet intern.

```cpp
class ColorDialog : public Dialog
{
public:
    enum class DialogState { Open = 0, OK, Aborted };

    static const int MaxCustomColors = 16;

    ColorDialog(ppltk::Window* parent, int width, int height);
    ~ColorDialog();

    int custom_id;   // analog FileDialog

    DialogState state() const;
    const pplib::grafix::Color& selectedColor() const;
    void setColor(const pplib::grafix::Color& color); // Startfarbe

    // Ueber alle ColorDialog-Instanzen geteilt, nicht persistiert.
    // Beim Hinzufuegen bei voller Liste wird von vorn ueberschrieben
    // (Ringpuffer).
    static const std::vector<pplib::grafix::Color>& customColors();
    static void addCustomColor(const pplib::grafix::Color& color);

    void mouseDownEvent(ppltk::MouseEvent* event) override;
    void mouseUpEvent(ppltk::MouseEvent* event) override;
    void mouseMoveEvent(ppltk::MouseEvent* event) override;
    void mouseClickEvent(ppltk::MouseEvent* event) override;
    void valueChangedEvent(ppltk::Event* event, double value) override;
    void keyDownEvent(ppltk::KeyEvent* event) override;
    void closeEvent(ppltk::Event* event) override;

private:
    // ... Widget-Member, Aktualisierungshilfen, Recursions-Guard 'updating'
};
```

## Layout

- Links (VBox):
  - Label „Grundfarben", `ColorPaletteWidget` 6×8 (die 48 win32-Palette).
  - Label „Benutzerdefinierte Farben", `ColorPaletteWidget` 2×8 (16 Felder,
    leere Felder schwarz).
  - Button „Farben hinzufügen" — überträgt die aktuelle Farbe in den
    nächsten Custom-Slot.
- Rechts (VBox):
  - HBox: `ColorSquareWidget` (~240×240) + `LuminanceBarWidget`
    (Breite ~19, Höhe wie Quadrat).
  - HBox: Preview-Frame (aktuelle Farbe) + darunter gestapelt 6 ×
    `SpinBoxWithSlider` (decimals=0): Farbton (0–239), Sättigung (0–240),
    Helligkeit (0–240), Rot, Grün, Blau (je 0–255).
  - HBox: „OK" / „Abbrechen" Buttons.

Dialoggröße gibt der Aufrufer vor (wie bei `FileDialog`), z. B. 560×560.

## Ownership und Speicherverwaltung

- Der Dialog besitzt seine Kind-Widgets über die normale Child-Liste.
- Die 16 Custom-Farben liegen in einem statischen `std::vector` in
  `colordialog.cpp` (analog zum statischen Array von Win32
  `lpCustColors`); Zugriff nur über `customColors()`/`addCustomColor()`.

## Fehlermodell

- Keine Exceptions im öffentlichen API.
- Wertänderung-Events (SpinBoxWithSlider, Farbfläche) werden über ein
  `updating`-Flag gegen Rekursion abgesichert: Programmatische
  `setValue()`-Aufrufe lösen kein Re-Update aus.
- Klick auf ein leeres Custom-Feld: No-Op. Klicks in den Abständen
  zwischen Zellen: No-Op (Treffer nur auf der Farbfläche der Zelle).

## Thread-Safety

Wie im gesamten Toolkit: nicht thread-safe. Die statischen Custom-Farben
werden nur aus dem Event-Loop-Thread verwendet.

## Plattform-Grenzen

Keine. Reine Widget-Ebene über pplib.

## Offene Punkte

Keine offen (Skalen, FIFO-Überschreiben der Custom-Farben, Feldgröße
16×16 px und Weglassen von Hex-Eingabe/Screen-Picker sind vom Nutzer
entschieden).

## Chargenplanung

1. **Charge 1/2:** Design (dieses Dokument) + Gerüst (Header komplett,
   `colordialog.cpp` mit Signaturen/leeren Bodies), ein Build. — erledigt
2. **Charge 2:** Farbumrechnung (Win32-Algorithmus) +
   `ColorSquareWidget`/`LuminanceBarWidget` inkl. Mouse-Drag. — erledigt
   (Helper-Widgets auf Zuruf des Nutzers datei-lokal verschoben)
3. **Charge 3:** `ColorPaletteWidget`, Grundfarben-Palette,
   Custom-Farben-Speicher („Farben hinzufügen"), Preview,
   SpinBoxWithSlider-Felder und Verdrahtung (updating-Guard),
   OK/Abbrechen. — erledigt
4. **Charge 4:** Demo-Anbindung (Button „ColorDialog" im Menue-Layout,
   Close-Event-Behandlung wie beim FileDialog; OK setzt die RGB-Werte
   ins FPS-Label). — erledigt; manueller Finaltest durch den Nutzer
   offen.