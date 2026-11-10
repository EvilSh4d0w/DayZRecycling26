# To-do: DayZ Recycling 26

> **Aktuelle Priorität:** Zuerst wird das Vanilla-basierte Recycling verdorbener und/oder verbrannter Lebensmittel im Ölfass entwickelt. Das Munitions-Recycling bleibt Teil der langfristigen Mod-Idee, ist aber eine optionale spätere Erweiterung und kein Bestandteil des ersten Entwicklungsziels. Siehe [PROJEKTDOKUMENTATION.md](./PROJEKTDOKUMENTATION.md) für den aktuellen Konzeptstand.

## Ziel
Eine modular aufgebaute, möglichst assetarme DayZ-Recycling-Mod. Der erste Entwicklungs- und Release-Schwerpunkt ist die Kompostierung verdorbener und/oder verbrannter Lebensmittel im Vanilla-Ölfass. Das Munitions-Recycling bleibt als klar getrennte spätere Erweiterung vorgesehen. Für den ersten Release sollen Vanilla-Gegenstände genutzt werden; Spielerzustände beeinflussen die Erträge zunächst nicht.

## Aktueller nächster Schritt
- [x] Vanilla-Rezeptdaten gegen den installierten Ziel-Build 1.30.164.289 prüfen: Food-Stages und Maximalmengen, `Lard`, `Bone`, `GardenLime`, Fass und Werkzeuge mit DayZ Tools aus den Vanilla-PBOs ausgelesen.
- [x] Einen trockenen Kompostierungsdurchgang auf einem dedizierten Server im Spiel abschließen; das Produkt wurde in der Fassmitte erzeugt.
- [ ] Im Spiel Wasserfüllung/-verbrauch, Deckelverhalten, sichere und gut erreichbare Ausgabe sowie Abbruchfälle praktisch prüfen. Modifizierte Server separat berücksichtigen.
- [ ] Ertrag, Füllgrenze und Verschleiß anhand weiterer Spielerfahrungen ausbalancieren.
- [ ] Fass-Füllgrenze dokumentieren/prüfen: Das Vanilla-Fass hat ein Cargo-Raster von 10×15 (150 Flächenslots). Bei `MinimumFoodCargoPercent: 95` müssen Lebensmittel mindestens 95 % der nach Abzug der Rezeptzutaten verbleibenden Fläche belegen; an der Mindestgrenze bleiben rechnerisch höchstens 5 % dieser Fläche frei (ungefähr 6–7 Slots). Die Zahl beschreibt Gesamtfläche, keine garantierte zusammenhängende oder tatsächlich frei belegbare Slot-Anordnung; Itemgrößen und Fassinhalt beeinflussen das Ergebnis.

## Custom Random Present?

> **Konzept, nicht implementiert:** Das Present-System ist eine optionale spätere Erweiterung des Kompostiermoduls. Es verändert weder aktuelle Rezepte noch die bestehende Konfiguration oder Scripts.

- [ ] Chance und Umgang mit Teilmengen im Spielkonzept final abstimmen. Vorläufige Formel: Papier trägt 15 %, Regenwürmer 25 % und Federn 60 % bei; jede Zutatengruppe skaliert linear mit vorhandener Menge / benötigter Menge, höchstens bis zur Sollmenge. Vollständige Kombination (1 Papier, 5 Regenwürmer, 20 Federn) ergibt 100 %. Die Anteile sind Balancing-Startwerte und müssen im Spiel geprüft werden.
- [ ] Seltenheits-Auswahl und Loot-Pools festlegen. Vorläufige Gewichte: häufig 80 %, selten 18 %, sehr selten 2 %; je erfolgreichem Present-Wurf höchstens ein zusätzliches Item.
- [ ] Zählen und Verbrauch der Present-Zutaten für DayZ-Stapel und mehrere Cargo-Items technisch prüfen. Bei erfolgreicher Kompostierung werden angebotene Present-Zutaten auch dann verbraucht, wenn der Present-Wurf misslingt; bei Abbruch/Fehler bleibt alles erhalten.
- [ ] Hauptschalter und separate Konfigurationsdateien planen: globale Present-Aktivierung in der Hauptkonfiguration; eigene Present-Einstellungen und Loot-Datei je Vanilla-/Mod-Rezeptmodul. Dateien nur laden, wenn Present-Funktion und zugehöriges Rezeptmodul aktiviert sind.
- [ ] Fehlerbehandlung und Ausgabe verlässlich planen: fehlerhafte optionale Present-Dateien sollen protokolliert werden und das betroffene Present-Modul deaktivieren, ohne das reguläre Kompostieren abzuschalten. Dünger und ein ausgelostes Present müssen sicher ausgegeben werden, bevor Zutaten, Wasser oder Haltbarkeit verbraucht werden.
- [ ] Erst nach Freigabe des Konzepts die Present-Konfiguration und -Ausgabe implementieren; danach Teilmengen, Seltenheitsverteilung, deaktivierte Module, Abbrüche und fehlenden Ausgabeplatz testen.

## Gemeinsames Mod-Grundgerüst
- [x] Modnamen **DayZ Recycling 26** festlegen und eine passende Entwicklungs-/Release-Ordnerstruktur unter `DayZRecycling26/` anlegen; Munitions-Recycling bleibt ein separates späteres Modul.
- [x] Namenskonvention festlegen: `DZR26_` für mod-eigene globale Script-Bezeichner und neue Methoden an Vanilla-Klassen; `DayZRecycling26` bleibt der Präfix für Addon-, PBO- und Ordnernamen.
- [x] Erste Script-, Aktions- und Rezeptstruktur für die Fass-Kompostierung anlegen; weitere Module bleiben davon getrennt.
- [x] Buildskript für DayZ Tools ergänzen und das PBO mit Config und allen vier Enforce-Scripts paketieren.
- [ ] Modulaktivierung und modulbezogene Einstellungen so vorbereiten, dass spätere Module unabhängig ergänzt und aktiviert werden können.
- [x] Kompostierungskonfiguration serverseitig beim Serverstart laden; Änderungen erst nach Serverneustart übernehmen.
- [x] Ungültige Konfigurationen deaktivieren und verständlich im Server-Script-Log melden.
- [x] Aktion, Zutaten, Fasszustand, Verbrauch, Verschleiß und Produktentstehung serverseitig prüfen und ausführen.
- [x] Konfigurationsschema versionieren und mit einer Servervorlage dokumentieren.
- [ ] Keine eigenen Modelle, Texturen oder Sounds voraussetzen, sofern vorhandene Vanilla-Assets für benötigte Item-Klassen genutzt werden können.
- [ ] Unterstützte DayZ-Version und Server-/Client-Anforderungen nach erfolgreichem Spieltest dokumentieren.

## Spätere Erweiterung: Munitions-Recycling

> Diese Aufgaben bleiben als Konzept erhalten, werden aber erst nach einem funktionsfähigen und getesteten ersten Kompostierungsmodul begonnen. Die komplexe Abdeckung der Vanilla-Munitionsklassen und ihrer Stapelgrößen ist aktuell ausdrücklich nicht Teil des ersten Release-Ziels.

### A1. Rezept- und Ertragsregeln
- [ ] Für die spätere Erweiterung geeignete Vanilla-Werkzeuge sowie deren Zustand und Verschleiß festlegen; Erweiterungen durch andere Mods ermöglichen.
- [ ] Festlegen, welche Vanilla-Munitionsklassen verarbeitet werden.
- [ ] Rezepte an konkrete Munitions-Itemklassen binden und zusätzlich Kaliber sowie Munitionsart (z. B. normal, unterschall, Leuchtspur) berücksichtigen.
- [ ] Pulver-Grundertrag je Kaliber festlegen und Ertragsanpassungen je Munitionsart definieren.
- [ ] Für Leuchtspurmunition eine konfigurierbare Chance auf ein zusätzliches Nebenprodukt vorsehen.
- [ ] Pro Rezept eine feste benötigte Patronenmenge festlegen, die mindestens einem vollständigen Vanilla-Stapel der jeweiligen Munitionsklasse entspricht.
- [ ] Pro Durchgang genau diese konfigurierte Menge verbrauchen; bei größeren Mod-Stapeln den Rest unverändert lassen und die Mod-Stapelgrenze nicht als Ertragsgrundlage verwenden.
- [ ] Pro Rezept erlaubte Werkzeugklassen festlegen; das Werkzeug soll Produktauswahl und Ertragsmenge beeinflussen können.
- [ ] Werkzeugauswirkungen je Produkt definieren: z. B. kann eine Metallsäge weniger Pulver und keine Hülsen liefern, während eine Kombizange einen höheren Pulverträg und Hülsen als Nebenprodukt ermöglicht.
- [ ] Pro Rezept Hauptprodukt und optionale Nebenprodukte samt Produktklassen und Mengen festlegen.
- [ ] Ertragsberechnung und Rundung aus Kaliber, Munitionsart und Werkzeug definieren; Mindestmengen und Verhalten bei Teilstapeln festlegen, damit wiederholte Verarbeitung keine Produkte dupliziert.
- [ ] Festlegen, ob beschädigte Munition verarbeitet wird und ob ihr Zustand den Ertrag beeinflusst.
- [ ] Prüfen, welche Vanilla-Itemklassen als Standardprodukte geeignet sind; andere Produktklassen sollen frei konfigurierbar bleiben.

### A2. Konfiguration
- [ ] Für das Munitions-Modul einen eigenen Konfigurationsbereich oder eine eigene JSON-Datei unter der gemeinsamen Recycling-Konfiguration vorsehen.
- [ ] Bei der ersten Ausführung eine Beispielkonfiguration mit Vanilla-Rezepten erzeugen.
- [ ] Einstellbar machen, ob das Munitions-Modul aktiviert ist.
- [ ] Rezepte konfigurierbar machen: eindeutige Munitions-Itemklasse, Kaliber, Munitionsart, benötigte Menge und eine Liste erzeugter Produkte mit Item-Klassenname, Menge und Haupt-/Nebenprodukt-Kennzeichnung.
- [ ] Die konfigurierte Mindestmenge pro Rezept an der Vanilla-Stapelgröße der konkreten Munitionsklasse ausrichten; modifizierte größere Stapel dürfen die benötigte Menge und den Ertrag pro Durchgang nicht automatisch erhöhen.
- [ ] Pulver-Grundertrag pro Kaliber sowie Ertragsmodifikatoren pro Munitionsart konfigurierbar machen.
- [ ] Für Leuchtspurmunition optionale Nebenprodukte samt Produktklasse, Menge und Ertragschance konfigurieren können.
- [ ] Für jedes Produkt die Ertragsberechnung pro Patrone, pro Verarbeitung oder pro Mengenstufe konfigurierbar machen.
- [ ] Pro Rezept mehrere erlaubte Werkzeugklassen mit individuellen Produktausgaben und Ertragswerten oder -faktoren unterstützen; ein Werkzeug darf bestimmte Produkte unterdrücken.
- [ ] Werkzeugverschleiß und Anforderungen an Werkzeugzustand je Werkzeug/Rezept konfigurierbar machen.
- [ ] Produktklassen und Mengen vollständig aus der Konfiguration beziehen, damit Pulver, Hülsen oder andere Mod-Items ohne Scriptänderung als Ergebnisse verwendet werden können.
- [ ] Verarbeitung beschädigter Munition sowie optionale Nebenprodukte je Rezept konfigurierbar machen.
- [ ] Beispiele dokumentieren, wie Pulver und weitere Komponenten als Produkte für Rezepte anderer Munitions-Mods konfiguriert werden.
- [ ] Schematische Konfigurationsbeispiele für konkrete Munitionsklassen mit Werkzeugen, Erträgen und Nebenprodukten bereitstellen.

### A3. Verarbeitung implementieren
- [ ] Kombination als abbrechbare Vanilla-Aktion umsetzen: Werkzeug in der Hand halten und damit den Munitionsstapel im Inventar auswählen.
- [ ] Aktion nur anbieten, wenn Werkzeug, Munitionsklasse, konfigurierte Mindestmenge und Zustand die Rezeptregeln erfüllen.
- [ ] Rezepte zur Laufzeit aus der Serverkonfiguration laden und zentral verwalten, statt Werte in der Aktionslogik fest zu verdrahten.
- [ ] Munition und Werkzeug serverseitig prüfen und verändern; Änderungen erst nach erfolgreichem Abschluss der Aktion durchführen.
- [ ] Bei Aktionsabbruch keinerlei Munition verbrauchen, Werkzeug abnutzen oder Produkte erzeugen.
- [ ] Eingabemenge exakt verbrauchen und sämtliche konfigurierten Produkte unter Berücksichtigung von Munitionsklasse, Kaliber, Munitionsart und verwendetem Werkzeug erzeugen.
- [ ] Zufallsbasierte Nebenprodukte (z. B. bei Leuchtspurmunition) serverseitig und genau einmal pro erfolgreich abgeschlossener Verarbeitung bestimmen, nicht pro Patrone.
- [ ] Produktmengen validieren, Stapelgrenzen berücksichtigen und Erträge ohne Verluste oder Duplikate aufteilen.
- [ ] Alle Haupt- und Nebenprodukte nach erfolgreichem Abschluss auf dem Boden am Spieler ablegen; die Aktion nicht vom verfügbaren Inventarplatz abhängig machen.
- [ ] Sicherstellen, dass ausgegebene Items nicht im Boden verschwinden oder in unzugänglichen Positionen erscheinen.
- [ ] Fehlerfälle wie ungültiges Rezept, zu kleiner Stapel oder ungültiger Werkzeugzustand sauber behandeln.
- [ ] Nebenprodukte und mehrere Ausgabe-Items je Rezept unterstützen; nicht konfigurierte Produkte dürfen nicht implizit erzeugt werden.

### A4. Kompatibilität mit anderen Mods
- [ ] Vanilla-Rezepte als Standard bereitstellen, ohne fremde Mods als Abhängigkeit zu benötigen.
- [ ] Erweiterungspunkte und Konfigurationsschema für zusätzliche Munitions-, Werkzeug- und Produktklassen anbieten.
- [ ] Fremde Klassen nur optional über die Serverkonfiguration integrieren; keine Mod-spezifischen Klassennamen voraussetzen.
- [ ] Sicherstellen, dass erzeugte Produktklassen normale Itemklassen der jeweiligen Mod sein können und dadurch in deren Munitionsherstellungs-Rezepten nutzbar sind.
- [ ] Prüfen, wie Rezept-Erweiterungen aus anderen Mods konfliktarm geladen und überschrieben werden können.
- [ ] Beispielintegration mit modifizierter Munition, einem zusätzlichen Werkzeug und benutzerdefinierten Haupt-/Nebenprodukten testen.

### A5. Tests
- [ ] Alle unterstützten Vanilla-Kaliber und Munitionsklassen im Spiel testen.
- [ ] Mindestmenge, Stapel kleiner als die Rezeptmenge sowie größere modifizierte Stapel testen; pro Durchgang nur die konfigurierte Menge verbrauchen und den Rest erhalten.
- [ ] Unterschiedliche Kaliber und Munitionsarten auf passende Erträge testen, einschließlich geringeren Ertrags bei Unterschall- und zusätzlichem Zufallsnebenprodukt bei Leuchtspurmunition.
- [ ] Verschiedene Werkzeuge auf ihre Produktauswahl und individuellen Erträge testen, einschließlich Metallsäge ohne Hülsen und Kombizange mit Hülsen.
- [ ] Mehrere Produkte, alternative Produktklassen, sichere Bodenausgabe und vollen wie leeren Spielerinventarzustand testen.
- [ ] Aktionsabbruch in verschiedenen Phasen testen und sicherstellen, dass dabei weder Munition noch Werkzeug verändert und keine Produkte ausgegeben werden.
- [ ] Erzeugen, Laden und erneutes Laden der Standard- und Betreiberkonfiguration testen.
- [ ] Konfigurationsänderungen erst nach Serverneustart wirksam werden lassen und prüfen.
- [ ] Fehlerhafte JSON-Datei, unbekannte Item-Klassen, doppelte/widersprüchliche Rezepte und ungültige Ertragswerte testen; Deaktivierung und Logdatei prüfen.
- [ ] Sicherstellen, dass Krankheit, Temperatur, Blut- und Gesundheitszustand des Spielers im ersten Release keinen Einfluss auf Erträge haben; spätere Modifikatoren bleiben eine optionale Erweiterung.
- [ ] Geänderte Serverwerte im Mehrspielermodus prüfen und sicherstellen, dass Clients keine Erträge vorgeben können.
- [ ] Im Mehrspielermodus prüfen, dass Verbrauch und Ertrag serverseitig genau einmal erfolgen.
- [ ] Start-, Script- und Server-Logs auf Fehler und Konflikte prüfen.

## Hauptmodul – zuerst umsetzen: Kompostierung im Ölfass

### B1. Rezept- und Ablaufregeln
- [x] Vanilla-Allowlist und Fass-, Werkzeug-, Garden-Lime- und Zutatenwerte anhand der installierten PBOs von Build 1.30.164.289 prüfen; siehe die beiden Vanilla-Referenzdateien.
- [x] Zulassung auf Lebensmittelklassen mit Rotten-/Burned-Food-Stage im tatsächlichen Zustand `ROTTEN` oder `BURNED` begrenzen; Cannabis, Kadaver und alle sonstigen Items ausschließen. Unerlaubte Items im Fass müssen die Verarbeitung blockieren.
- [x] Rezeptzulassung festlegen: Pflichtzutaten müssen vorhanden sein und nach Abzug der Rezeptzutaten sowie vorhandenen Knochen mindestens 95 % des für Lebensmittel verfügbaren Fass-Cargos mit zulässigen `ROTTEN`-/`BURNED`-Lebensmitteln füllen; sonst Aktion ablehnen. Die belegte Fläche beeinflusst den Ertrag nicht. Benchmark bei erfüllter Schwelle, 100 % Food-Quantity, 10 Knochen, gültigem Lard und `1x Guts` oder `2x SmallGuts`: mit Wasser voller `GardenLime`-Beutel (5000 g), ohne Wasser 25 % Ertragsabzug (3750 g).
- [x] Rezeptmenge für die festen Guts-Zutaten festlegen: entweder `1x Guts` oder `2x SmallGuts`.
- [x] Für `Guts` und `SmallGuts` ausschließlich die Item-Anzahl prüfen; Quantity weder validieren noch in den Ertrag einrechnen.
- [x] Verbrauch pro erfolgreichem Durchgang festlegen: alle zulässigen Lebensmittel, feste Zutaten und vorhandene Knochen verbrauchen. Wasser ist optional; bei Wassernutzung mindestens 25 % Fasskapazität voraussetzen und genau 25 % der Fasskapazität verbrauchen.
- [x] `Lard` als Vanilla-Fettzutat festlegen; das installierte Maximum ist 200, die Mindestmenge von 25 % entspricht 50 Quantity und beeinflusst den Ertrag nicht.
- [x] Food-Quantity-Faktor festlegen: Summe aktueller Quantities aller zulässigen Lebensmittel geteilt durch die Summe ihrer jeweiligen Maximal-Quantities. Den Faktor nach Wasserbasis und Knochenabzug anwenden; Cargo-Fläche bleibt reine Zulassungsbedingung.
- [x] Garden-Lime-Ertrag auf ganze Gramm aufrunden und auf maximal 5000 g begrenzen.
- [x] Knochen als optionale Zutat festlegen: voller 10er-Stapel ohne Abzug; 1 Prozentpunkt Abzug je fehlendem Knochen, also insgesamt 10 % Abzug bei 0 Knochen.
- [x] Vanilla-Klasse `Bone` und Maximum von 10 Stück je Item gegen den installierten Build verifizieren.
- [x] `GardenLime` als Endprodukt der Kompostierung festlegen.
- [x] `FieldShovel` (Field Shovel) und `Shovel` (Shovel) als zulässige Vanilla-Werkzeuge unterstützen; andere Werkzeuge nicht voraussetzen.
- [x] Verschleiß pro erfolgreichem Durchgang festlegen: trocken `Shovel` 15 HP, `FieldShovel` 20 HP, Fass 25 HP; mit Wassernutzung jeweils 50 % weniger (7,5 / 10 / 12,5 HP).
- [x] Offenen Ölfassdeckel als Voraussetzung für den Start festlegen; Abbruch verändert weder Zutaten noch Wasser oder Haltbarkeit.
- [x] Vorläufige Aktionsdauer festlegen: trocken 150 Sekunden, mit Wasser 75 Sekunden; im Spiel testen und bei Bedarf balancieren.
- [x] Ausgabe festlegen: bevorzugt sicher auf dem Boden platzieren, ersatzweise ins Spielerinventar; wenn beides nicht möglich ist, ohne Verbrauch abbrechen und dem Spieler einen Hinweis anzeigen.

### B2. Fass, Werkzeuge und Konfiguration
- [ ] Ölfass als Behälter für die Zutaten verwenden; prüfen, ob Vanilla-Inventarplätze und Fasszustände die erforderlichen Inhalte zuverlässig abbilden.
- [ ] `FieldShovel` oder `Shovel` als notwendiges, in der Hand gehaltenes Werkzeug verlangen; beide Vanilla-Klassen sind im installierten Build bestätigt.
- [ ] Aktion erst anbieten, wenn Deckel offen ist, erforderliche Zutaten im Fass liegen und die Schaufel verwendet werden kann.
- [ ] Fassinhalt strikt validieren: nur zulässige verdorbene/verbrannte Lebensmittel und festgelegte Rezeptzutaten erlauben; jedes andere Item blockiert die Aktion. Pflichtzutaten und mindestens 95 % Food-Cargo-Füllung verlangen; die Cargo-Fläche nicht als Ertragsfaktor verwenden. `Lard`-Quantity >=25 % verlangen. Bei Erfolg alle zulässigen Cargo-Items verbrauchen; Wasser nur bei einem nassen Durchgang verbrauchen.
- [ ] Kompostierungsmodul unabhängig vom Munitions-Modul ein-/ausschaltbar machen.
- [ ] Lebensmittelklassen, Fett-/Guts-Mengen, Knochenabzug, optionale Wassernutzung und -verbrauch, Aktionsdauer, Garden-Lime-Ertrag und Verschleiß serverseitig konfigurierbar machen.
- [ ] Zusätzliche Lebensmittel-, Werkzeug- und Dünger-Itemklassen aus anderen Mods über Konfiguration erlauben, ohne Mod-Abhängigkeiten vorauszusetzen.
- [ ] Modulkonfiguration mit gemeinsamer Konfigurationsvalidierung und Serverstart-Laden integrieren.

### B3. Verarbeitung implementieren
- [ ] Eine passende abbrechbare Vanilla-Aktion für die Verarbeitung des Fass-Inhalts umsetzen.
- [ ] Fasszustand, Deckel, Zutaten, Wasser, Knochen, Schaufelzustand und Ausgabemenge serverseitig unmittelbar vor Abschluss erneut prüfen.
- [ ] Zutaten und Ressourcen erst bei erfolgreichem Abschluss verbrauchen; bei Abbruch keine Lebensmittel, kein Fett, kein Guts, keine Knochen, kein Wasser und keine Haltbarkeit verändern.
- [ ] Ertrag in festgelegter Reihenfolge berechnen: Wasserbasis (5000 g nass, 3750 g trocken), dann Knochenabzug (1 Prozentpunkt je fehlendem Knochen; 10 % bei 0), danach Food-Quantity-Faktor (Summe der aktuellen Food-Quantities geteilt durch die Summe ihrer Maximal-Quantities) auf die reduzierte Basis anwenden. Ergebnis auf ganze Gramm aufrunden und bei 5000 g begrenzen. Cargo-Fläche und `Lard`-Quantity oberhalb der Mindestanforderung verändern den Ertrag nicht.
- [ ] Erfolgreichen Durchgang atomar abwickeln: keine Zutaten verbrauchen, wenn das Ergebnis nicht sicher erzeugt/platziert werden kann.
- [ ] Werkzeug- und Fassverschleiß nur bei erfolgreicher Verarbeitung anwenden.
- [ ] Nach jedem erfolgreichen Durchgang genau einmal Verschleiß auf die verwendete Schaufel und das Ölfass anwenden; abgebrochene Durchgänge verursachen keinerlei Verschleiß.
- [ ] Ausgabe nach der festgelegten Reihenfolge sicher erzeugen: zuerst Boden, dann Spielerinventar. Wenn beides unmöglich ist, Spieler benachrichtigen und ohne Verbrauch oder Verschleiß abbrechen.

### B4. Tests
- [ ] Verdorbene und verbrannte Lebensmittel als gültige Eingaben sowie frische, rohe, lediglich gekochte/getrocknete und nur beschädigte Lebensmittel als ungültige Eingaben testen.
- [ ] Benchmark- und Zulassungstest: Unter 95 % Food-Cargo-Füllung darf die Aktion nicht starten; Cargo-Flächenwerte oberhalb der Schwelle dürfen bei gleicher Food-Quantity den Ertrag nicht verändern. Bei erfüllter Schwelle, allen Lebensmitteln bei 100 % Quantity, mindestens 25 % Lard-Quantity, 10 Knochen und `1x Guts` bzw. `2x SmallGuts` muss der nasse Benchmark einen vollen Garden-Lime-Beutel ergeben; trocken 25 % weniger.
- [ ] Gemischte Food-Maximalmengen mit dem festgelegten Aggregationsfaktor testen (z. B. 650 aktuelle von 900 maximalen Einheiten = 0,7222); Bruchteile aufrunden (z. B. 337,5 g auf 338 g) und jede Ausgabe auf maximal 5000 g begrenzen.
- [ ] Trockenen Durchgang ohne Wasser sowie nasse Durchgänge unter, genau auf und über der Mindestmenge testen; trocken kein Wasser verbrauchen und den Ertrag um 25 % senken, nass mindestens 25 % der Fasskapazität voraussetzen, pro Erfolg genau 25 % verbrauchen und den Wasserabzug entfallen lassen.
- [ ] `Lard`-Quantity knapp unter, genau auf und über 25 % testen; unter der Schwelle ablehnen, ab der Schwelle zulassen. Höhere Quantity darf den Ertrag nicht erhöhen.
- [ ] Für `Guts` und `SmallGuts` sicherstellen, dass unterschiedliche oder teilweise Quantity-Werte die Zulassung und den Ertrag nicht beeinflussen; die erforderliche Item-Anzahl bleibt maßgeblich.
- [ ] Knochenabzug und Reihenfolge testen: voller 10er-Stapel 0 %, 9 Knochen 1 %, 1 Knochen 9 %, 0 Knochen 10 %; Abzug auf die Wasserbasis anwenden, danach Food-Quantity-Faktor.
- [ ] Aktionsdauer testen: trocken 150 Sekunden, mit Wasser 75 Sekunden.
- [ ] Beide zulässigen Schaufelklassen, offenen/geschlossenen Deckel, Fassfüllstand, Werkzeug-/Fasszustand und Aktionsabbruch testen.
- [ ] Trockenen Verschleiß (Shovel 15 HP, FieldShovel 20 HP, Fass 25 HP) sowie 50 % reduzierten Verschleiß bei Wassernutzung prüfen; ein Abbruch darf weder Werkzeug noch Fass beschädigen.
- [ ] Prüfen, dass ein Abbruch keinerlei Zutaten, Wasser, Knochen, Schaufel- oder Fasszustand verändert.
- [ ] Sichere Bodenausgabe als bevorzugten Weg, Inventar-Fallback, beide Ausgabewege blockiert (Hinweis und Abbruch ohne Verbrauch), Stapelgrenzen und sichere Platzierung testen.
- [ ] Multiplayer-Verarbeitung auf Serverautorität, genau einmaligen Verbrauch und genau einmalige Dünger-Erzeugung testen.
- [ ] Kompostierungsmodul unabhängig vom Munitions-Modul aktivieren/deaktivieren und Erweiterungen aus Mods testen.

## Paketieren, Dokumentieren und Veröffentlichen
- [x] Mod-Ordner und PBO-Struktur für gemeinsame Scripts und getrennte Module anlegen.
- [x] `config.cpp` mit Mod-Metadaten und Script-Modul-Registrierung erstellen.
- [x] Script-Pfade für `3_Game`, `4_World` und `5_Mission` einrichten.
- [x] Kompostierungs-Konfiguration, Parameter, Beispielrezepte und Installationsorte für Serverbetreiber dokumentieren.
- [ ] Das Munitionsmodul erst bei Umsetzung separat dokumentieren; Erweiterungspunkte für spätere Module festhalten.
- [ ] Versionsnummer und Changelog pflegen.
- [x] PBO erstellen und Inhalt mit DayZ Tools kontrollieren.
- [x] PBO auf einem isolierten DayZ-Server 1.30.164.289 laden, Game-/World-/Mission-Scripts kompilieren und Erzeugung der Standardkonfiguration prüfen.
- [ ] Client mit dem Testserver verbinden und die Fass-Aktion sowie Rezept-, Wasser-, Abbruch- und Ausgabewege im Spiel testen.
- [ ] Server- und Client-Installation sowie Lade-Reihenfolge dokumentieren.


"Scrap metal (lowpoly)" (https://skfb.ly/ovXPw) by Zuckergelee is licensed under Creative Commons Attribution (http://creativecommons.org/licenses/by/4.0/).