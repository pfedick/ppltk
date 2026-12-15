# ppltk

A toolkit to create UIs for SDL-based applications or games.




# Layout-Architektur
Ein Widget kann für sich und völlig losgelöst an beliebiger Stelle eines Parent-Widgets platziert werden. Alleine seine Koordinaten (aus Widget::p) und seine Größe (Widget::s) entscheiden, wo es platziert wird und wie groß es ist.

Alternativ kann ein Widget aber auch Teil eines automatischen Layouts sein. Dabei berechnet das Layout rekursiv für jedes Child seine Position und seine Größe anhand von Parametern.

Parameter sind:
  - SizePolicy: für Horizontal und Vertikal jeweils eine Policy und einen Stretch-Faktor
    - Fixed: Widget hat eine feste Größe
    - Minimum: so klein wie möglich
    - Maximum: so groß wie möglich
  - MaxSize: Maximale Größe des Widgets
  - MinSize: Minimale Größe des Widgets

Wenn das Layout neu berechnet wird, bekommt jedes Widget darin seine Koordinaten und seine Größe zugewiesen, und funktioniert dann wie jedes andere Widget ohne Layout.

Jedes Widget benötigt eine Methode, in der es seine minimale Größe zurückmelden kann: minimumSizeHint()
Das Widget berücksichtigt dabei seine eigene Größe, mögliche Margins und Inhalte (Icons), sowie rekursiv seine Childs.


Fragen:
- sollte die SicePolicy besser gleich in Horizontal und Vertikal aufgeteilt werden?
- brauchen wir auch ein maximumSizeHint?
- brauchen wir sizeHint()? Ich glaube, es ist überflüssig.
- Da Layouts optional sind, macht eine Trennung von Layout und Widget vermutlich Sinn.

Layouts können verschachtelt werden sein. Ein FormLayout könnte in einer Zelle ein HBoxLayout enthalten. Allerdings ist ein Layout kein Widget. Vielleicht legen wir dann in die Zelle erst ein Widgert und definieren darauf ein HBoxLayout? Wie macht Qt das?


