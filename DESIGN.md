# DESIGN: ScrollArea und Scrollbar-Orientierung

Stand: 2026-12-22. Status: bestätigt (alle offenen Punkte mit „=>" vom Nutzer entschieden). Chargen 1–3 umgesetzt; Demo-Fixes (Z-Order der Scrollbars, ClientOffset 1px gegen Rahmen-Übermalung, orientationsabhängige Pfeil-Icons) angewendet.

## Zweck

Ein `ScrollArea`-Widget (analog Qt `QScrollArea`), das ein beliebiges
Inhalts-Widget darstellt und automatisch vertikal und/oder horizontal
scrollt, wenn der Inhalt größer als der verfügbare Platz ist. Vorbedingung
ist eine Überarbeitung der `Scrollbar`, die bisher rein vertikal ist.

Analog zu Qt wird die Ausrichtung über eine Eigenschaft (`orientation`)
geregelt, nicht über separate Klassen.

### Nicht-Ziele

- Keine Scrollbar-Policies (`AlwaysOn`/`AlwaysOff` wie in Qt); die
  Scrollbars werden automatisch ein- und ausgeblendet.
- Kein Smooth-Scrolling, kein inertia, kein Zoom.
- Keine Unterstützung für mehrzeilige Content-Ausrichtung (zentrieren etc.).
- `Scrollbar` bleibt units-agnostisch: `setSize()`/`setVisibleItems()`
  akzeptieren Elementanzahl (TextEdit) ebenso wie Pixel (ScrollArea).
  Die ScrollArea verwendet Pixel.

## Öffentliche Schnittstelle

### Scrollbar (Überarbeitung, API-kompatibel)

```cpp
class Scrollbar : public Widget
{
public:
    enum Orientation { Vertical, Horizontal };

    Scrollbar(int x, int y, int width, int height,
              Orientation orientation = Vertical);

    void setOrientation(Orientation orientation);
    Orientation orientation() const;
};
```

Bestehende Konstruktoren und alle übrigen Methoden (`setSize`,
`setPosition`, `setVisibleItems`, `position()`, `size()`,
`visibleItems()`) bleiben unverändert. Bestehende Aufrufer
(TextEdit, ListWidget) erhalten unverändert vertikale Scrollbars.

Axiale Umsetzung in `src/widgets/scrollbar.cpp`:

- `paint()`: Indikator und Buttons entlang der relevanten Achse.
- `mouseDownEvent()`/`mouseMoveEvent()`: `p.y`/`slider_pos` bzw.
  `p.x`/`slider_pos` als Scroll-Achse; Klick in den Track springt
  um `visibleItems - 1` weit.
- `mouseWheelEvent()`: `wheel.y` bzw. `wheel.x`.
- `resizeEvent()`: vertikal wie bisher (`down_button->setY(s.height - 23)`);
  horizontal `down_button->setX(s.width - 23)`. Die Buttons bleiben
  quadratisch mit 23 px Kantenlänge; `width` (bzw. `height`) ist die
  querende Ausdehnung.

Die interne Arithmetik (`mySize - myVisibleItems` für den Scrollbereich,
Indikator-Prozentrechnung) bleibt unverändert und units-agnostisch.

### ScrollArea (neu)

```cpp
class ScrollArea : public Frame
{
private:
    Widget* content;          // nicht owned, siehe Ownership
    Scrollbar* vscroll;
    Scrollbar* hscroll;

    void updateScrollbars();  // Sichtbarkeit, Geometrie, Content-Offset

public:
    ScrollArea(int x, int y, int width, int height);
    ~ScrollArea();

    void setContent(Widget* widget);
    Widget* content() const;

    pplib::grafix::Size sizeHint() const override;
    pplib::grafix::Size minimumSizeHint() const override;

    void resizeEvent(ResizeEvent* event) override;
    void valueChangedEvent(ppltk::Event* event, int value) override;
    void mouseWheelEvent(ppltk::MouseEvent* event) override;
    void keyDownEvent(ppltk::KeyEvent* event) override;
};
```

Verhalten:

- `setContent(w)`: `w` wird per `addChild()` dem ScrollArea-Parent
  zugeordnet (bestehende Parent-Zuordnung wird aufgelöst) und mit
  seiner aktuellen Größe (`w->size()`) als Inhaltsgröße übernommen.
  Die ScrollArea resized den Inhalt **nicht** auf den Viewport.
- Viewport = `clientSize()` abzüglich Scrollbar-Streifen
  (Scrollbar: 19 px breit + 3 px Abstand, Eckquadrat 19×19 wenn beide
  Scrollbars sichtbar sind).
- `vscroll` sichtbar, wenn `content()->height() > viewportHöhe`;
  `hscroll` entsprechend. Bei nur einer sichtbaren Scrollbar nutzt der
  Viewport die volle querende Ausdehnung.
- Content-Position: `content->setPos(-hscroll->position(),
  -vscroll->position())`. Das Mouse-Hit-Testing funktioniert unverändert,
  weil `findMouseWidget()` rekursiv in lokale Koordinaten umrechnet
  (WindowManager.cpp) und negative Kind-Positionen unterstützt.
- `valueChangedEvent` einer Scrollbar: Content neu positionieren,
  Repaint.
- `mouseWheelEvent`: an die vertikale (bzw. mit Shift an die horizontale)
  Scrollbar weiterreichen, wenn diese sichtbar ist.
- `keyDownEvent` bei Fokus: Pfeiltasten (1 Element/Zeile), PageUp/PageDown
  (Viewport-Höhe/Breite minus eine Zeile), Home/End.

### Demo

Der zweite Tab bekommt die leere zweite GroupBox (`Group 2`) als
ScrollArea-Inhalt: `Group2ScrollArea->setContent(groupBox2)` mit einem
eigenen, breiten/hohen Inhalt (z.B. viel Text in einem TextEdit), damit
beide Scrollachsen sichtbar werden.

## Ownership und Speicherverwaltung

- Die ScrollArea **besitzt** die beiden Scrollbars (delete im Destruktor).
- Den Content **besitzt die ScrollArea nicht**: Er wird per `addChild()`
  in dieselbe Parent-Kette eingehängt wie alle anderen Widgets und
  behält sein `parent`-Backpointer. Die ScrollArea hält nur einen
  Observer-Pointer. Grund: `Widget::addChild()` verschiebt Kinder
  zwischen Parents; ein Besitzwechsel würde die bestehende
  Parent-Ownership-Regel brechen und Doppel-Deletes riskieren.
  Konsequenz: Der Content darf nicht gelöscht werden, solange die
  ScrollArea existiert (wie bei allen Widgets).
- `setContent(NULL)` ist erlaubt und entfernt den Content aus der
  Verwaltung (das Widget selbst wird nicht gelöscht).

## Fehlermodell

- Keine Exceptions im öffentlichen API. `setContent(NULL)`,
  Aufruf vor `setContent` und Resize mit leerem Content sind No-Ops.
- `ScrollBar::setOrientation` mit unveränderter Ausrichtung: No-Op.
  Ein Wechsel während sichtbarer Scrollbars setzt die Geometrie neu
  zurück (Buttons/Indikator werden neu platziert).

## Thread-Safety

Wie im gesamten Toolkit: nicht thread-safe. Alle Aufrufe erfolgen aus
dem Event-Loop-Thread des WindowManagers.

## Plattform-Grenzen

- Keine. Reine Widget-Ebene über pplib; SDL2/SDL3-WindowManager
  unverändert. Das `wheel`-Event ist ein `Point` und liefert `wheel.x`
  bereits (events.h), horizontales Radscollen ist damit möglich.

## Offene Punkte

1. Horizontal-Radscrollen nur mit Shift-Taste oder immer (aktuell:
   vertikal immer, horizontal nur mit Shift)?

   => da hab ich keine Meinung zu, gerne, wie vorgeschlagen

2. Eckquadrat: leer lassen (Frame-Hintergrund) oder eigenes kleines
   Widget? Vorschlag: leer.

   => Ja, leer lassen

3. Sollen `ScrollBar`-Konstruktoren mit `width, height` auch künftig
   die querende Ausdehnung nennen (vertikal: `width` = 19er-Spalte),
   oder ein einheitliches `thickness`-Argument einführen? Vorschlag:
   unverändert lassen (API-Kompatibilität).

   => unverändert lassen

4. Content-Größe bei `setContent`: `w->size()` übernehmen oder
   `w->sizeHint()`? Vorschlag: `size()`, der Aurufer kann explizit
   `setSize()` setzen.

   => Ja, wie Vorgeschlagen

## Chargenplanung

1. **Charge 1:** Scrollbar-Orientierung (Header + scrollbar.cpp),
   bestehende vertikale Nutzung unverändert (TextEdit, ListWidget,
   ComboBox-Regression headless).
2. **Charge 2:** ScrollArea-Kern (Header, scrollarea.cpp, CMake/Listen),
   Headless-Tests: Resize, Scroll-Offset, Mouse-Koordinaten,
   ein-/ausgeblendede Scrollbars.
3. **Charge 3:** Demo-Anbindung zweiter Tab + manueller Finaltest.