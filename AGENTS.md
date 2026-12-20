#  ppltk
Ein Toolkit zur Erstellung für UIs für SDL-basierte Anwendungen und Spiele. Es verwendet ferner meine Library pplib für platformunabhängige Routinen, Strings und andere Datenobjekte, Filefunktionen und insbesondere die Grafikfunktionen zum Zeichnen der Widgets.

ppltk wird üblicherweise als Git-Submodule oder als Library in andere Projeke eingebunden.

Das Toolkit enthält:
- Widgets
  - Button
  - Label
  - Frame
  - CheckBox
  - RadioButton
  - ComboBox
  - Slider
  - LineInput
  - TextEditor
  - ScrollBar
  - ListWidget
  - TabWidget
- Events
- WindowManager für SDL2 und SLD3

# Refactoring
Dies wird ein Major-Update. Die API sollte wenn möglich kompatibel bleiben, kann aber unter Umständen und wenn es sinnvoll ist, auch gebrochen werden.


# Entwicklungsumgebungen
- Unix-ähnliche Umgebung:
  - MINGW64 / MSys auf Windows 11 mit Bash-Shell
  - Fedora 43 Linux
  - Arch Linux / CachyOS
- C++20 Standard
- CMake

## Projekt-Struktur
CMake
- src: Quellcode
- include: Header-Dateien
- demo: kleine Testanwendung
- resources: Grafiken und Fonts, die in der Library eingebunden werden


## pplib8
Das Projekt "pplib8", ist eine plattformübergreifende C++-Bibliothek, die auf verschiedenen Plattformen (Windows MingW64/MSys, Linux, FreeBSD) getestet wird und sowohl auf Desktop- als auch in Teilen auf Mikrocontroller-Umgebungen läuft. Die Bibliothek bietet eine Vielzahl von Funktionen und Abstraktionen, um gängige Programmieraufgaben zu vereinfachen. Sie deckt Datei- und Verzeichnisoperationen, Strings und Arrays, Zeit, Mathematik, Threads, Grafik, Sound, Datenbankzugriff und Internetkommunikation ab.

pplib8 ist die neuere Version von ppl7. Sie verwendet CMake als Build-System und ist im Homeverzeichnis des Benutzers installiert.
Siehe `~/lib64/cmake/pplib8/` oder `~/lib/cmake/pplib8/`für die CMake-Konfigurationsdateien von pplib8. Die Library ist weitestgehend API-kompatibel zu ppl7, weist aber einige Änderungen und Erweiterungen auf.

Gravierenste Änderungen:
- Namespace: `pplib` statt `ppl7`
- Statt weniger zentraler Header-Dateien gibt es jetzt viele spezialisierte Header-Dateien, zum Beispiel `pplib/types/string.h`. Die zentralen Header-Dateien wie `pplib.h` sind noch vorhanden, sollten aber möglichst nicht mehr direkt inkludiert werden.
- Dir-Klasse wurde stark überarbeitet, insbesondere die Itteratoren sind jetzt standardkonforme C++-Iteratoren.
- File-Klasse: map()-Methoden wurden überarbeitet (tryMap) 
- Audio-Decoder wurde leicht angepasst, getSamples wirft nicht mehr, sondern gibt auch im Fehlerfall 0 zurück.
- Encoder ist größtenteils übernommen worden, ist aber noch ungetestet und könnte Fehler enthalten.
- Die Klasse grafix::Rect wurde komplett überarbeitet und verwendet jetzt als Werte die Koordinaten der linken oberen Ecke, sowie die Breite und Höhe des Rechtecks und nicht mehr die Koordinaten der linken oberen und rechten unteren Ecke.



