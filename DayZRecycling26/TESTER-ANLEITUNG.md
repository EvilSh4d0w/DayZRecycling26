# DayZ Recycling 26 – Testpaket

Der lokale Dedicated-Server-Start und die Script-Kompilierung wurden mit DayZ 1.30.164.289 geprüft. Das Rezept selbst wurde noch nicht im Spiel ausgeführt; dies ist weiterhin ein **Testprototyp**, kein fertiger Release.

## Was im ZIP enthalten ist

- `@DayZRecycling26\Addons\DayZRecycling26.pbo` – die Mod-Datei. Diesen Mod-Ordner brauchen Server **und** alle testenden Clients.
- `ServerConfig\DayZRecycling26\Composting.json` – optionale Server-Konfigurationsvorlage.

## Installation

1. Den Ordner `@DayZRecycling26` neben den DayZ-Server bzw. in den DayZ-Installationsordner des testenden Clients entpacken.
2. Die Mod auf dem Server **und** auf jedem Client über den DayZ Launcher aktivieren. Bei einem dedizierten Server `@DayZRecycling26` zur vorhandenen `-mod=`-Liste hinzufügen.
3. Optional die JSON-Vorlage nach `<Serverprofil>\DayZRecycling26\Composting.json` kopieren. Ohne diese Datei erstellt die Mod beim Serverstart ihre Standardkonfiguration. Nach Änderungen den Server neu starten.
4. Falls der Server Mod-Signaturen erzwingt: Dieses Test-PBO ist nicht signiert und wird dort voraussichtlich abgewiesen. Für den Test einen passenden unsignierten Testserver verwenden oder den Betreiber um Signierung mit seinem Server-Schlüssel bitten. Private Schlüssel nicht weitergeben.

## Kurzer Funktionstest

1. Ein Vanilla-Ölfass öffnen und mit einer `Shovel` oder `FieldShovel` in der Hand prüfen, ob die Kompostieraktion erscheint.
2. Nur verdorbene oder verbrannte, zugelassene Lebensmittel in das Fass legen. Das Cargo muss mindestens zu 95 % belegt sein.
3. `Lard` mit mindestens 25 % Menge und entweder ein `Guts` oder zwei `SmallGuts` hinzufügen. `Bone` ist optional.
4. Aktion starten und prüfen, ob `GardenLime` entsteht und Zutaten sowie gegebenenfalls 50.000 ml Wasser korrekt verbraucht werden.
5. Zusätzlich Abbruch, geschlossenes Fass, falsche Zutaten und blockierte Ausgabe testen. Dabei darf bei einem fehlgeschlagenen Abschluss nichts verbraucht werden.

Bitte Fehler zusammen mit Testschritt, Client-/Server-Log und DayZ-Version zurückmelden. Vor dem Teilen Logs auf persönliche Daten prüfen.
