# DayZ Recycling 26 – Mod-Ordnerstruktur

Der öffentliche Modname lautet **DayZ Recycling 26**. Ordner-, Addon-, PBO- und Scriptpfad-Präfix ist `DayZRecycling26` (ohne Leerzeichen). Für mod-eigene Script-Bezeichner gilt die getrennte Namenskonvention `DZR26_`.

## Aktueller Stand

Das erste serverseitige Kompostierungsgerüst ist als PBO gebaut. Eine isolierte lokale DayZ-Serverinstanz (1.30.164.289) hat das PBO geladen, Game-/World-/Mission-Scriptmodule fehlerfrei kompiliert und die Standardkonfiguration im Testprofil erstellt. Die Fass-Aktion und das Rezept wurden noch nicht im Spiel ausgeführt; insbesondere Client-Verbindung, Fass-Cargo, Wasser, Abbruch und Produktausgabe müssen noch praktisch getestet werden.

Mit installiertem DayZ Tools lässt sich das PBO aus dem Mod-Ordner bauen:

```powershell
.\BuildMod.ps1
```

Wenn die PowerShell-Ausführungsrichtlinie das Skript blockiert, kann es für diesen Aufruf mit `powershell.exe -NoProfile -ExecutionPolicy Bypass -File .\BuildMod.ps1` gestartet werden; die Systemeinstellung wird dadurch nicht geändert. Das Skript prüft `config.cpp` syntaktisch, packt die Quellkonfiguration und Enforce-Scripts und prüft den erzeugten PBO-Inhalt. Bei diesem Build wurde `config.bin` nicht als Ersatz verwendet: Der lokale DayZ-Server registrierte damit die `CfgMods`-Scriptmodule nicht, während `config.cpp` korrekt geladen wurde. Das fertige Addon wird nach `Release/@DayZRecycling26/Addons/DayZRecycling26.pbo` geschrieben. Es wird nicht signiert; für signaturpflichtige Server muss ein eigener Schlüssel verwendet werden.

## Konfiguration und Rezept

Beim Serverstart wird `$profile:DayZRecycling26/Composting.json` geladen. Fehlt die Datei, erzeugt der Server eine Standardkonfiguration; fehlerhafte oder ungültige Konfigurationen deaktivieren das Kompostieren und werden im Server-Script-Log gemeldet. Die passende Vorlage liegt unter `ServerConfig/DayZRecycling26/Composting.json`. Änderungen an der Laufzeitdatei erfordern einen Serverneustart.

Im geöffneten Vanilla-Ölfass kann der Spieler mit einer `Shovel` oder `FieldShovel` in der Hand die Aktion **Kompostieren** starten. Verarbeitet werden nur die konfigurierten Vanilla-Lebensmittel, wenn ihr tatsächlicher Food-Stage `ROTTEN` oder `BURNED` ist. Benötigt werden ein `Lard` mit mindestens 25 % Quantity sowie entweder ein `Guts` oder zwei `SmallGuts`; ein einzelner `Bone`-Stapel ist optional. Jedes nicht zugelassene Cargo-Item oder Attachment blockiert das Rezept.

Eine erfolgreiche Aktion verbraucht alle zugelassenen Lebensmittel und Zutaten, erzeugt `GardenLime` (bevorzugt am Boden, ersatzweise im Spielerinventar), verbraucht bei einem nassen Durchgang 50.000 ml Wasser und beschädigt Schaufel und Fass. Wird kein Ausgabe-Item erstellt, bleiben Zutaten, Wasser und Haltbarkeit unverändert.

Die aktuelle Aktionsdauer ist fest auf 150 Sekunden trocken bzw. 75 Sekunden mit Wasser gesetzt. Ertrag, Füllschwelle, Zutatenklassen, Knochenabzug und Verschleiß lassen sich über die Serverkonfiguration einstellen.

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
