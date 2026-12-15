# Überarbeitungsziele

1. Umstellung auf CMake (release und debug)
2. Neues Makefile als zentrale Stelle zum Aufruf von CMake
3. Update von pplib7 (aka ppl7) auf pplib8
4. Einführung eines flexiblen Grids zur automatisierten Anordnung der darin enthaltenen Widgets, basierend auf deren Parametern und Inhalten, ähnlich wie Qt6 das bereits macht

## CMake
Dies ist eine Library. Sie wird üblicherweise als Git-Submodule oder als statische Library in andere Projeke eingebunden. Beides muss möglich sein.

## Makefile
Dient als Wrapper zu CMake.

Targets:
- release
- debug
- install: Installiert im üblichen Prefix, $PREFIX oder /usr/local, wenn nichts angegeben
- install_home: installiert im Homeverzeichnis
- clean
- demo: Baut die Demo-Anwendung


