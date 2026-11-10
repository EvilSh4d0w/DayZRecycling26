# Projektdokumentation: DayZ Recycling 26

**Stand:** 5. November 2026  
**Projektstatus:** Erster Script-Prototyp angelegt; Packen und Tests im DayZ-Spiel stehen noch aus.
**Modname:** DayZ Recycling 26

## 1. Projektziel und Priorität

Geplant ist eine modulare, möglichst assetarme Recycling-Mod für DayZ. Entwickelt wird zunächst **nur das Recycling verdorbener und/oder verbrannter Lebensmittel zu Dünger im Vanilla-Ölfass**. Das Munitions-Recycling bleibt als getrennte, spätere Erweiterung vorgemerkt. Es ist kein Bestandteil des ersten Entwicklungsziels.

Der erste Release soll sich auf Vanilla-Gegenstände und ein nachvollziehbares, serverseitig kontrolliertes Rezept konzentrieren. Eigene Modelle, Texturen oder Sounds sind nicht als Voraussetzung eingeplant. Eine spätere Erweiterbarkeit für Gegenstände und Rezepte anderer Mods bleibt ein Architekturziel, aber zusätzliche Mod-Kompatibilität soll den ersten Prototyp nicht blockieren.

## 2. Hauptmodul: Kompostierung im Ölfass

### Geplanter Ablauf

1. Der Spieler verwendet ein Vanilla-Ölfass und öffnet dessen Deckel.
2. Die zu kompostierenden Lebensmittel und notwendigen Zutaten werden in das Fass gelegt.
3. Als notwendige Zutaten sind ein `Lard` mit mindestens 25 % Quantity und entweder **1x Guts** oder **2x SmallGuts** vorgesehen.
4. Der Spieler hält eine Vanilla-`FieldShovel` (Field Shovel) oder `Shovel` (Shovel) in der Hand und startet die Verarbeitung am Fass.
5. Wasser ist optional: Ein Durchgang kann trocken oder mit Wasser durchgeführt werden. Für einen Durchgang mit Wasser müssen mindestens 25 % der Fasskapazität vorhanden sein; pro erfolgreichem Durchgang werden genau 25 % der Fasskapazität verbraucht.
6. Knochen sind optional; jeder fehlende Knochen gegenüber dem vollen 10er-Stapel senkt den Garden-Lime-Ertrag um 1 Prozentpunkt. Ein vollständig fehlender Knochenstapel (0 Knochen) bedeutet insgesamt 10 % Ertragsabzug.
7. Bei jedem erfolgreich abgeschlossenen Durchgang werden die vorgesehenen Zutaten verarbeitet, Dünger ausgegeben und sowohl die verwendete Schaufel als auch das Ölfass beschädigt.

Als organische Rezept-Eingabe sind ausschließlich Lebensmittelklassen zulässig, die eine `ROTTEN`- und/oder `BURNED`-Food-Stage haben, und deren tatsächlicher aktueller Zustand `ROTTEN` oder `BURNED` ist. Frische, rohe, lediglich gekochte/getrocknete oder nur beschädigte Lebensmittel sind ungültig. `Cannabis`, Tierkadaver und alle sonstigen Items außerhalb der zulässigen Lebensmittel und ausdrücklich festgelegten Rezeptzutaten sind ausgeschlossen.

Der Fassinhalt darf ausschließlich aus diesen gültigen verdorbenen/verbrannten Lebensmitteln sowie den Rezeptzutaten Fett, `Guts`/`SmallGuts` und optional `Bone` bestehen. Jedes andere Item im Fass blockiert die Verarbeitung und darf nicht stillschweigend ignoriert werden. Die konkrete Vanilla-Klassen-Allowlist und die Zuordnung der Zutaten sind vor der Implementierung gegen den Ziel-Build zu prüfen.

### Verbindliche Konzeptpunkte

Für den MVP sind die folgenden Rezept- und Verarbeitungsgrundlagen festgelegt. Die noch offenen Entscheidungen und technischen Prüfungen sind separat aufgeführt.

- Das Ölfass ist der Verarbeitungsbehälter.
- Für den Start ist ein offener Fassdeckel Voraussetzung.
- Als Werkzeuge sind die Vanilla-Klassen `FieldShovel` (Field Shovel) und `Shovel` (Shovel) vorgesehen; der Spieler hält eine davon während der Aktion in der Hand.
- Als notwendige Zutaten sind ein `Lard` mit mindestens 25 % Quantity sowie entweder `1x Guts` oder `2x SmallGuts` eingeplant. `Lard`-Quantity oberhalb der Mindestanforderung beeinflusst den Ertrag nicht.
- Bei `Guts` und `SmallGuts` werden nur die Item-Anzahlen geprüft (`1x Guts` oder `2x SmallGuts`); Quantity wird weder geprüft noch für die Ertragsberechnung berücksichtigt. Die vorhandenen Innereien-Items werden bei Erfolg vollständig verbraucht.
- `GardenLime` ist das festgelegte Endprodukt der Kompostierung.
- Pflichtzutaten müssen vorhanden sein; nach Abzug der Rezeptzutaten und vorhandenen Knochen müssen mindestens 95 % des für Lebensmittel verfügbaren Fass-Cargos mit zulässigen Lebensmitteln belegt sein, andernfalls startet die Aktion nicht. Diese Cargo-Flächenbedingung ist ausschließlich eine Zulassungsschwelle und beeinflusst die Garden-Lime-Ausgabe nicht. Der Referenzdurchgang soll bei erfüllter Schwelle, allen Lebensmitteln auf 100 % Quantity, `Lard` bei mindestens 25 % und einem vollen 10er-Bone-Stapel mit Wasser einen vollen `GardenLime`-Beutel (5000 g) ergeben.
- Die Ertragsberechnung erfolgt in dieser Reihenfolge: Wasserbasis bestimmen (mit Wasser 5000 g, trocken nach 25 % Abzug 3750 g); danach den Knochenabzug anwenden. Dieser reduzierte Betrag ist die neue 100-%-Basis, auf die anschließend der Food-Quantity-Faktor angewendet wird. Dieser Faktor ist die Summe der aktuellen Quantities aller zulässigen Lebensmittel geteilt durch die Summe ihrer jeweiligen Maximal-Quantities. Bei 10 Knochen entfällt der Knochenabzug; je fehlendem Knochen wird 1 Prozentpunkt abgezogen, höchstens 10 Prozentpunkte bei 0 Knochen. Das Ergebnis wird auf ganze Gramm aufgerundet und auf maximal 5000 g `GardenLime` begrenzt.
- Wasser ist optional. Bei einem trockenen Durchgang wird kein Wasser vorausgesetzt oder verbraucht. Wird Wasser genutzt, müssen mindestens 25 % der Fasskapazität vorhanden sein; pro erfolgreichem Durchgang werden genau 25 % der Fasskapazität verbraucht und der Wasserabzug entfällt.
- `Lard` muss mindestens 25 % seiner maximalen Quantity haben, sonst wird die Aktion abgelehnt. Die Quantity von `Lard` oberhalb dieser Schwelle beeinflusst den Ertrag nicht.
- Knochen sind optional; ein voller 10er-Stapel bedeutet keinen Ertragsabzug. Jeder fehlende Knochen senkt den jeweiligen Ertrag um 1 Prozentpunkt; ohne Knochen beträgt der Abzug 10 %.
- Bei erfolgreicher Verarbeitung werden alle im Fass befindlichen zulässigen Cargo-Items verbraucht: sämtliche gültigen verdorbenen/verbrannten Lebensmittel, das vorgesehene `Lard`, entweder `Guts` oder `2x SmallGuts` sowie alle vorhandenen Knochen. Bei einem trockenen Durchgang wird kein Wasser verbraucht. Bei Wassernutzung werden 25 % der Fasskapazität verbraucht (laut Recherche 50.000 ml bei einer Kapazität von 200.000 ml).
- Jeder erfolgreich abgeschlossene trockene Durchgang beschädigt die `Shovel` um 15 HP, die `FieldShovel` um 20 HP und das Fass um 25 HP. Bei einem Durchgang mit Wasser wird der jeweilige Verschleiß um 50 % verringert: `Shovel` 7,5 HP, `FieldShovel` 10 HP und Fass 12,5 HP.
- Die vorläufige Aktionsdauer beträgt trocken 2,5 Minuten (150 Sekunden) und mit Wasser 1,25 Minuten (75 Sekunden); vor dem Release im Spiel testen und bei Bedarf balancieren.
- Das Ausgabeprodukt soll grundsätzlich sicher auf dem Boden platziert werden. Ist das nicht möglich, wird es ersatzweise ins Spielerinventar gelegt. Sind weder sichere Bodenausgabe noch Inventarplatz möglich, wird die Aktion vor Verbrauch von Zutaten, Wasser oder Haltbarkeit abgebrochen und dem Spieler ein Hinweis angezeigt.
- Bei einem Aktionsabbruch werden weder Schaufel noch Fass beschädigt.
- Bei einem Abbruch gibt es keine Verarbeitung und keinen Ertrag; Lebensmittel, Zutaten, Wasser, Knochen und Haltbarkeit bleiben unverändert.
- Aktion, Verbrauch, Ertragsberechnung und Ausgabe werden serverseitig validiert und ausgeführt.

### Noch festzulegende Details

- Im Spiel prüfen, ob Cargo-Belegung, Wasserfüllung/-verbrauch und der offene Deckel mit dem geplanten Rezept zusammen funktionieren.
- Festlegen und testen, wie die als Zutat verwendete `Lard`-Klasse von der allgemeinen Lebensmittel-Allowlist abgegrenzt wird; sie besitzt selbst Rotten- und Burned-Stages.
- Mindestzustand und Verhalten bei bereits beschädigter Schaufel oder beschädigtem Fass.
- Verhalten beim Schließen des Deckels, Wegbewegen des Spielers oder bei verändertem Fassinhalt während der Aktion.

Die Vanilla-Klassen und -Mengen sind gegen den installierten Build 1.30.164.289 geprüft und in [VANILLA_VERDERBLICHE_LEBENSMITTEL.md](./VANILLA_VERDERBLICHE_LEBENSMITTEL.md) sowie [VANILLA_KOMPOSTER_WERKZEUGE_UND_ZUTATEN.md](./VANILLA_KOMPOSTER_WERKZEUGE_UND_ZUTATEN.md) dokumentiert. Ein erster Script-Prototyp liegt in [DayZRecycling26/](./DayZRecycling26/); er wurde noch nicht im laufenden Spiel getestet. Technische Machbarkeit, tatsächliches Spielverhalten und abweichende Server-Mods bleiben zu prüfen.

## 3. Konzept: Custom Random Present (nicht implementiert)

Das optionale Present-System soll die Kompostierung ergänzen, ohne die reguläre Dünger-Ausgabe oder bestehende Rezepte zu verändern. Ein Present-Wurf findet nur nach erfolgreichem Abschluss eines aktivierten Rezeptmoduls statt. Das Present-System ist zusätzlich separat abschaltbar.

### Zutaten und Chance

Die drei zusätzlichen, optionalen Zutaten sind:

- 5 Regenwürmer
- 20 Federn
- 1 Papier

Bei vollständiger Sollmenge beträgt die Chance auf genau ein zusätzliches Present 100 %. Für Teilmengen gilt vorläufig eine gewichtete, lineare Formel:

`Chance = min(Papier / 1, 1) × 15 % + min(Regenwürmer / 5, 1) × 25 % + min(Federn / 20, 1) × 60 %`

Die Anteile ergeben zusammen 100 %. Mengen oberhalb der Sollmenge erhöhen die Chance nicht. Die Startanteile (Papier 15 %, Regenwürmer 25 %, Federn 60 %) berücksichtigen vorläufig die unterschiedliche Beschaffbarkeit, sind aber Balancing-Hypothesen und vor einer Implementierung durch Spieltests zu überprüfen.

Bei erfolgreicher Kompostierung werden die für den Present-Versuch angebotenen Zutaten verbraucht, auch wenn der Zufallswurf keinen Drop ergibt. Bei abgebrochener oder fehlgeschlagener Kompostierung bleiben alle Zutaten erhalten. Vor Umsetzung muss die technische Zählung von Stapeln und mehreren Items im Fass geklärt werden.

### Present-Auswahl und Konfiguration

- Pro erfolgreichem Present-Wurf wird höchstens ein zusätzliches Item erzeugt.
- Die Beute wird nach Seltenheit in **häufig**, **selten** und **sehr selten** aufgeteilt. Als noch zu testende Auswahlgewichte sind 80 %, 18 % und 2 % vorgesehen; die Items innerhalb jeder Stufe werden aus dem jeweiligen konfigurierten Loot-Pool ausgewählt.
- Die Seltenheitsgewichte und Item-Pools sollen konfigurierbar sein. Konkrete Items und endgültige Gewichte bleiben bis zur Balanceprüfung offen.
- Die Hauptkonfiguration erhält nur einen globalen Present-Schalter. Present-Einstellungen und Item-Pools werden in separaten Dateien für Vanilla und unterstützte Mod-Rezeptmodule gehalten.
- Eine Present-Datei wird nur ausgewertet, wenn das Present-System und das zugehörige Rezeptmodul aktiviert sind. Damit können Present-Drops zusätzlich unabhängig von den Rezepten deaktiviert werden, aber nicht ohne erfolgreiches zugehöriges Rezept auftreten.
- Fehler in einer optionalen Present-Datei sollen im Serverlog sichtbar sein und nur das betroffene Present-Modul deaktivieren, nicht die reguläre Kompostierung.

### Ausgabe und spätere Tests

Die Ausgabe von `GardenLime` und einem ausgelosten Present muss vor dem Verbrauch von Zutaten, Wasser und Haltbarkeit zuverlässig möglich sein. Kann ein erforderliches Ausgabe-Item weder sicher am Boden noch im Inventar erzeugt werden, soll die Verarbeitung ohne Verbrauch und Verschleiß abbrechen. Zu testen sind insbesondere vollständige und teilweise Zutatenmengen, die resultierende Wahrscheinlichkeit, Seltenheitsverteilung, getrennte Modulschalter, ungültige Konfigurationen, Aktionsabbrüche und blockierte Ausgabe.

Dieses Konzept ist noch nicht implementiert. Die konkreten Konfigurationsdateien, Klassen, Loot-Pools und Laufzeitlogik werden erst nach Abschluss der Konzept- und Balanceentscheidungen umgesetzt.

## 4. Spätere Erweiterung: Munitions-Recycling

Die Munitionsverwertung bleibt Teil der langfristigen Idee, wird aber nach der Kompostierung geplant und umgesetzt. Der erste Release soll nicht durch die breite Abdeckung unterschiedlicher Munitionsklassen, Kaliber, Typen und Stapelgrenzen verzögert werden.

Die bisher vereinbarten Leitplanken für diese spätere Erweiterung bleiben erhalten:

- Vanilla-Munition soll der Ausgangspunkt sein; Mod-Munition und Werkzeuge sollen später über Konfiguration integrierbar sein.
- Rezepte verwenden feste Mengen je Rezept. Größere modifizierte Stapel erhöhen den Ertrag pro Durchgang nicht automatisch; Überschüsse bleiben bestehen.
- Der Spieler hält ein gültiges Werkzeug in der Hand und kombiniert es mit dem Munitionsstapel.
- Ein Abbruch verbraucht keine Munition, beschädigt das Werkzeug nicht und erzeugt keine Produkte.
- Produkte werden nach erfolgreichem Abschluss ausgegeben; die genaue sichere Ausgabe-/Platzierungslogik wird bei Implementierung festgelegt.
- Zufällige Nebenprodukte werden serverseitig einmal pro erfolgreichem Durchgang bestimmt.
- Die Konfiguration wird beim Serverstart eingelesen. Ungültige oder doppelte Rezepte werden deaktiviert und protokolliert.

Die Dateien [VANILLA_MUNITIONEN.md](./VANILLA_MUNITIONEN.md) und [VANILLA_WERKZEUGE_UND_PRODUKTE.md](./VANILLA_WERKZEUGE_UND_PRODUKTE.md) sind Rechercheunterlagen für diese spätere Erweiterung. Die dort aufgeführten Munitions-Stapelwerte beruhen auf einem öffentlichen Community-Konfigurationsdump und sind nicht abschließend gegen den installierten DayZ-Build verifiziert. Sie sind daher keine Grundlage für ein Release-Rezept, bis sie gegen die Zielversion geprüft wurden.

## 5. Technische und administrative Leitlinien

- Mod-eigene globale Script-Bezeichner (z. B. Klassen, globale Funktionen, Enums und Konstanten) verwenden den Präfix `DZR26_`, um Namenskollisionen mit Vanilla und anderen Mods zu vermeiden. Neue Methoden, die direkt an Vanilla-Klassen ergänzt werden, erhalten ebenfalls `DZR26_`; Methoden innerhalb eigener `DZR26_`-Klassen müssen den Präfix nicht nochmals wiederholen. Erforderliche Vanilla-Overrides und Engine-Callbacks behalten exakt den von DayZ erwarteten Namen und ihre Signatur.
- `DZR26_` ist ausschließlich der Script-Bezeichner-Präfix. Addon-, PBO-, Ordner- und Scriptpfadnamen bleiben beim bestehenden Präfix `DayZRecycling26`.
- Serverbetreiber sollen relevante Rezept- und Balanceparameter in einer eigenen Konfiguration ändern können, ohne Scripts bearbeiten zu müssen.
- Die Konfiguration wird beim Serverstart geladen; Änderungen werden nach einem Neustart wirksam.
- Fehlerhafte, doppelte oder widersprüchliche Rezepte werden deaktiviert und in einer Logdatei nachvollziehbar ausgegeben.
- Der Server ist maßgeblich für Aktionsprüfung, Zutatenverbrauch, Zufallsentscheidungen, Verschleiß und Ertrag.
- Der erste Kompostierungs-Prototyp soll ohne zwingende Abhängigkeiten von anderen Mods funktionieren.
- Die nötigen Script- und Konfigurationsstrukturen sollen spätere, getrennte Module ermöglichen, ohne jetzt bereits das Munitionssystem umzusetzen.
- Spielerzustände wie Gesundheit, Blut, Temperatur oder Krankheit beeinflussen die Erträge im ersten Release nicht.

## 6. Aktueller Entwicklungsstand

- Das Mod-Addon mit Fass-Aktion, Rezeptprüfung, serverseitigem Abschluss und profilbasierter Konfiguration ist als erster Script-Prototyp angelegt und mit DayZ Tools zu einem PBO gebaut. Eine isolierte lokale DayZ-Serverinstanz (1.30.164.289) lud das PBO, kompilierte Game-/World-/Mission-Scripts ohne DZR26-Fehler und erzeugte die Standardkonfiguration im Testprofil. Client-Verbindung und Ingame-Rezepttests stehen noch aus.
- Die To-do-Liste priorisiert jetzt die Kompostierung; Munitions-Recycling ist als spätere Erweiterung gekennzeichnet.
- `GardenLime` ist als Endprodukt festgelegt. Wasserbasis, Knochenabzug, Food-Quantity-Formel, Aufrundung auf ganze Gramm mit 5000-g-Maximum und vorläufige Aktionsdauer sind definiert. Vanilla-Klassen und -Mengen wurden gegen Build 1.30.164.289 geprüft; praktische Spieltests bleiben offen.
- [VANILLA_VERDERBLICHE_LEBENSMITTEL.md](./VANILLA_VERDERBLICHE_LEBENSMITTEL.md) enthält die gegen Build 1.30.164.289 geprüften Vanilla-Food-Stages und -Mengen als Grundlage für die Rezept-Allowlist.
- [VANILLA_KOMPOSTER_WERKZEUGE_UND_ZUTATEN.md](./VANILLA_KOMPOSTER_WERKZEUGE_UND_ZUTATEN.md) enthält die aus den installierten Vanilla-PBOs geprüften Fass-, Werkzeug-, Zutaten- und Garden-Lime-Daten.
- Die Recherchedateien zu Vanilla-Munition sowie Werkzeugen und Produkten bleiben als Referenz für die spätere Erweiterung erhalten.

## 7. Nächste Schritte

1. Client gegen einen Testserver mit der Mod verbinden und prüfen, ob die Aktion am offenen Fass erscheint.
2. Cargo-Belegung mit Zutaten, Wasser, Deckelverhalten und sichere Produktausgabe im Spiel praktisch prüfen.
3. Erfolgs-, Abbruch-, Fehlkonfigurations- und Mehrspielerfälle testen.
4. Erst nach einem stabilen Kompostierungsmodul entscheiden, wann die Munitions-Erweiterung begonnen wird.

Die jeweils offenen Arbeitspunkte und ihre Reihenfolge stehen in [TODO.md](./TODO.md).

## 8. Projekt- und Mod-Ordnerstruktur

Der Modname wird in Addon-, PBO- und Ordnerbezeichnern ohne Leerzeichen als `DayZRecycling26` geschrieben. Für mod-eigene Script-Bezeichner gilt davon getrennt die Namenskonvention `DZR26_` (siehe technische Leitlinien). Die Struktur in [DayZRecycling26/](./DayZRecycling26/) trennt PBO-Quellcode, Serverprofil-Konfigurationen und paketierte Release-Ausgaben; `BuildMod.ps1` baut das PBO reproduzierbar aus den Quelldateien.
