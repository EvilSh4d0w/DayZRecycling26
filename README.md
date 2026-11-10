# DayZ Recycling 26 – Mod-Ordnerstruktur

Dies ist ein unabhängiges Community-Projekt und steht nicht in Verbindung mit Bohemia Interactive.

## Aktueller Stand

Der Kompostierungsprototyp ist als PBO gebaut. Eine isolierte lokale DayZ-Serverinstanz (1.30.164.289) hat das PBO geladen und die Scriptmodule kompiliert. Ein trockener Kompostierungsdurchgang wurde auf einem dedizierten Server mit verbundenem Client im Spiel erfolgreich abgeschlossen. Weitere Tests, insbesondere zu Wasser, Abbruch und Grenzfällen, sowie das Balancing stehen noch aus.

## Konfiguration und Rezept

Beim Serverstart wird `$profile:DayZRecycling26/Composting.json` geladen. Fehlt die Datei, erzeugt der Server eine Standardkonfiguration; fehlerhafte oder ungültige Konfigurationen deaktivieren das Kompostieren und werden im Server-Script-Log gemeldet. Änderungen an der Laufzeitdatei erfordern einen Serverneustart.

Welche Rezeptmodule aktiv sind, wird über boolesche Schalter in `Composting.json` gesteuert. `Vanilla_rezepte: true` aktiviert die Vanilla-Zutatenliste aus `Source/Scripts/3_Game/DayZRecycling26/DZR26_VanillaRezept.c`, die im PBO enthalten ist. Bei `false` wird die Vanilla-Liste nicht aktiviert und ihre Lebensmittelklassen werden nicht validiert. Weitere Mod-Rezeptmodule können später mit eigenen Dateien und Schaltern ergänzt werden.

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

## Geplante Erweiterungen

Die folgenden Funktionen sind Ideen für die weitere Entwicklung und noch nicht Bestandteil der aktuellen Implementierung. Umfang, Balancing und technische Umsetzung können sich im Laufe der Planung ändern.

### CookZ-Rezeptkompatibilität

Die Kompostierung soll um passende Lebensmittel und Zutaten aus **CookZ** erweitert werden. Die zusätzlichen Klassen sollen gezielt in ein eigenes Rezeptmodul aufgenommen werden, damit die CookZ-Kompatibilität unabhängig aktiviert und gepflegt werden kann.

### Munitionsrecycling

Ein eigenes Recyclingmodul soll es ermöglichen, Munition in ihre wiederverwendbaren Bestandteile zu zerlegen. Diese Materialien könnten anschließend als Zutaten für den Bau neuer Munition dienen. Welche Munitionsarten, Bestandteile und Herstellungsrezepte unterstützt werden, muss noch festgelegt und im Spiel ausbalanciert werden.

### Schrottverwertung

Auch die Verwertung von Schrott ist geplant. Die Grundidee: Gegenstände, die in der Spielwelt gefunden werden, lassen sich zerlegen und liefern Ressourcen, aus denen sich andere Gegenstände herstellen lassen. Welche Fundstücke verwertet werden können und welche Materialien oder Rezepte daraus entstehen, ist noch offen.

### Kompatibilität mit anderen Mods

Alle Recyclingbereiche sollen nach Möglichkeit erweiterbar und mit ausgewählten Fremdmods kompatibel sein. Zusätzliche Gegenstände und Rezepte sollen modular ergänzt werden können, ohne die Vanilla-Funktionen vorauszusetzen oder andere Mods unnötig zu beeinflussen. Welche Mods konkret unterstützt werden, wird zu einem späteren Zeitpunkt festgelegt.

### Custom Random Present

Das Present-System ist ein Konzept und **nicht Bestandteil der aktuellen Implementierung**. Vorgesehen ist eine optionale Present-Chance bei erfolgreicher Kompostierung. Die vollständige optionale Kombination aus 5 Regenwürmern, 20 Federn und 1 Papier soll eine 100-%-Chance auf höchstens ein zusätzliches Item geben. Bei Teilmengen soll die Chance vorläufig aus den konfigurierbaren Anteilen Papier 15 %, Regenwürmer 25 % und Federn 60 % berechnet werden; diese Werte müssen noch im Spiel balanciert werden.

Die möglichen Items sollen in häufige, seltene und sehr seltene Pools fallen. Als noch unverbindliche Testgewichte sind 80 %, 18 % und 2 % vorgesehen. Geplant sind ein Present-Hauptschalter in der Hauptkonfiguration und separate Present-Einstellungs-/Loot-Dateien für Vanilla und unterstützte Mod-Rezeptmodule. Die entsprechenden Dateien sollen nur geladen werden, wenn sowohl Presents als auch das zugehörige Rezeptmodul aktiviert sind.

Es wurden dafür noch keine Konfigurationsdateien, Klassen oder Scripts erstellt. Umsetzung und Tests erfolgen erst nach Abschluss der Konzept- und Balanceentscheidungen.

Die Erweiterungen sollen schrittweise als getrennte, optionale Module entwickelt werden. So können Serverbetreiber die gewünschten Recyclingbereiche und unterstützten Mod-Rezepte passend zu ihrer Modliste auswählen.
