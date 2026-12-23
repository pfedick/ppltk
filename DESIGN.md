# DESIGN: ScrollArea und Scrollbar-Orientierung

Stand: 2026-12-22. Status: bestätigt (alle offenen Punkte mit „=>" vom Nutzer entschieden). Chargen 1–3 umgesetzt; Demo-Fixes (Z-Order der Scrollbars, ClientOffset 1px gegen Rahmen-Übermalung, orientationsabhängige Pfeil-Icons) sowie Resize-Benachrichtigung des Contents angewendet.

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
    enum Orientation_t { Vertical, Horizontal };

    Scrollbar(int x, int y, int width, int height,
              Orientation_t orientation = Vertical);

    void setOrientation(Orientation_t orientation);
    Orientation_t orientation() const;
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
    bool contentHadOwnDrawbuffer;
    mutable pplib::grafix::Size cachedSizeHint;
    mutable bool cachedSizeHintValid;

    void detachContent();
    void updateScrollbars();  // Sichtbarkeit, Geometrie, Content-Offset

public:
    ScrollArea(int x, int y, int width, int height);
    ~ScrollArea();

    void setContent(Widget* widget);
    Widget* content() const;

    pplib::grafix::Size sizeHint() const override;
    pplib::grafix::Size minimumSizeHint() const override;

    void resizeEvent(ResizeEvent* event) override;
    void childResizedEvent(ResizeEvent* event) override;
    void valueChangedEvent(ppltk::Event* event, int value) override;
    void mouseWheelEvent(ppltk::MouseEvent* event) override;
    void keyDownEvent(ppltk::KeyEvent* event) override;
};
```

Verhalten:

- `setContent(w)`: `w` wird per `addChild()` als direktes Child der
  ScrollArea zugeordnet (eine bestehende Parent-Zuordnung wird aufgelöst)
  und mit seiner aktuellen Größe (`w->size()`) als Inhaltsgröße übernommen.
  Die ScrollArea resized den Inhalt **nicht** auf den Viewport.
- Viewport = `clientSize()` abzüglich Scrollbar-Streifen
  (Scrollbar: 19 px breit + 3 px Abstand, Eckquadrat 19×19 wenn beide
  Scrollbars sichtbar sind).
- `vscroll` sichtbar, wenn `content()->height() > viewportHöhe`;
  `hscroll` entsprechend. Bei nur einer sichtbaren Scrollbar nutzt der
  Viewport die volle querende Ausdehnung.
- Content-Position: `content->setPos(-hscroll->position(),
  -vscroll->position())`. Die ScrollArea und der Content verwenden eigene
  Drawbuffer; dadurch bleibt der Quell-Offset bei negativen Positionen
  erhalten und das Clipping bleibt auf den Viewport begrenzt. Das
  Mouse-Hit-Testing berücksichtigt Sichtbarkeit und lokale Koordinaten.
- Sowohl ein Resize der ScrollArea als auch ein Resize des direkten
  Contents aktualisieren Sichtbarkeit, Scrollbereich und Content-Offset.
  Wird eine Scrollbar ausgeblendet, werden ihr Scrollbereich und ihre
  Position zurückgesetzt; ein späteres Vergrößern stellt keinen alten
  Offset wieder her.
- `valueChangedEvent` einer Scrollbar: Content neu positionieren,
  Repaint.
- `mouseWheelEvent`: an die vertikale (bzw. mit Shift an die horizontale)
  Scrollbar weiterreichen, wenn diese sichtbar ist.
- `keyDownEvent` bei Fokus: Pfeiltasten (1 Element/Zeile), PageUp/PageDown
  (Viewport-Höhe/Breite minus eine Zeile), Home/End.
- `sizeHint()`: Ein vom Layout gelieferter gültiger Hinweis hat Vorrang.
  Ohne Layout-Hinweis wird die aktuelle äußere Größe zwischengespeichert,
  damit der scrollbare Inhalt das äußere Layout nicht aufbläht. Der Cache
  wird bei `setContent()` invalidiert; Content- und reine Resize-Änderungen
  ändern den bevorzugten äußeren Size-Hint nicht.

### Demo

Der zweite Tab enthält zwei gleich stretchende GroupBoxen. In der zweiten
GroupBox (`Group 2`) liegt die ScrollArea in einem eigenen VBoxLayout.
Als Scrollinhalt dient ein separates Frame mit Label und TextEdit; dieses
Content-Widget ist bewusst 700×600 Pixel groß. Die äußere GroupBox bleibt
außerhalb des Scrollens und ihre Überschrift bleibt sichtbar.

## Ownership und Speicherverwaltung

- Die ScrollArea **besitzt** die beiden Scrollbars über ihre Child-Liste;
  der Basis-Destruktor löscht sie.
- Den Content **besitzt die ScrollArea nicht**: Er wird zwar per
  `addChild()` als direktes Child eingetragen, aber der ScrollArea-
  Destruktor hängt ihn vorher aus (`detachContent()`), damit der
  Basis-Destruktor ihn nicht löscht. Der Aufrufer bleibt für seine
  Lebensdauer verantwortlich und muss ihn erst nach `setContent(NULL)`
  löschen. Die Demo verwendet dafür einen `unique_ptr` und hängt den
  Content im `MainWindow`-Destruktor vorher aus.
- Beim Setzen des Contents wird ein bereits vorhandener eigener
  Drawbuffer des Contents gemerkt und beim Aushängen wiederhergestellt.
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
  Die eigenen Drawbuffer werden bei Größe und Drawbuffer-Zustand des
  Contents beziehungsweise der ScrollArea aktualisiert.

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