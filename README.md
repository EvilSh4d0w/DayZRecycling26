# DayZ Recycling 26 – Mod-Ordnerstruktur

Dies ist ein unabhängiges Community-Projekt und steht nicht in Verbindung mit Bohemia Interactive.

Der öffentliche Modname lautet **DayZ Recycling 26**. Ordner-, Addon-, PBO- und Scriptpfad-Präfix ist `DayZRecycling26` (ohne Leerzeichen). Für mod-eigene Script-Bezeichner gilt die getrennte Namenskonvention `DZR26_`.

## Aktueller Stand

Der Kompostierungsprototyp ist als PBO gebaut. Eine isolierte lokale DayZ-Serverinstanz (1.30.164.289) hat das PBO geladen und die Scriptmodule kompiliert. Ein trockener Kompostierungsdurchgang wurde auf einem dedizierten Server mit verbundenem Client im Spiel erfolgreich abgeschlossen. Weitere Tests, insbesondere zu Wasser, Abbruch und Grenzfällen, sowie das Balancing stehen noch aus.

Mit installiertem DayZ Tools lässt sich das PBO aus dem Mod-Ordner bauen:

```powershell
.\BuildMod.ps1
```

Wenn die PowerShell-Ausführungsrichtlinie das Skript blockiert, kann es für diesen Aufruf mit `powershell.exe -NoProfile -ExecutionPolicy Bypass -File .\BuildMod.ps1` gestartet werden; die Systemeinstellung wird dadurch nicht geändert. Das Skript prüft `config.cpp` syntaktisch, packt die Quellkonfiguration und Enforce-Scripts und prüft den erzeugten PBO-Inhalt einschließlich `VERSIONS.json`. Bei diesem Build wurde `config.bin` nicht als Ersatz verwendet: Der lokale DayZ-Server registrierte damit die `CfgMods`-Scriptmodule nicht, während `config.cpp` korrekt geladen wurde. Das fertige Addon wird nach `Release/@DayZRecycling26/Addons/DayZRecycling26.pbo` geschrieben. Es wird nicht signiert; für signaturpflichtige Server muss ein eigener Schlüssel verwendet werden.

## Konfiguration und Rezept

Beim Serverstart wird `$profile:DayZRecycling26/Composting.json` geladen. Fehlt die Datei, erzeugt der Server eine Standardkonfiguration; fehlerhafte oder ungültige Konfigurationen deaktivieren das Kompostieren und werden im Server-Script-Log gemeldet. Die passende Vorlage liegt unter `ServerConfig/DayZRecycling26/Composting.json`. Änderungen an der Laufzeitdatei erfordern einen Serverneustart.

Welche Rezeptmodule aktiv sind, wird über boolesche Schalter in `Composting.json` gesteuert. `Vanilla_rezepte: true` aktiviert die Vanilla-Zutatenliste aus `Source/Scripts/3_Game/DayZRecycling26/DZR26_VanillaRezept.c`, die im PBO enthalten ist. Bei `false` wird die Vanilla-Liste nicht aktiviert und ihre Lebensmittelklassen werden nicht validiert. Weitere Mod-Rezeptmodule können später mit eigenen Dateien und Schaltern ergänzt werden. PBO-Dateien sind gepackt, aber kein Schutz vor dem Auslesen des Inhalts.

```json
{
  "Enabled": true,
  "Vanilla_rezepte": true
}
```

Wird dieser Schalter deaktiviert, gibt es in dieser Version kein aktives Rezeptmodul und die Kompostieraktion kann nicht ausgeführt werden.

Im geöffneten Vanilla-Ölfass kann der Spieler mit einer `Shovel` oder `FieldShovel` in der Hand die Aktion **Kompostieren** starten. Verarbeitet werden nur die konfigurierten Vanilla-Lebensmittel, wenn ihr tatsächlicher Food-Stage `ROTTEN` oder `BURNED` ist. Benötigt werden ein `Lard` mit mindestens 25 % Quantity sowie entweder ein `Guts` oder zwei `SmallGuts`; ein einzelner `Bone`-Stapel ist optional. Jedes nicht zugelassene Cargo-Item oder Attachment blockiert das Rezept.

Eine erfolgreiche Aktion verbraucht alle zugelassenen Lebensmittel und Zutaten, erzeugt `GardenLime` (bevorzugt am Boden, ersatzweise im Spielerinventar), verbraucht bei einem nassen Durchgang 50.000 ml Wasser und beschädigt Schaufel und Fass. Wird kein Ausgabe-Item erstellt, bleiben Zutaten, Wasser und Haltbarkeit unverändert.

Die aktuelle Aktionsdauer ist fest auf 150 Sekunden trocken bzw. 75 Sekunden mit Wasser gesetzt. Ertrag, Füllschwelle, Zutatenklassen, Knochenabzug und Verschleiß lassen sich über die Serverkonfiguration einstellen.

Die Serverkonfiguration wird beim Verbinden an den Client übertragen, damit Aktionsanzeige und Wasser-Schwellenwert übereinstimmen. Nur Wasser aktiviert den nassen Durchgang; andere Flüssigkeiten werden nicht verbraucht und zählen als trocken. Wechselt der Nass-/Trockenmodus während der Aktion, wird sie abgebrochen. Der nasse Multiplayer-Ablauf und weitere Grenzfälle bleiben im Spiel zu testen.

## Geplante Erweiterung: Custom Random Present

Das Present-System ist ein Konzept und **nicht Bestandteil der aktuellen Implementierung**. Vorgesehen ist eine optionale Present-Chance bei erfolgreicher Kompostierung. Die vollständige optionale Kombination aus 5 Regenwürmern, 20 Federn und 1 Papier soll eine 100-%-Chance auf höchstens ein zusätzliches Item geben. Bei Teilmengen soll die Chance vorläufig aus den konfigurierbaren Anteilen Papier 15 %, Regenwürmer 25 % und Federn 60 % berechnet werden; diese Werte müssen noch im Spiel balanciert werden.

Die möglichen Items sollen in häufige, seltene und sehr seltene Pools fallen. Als noch unverbindliche Testgewichte sind 80 %, 18 % und 2 % vorgesehen. Geplant sind ein Present-Hauptschalter in der Hauptkonfiguration und separate Present-Einstellungs-/Loot-Dateien für Vanilla und unterstützte Mod-Rezeptmodule. Die entsprechenden Dateien sollen nur geladen werden, wenn sowohl Presents als auch das zugehörige Rezeptmodul aktiviert sind.

Es wurden dafür noch keine Konfigurationsdateien, Klassen oder Scripts erstellt. Umsetzung und Tests erfolgen erst nach Abschluss der Konzept- und Balanceentscheidungen.

## Script-Namenskonvention

- Eigene globale Klassen, Funktionen, Enums und Konstanten beginnen mit `DZR26_`.
- Neue Methoden, die direkt an Vanilla-Klassen ergänzt werden, beginnen ebenfalls mit `DZR26_`. Methoden innerhalb eigener `DZR26_`-Klassen benötigen den Präfix nicht erneut.
- Erforderliche Vanilla-Overrides und Engine-Callbacks behalten den von DayZ erwarteten Namen und ihre Signatur.
- Der Präfix hilft, Kollisionen mit Vanilla und anderen Mods zu vermeiden; er wird nicht auf Benutzeroberflächentexte oder Vanilla-Bezeichner angewendet.

## Vorbereitete Struktur

```text
DayZRecycling26/
  Source/
    $PBOPREFIX$
    config.cpp (wird bei der Implementierung ergänzt)
    Scripts/
      3_Game/DayZRecycling26/
      4_World/DayZRecycling26/
      5_Mission/DayZRecycling26/
  ServerConfig/
    DayZRecycling26/
  Release/
    @DayZRecycling26/
      Addons/
      Keys/
```

- `Source/` ist die Addon-Quelle, aus der später `DayZRecycling26.pbo` gepackt wird. Die Script-Ordner sind vorbereitet; die Implementierung hat noch nicht begonnen.
- `$PBOPREFIX$` enthält den virtuellen Addon-Präfix, der beim Packen des PBO verwendet wird.
- `ServerConfig/DayZRecycling26/` ist für Beispielkonfigurationen und Hinweise für Serverbetreiber vorgesehen. Die Laufzeitkonfiguration soll im DayZ-Serverprofil liegen und nicht aus dem PBO geladen werden.
- `Release/@DayZRecycling26/` ist die vorgesehene, im Launcher ladbare Distributionsstruktur. Das fertige PBO kommt nach `Addons/`. Signaturschlüssel müssen sicher verwahrt und dürfen nicht eingecheckt werden.
- `.gitkeep`-Dateien dienen nur dazu, leere Ordner beizubehalten, und müssen beim Packen des Addons ausgeschlossen werden.

Zuerst wird das Vanilla-Kompostierungsmodul für das Fass umgesetzt. Munitions-Recycling bleibt ein separates späteres Modul. Siehe die Dateien `PROJEKTDOKUMENTATION.md` und `TODO.md` im Projektordner.
