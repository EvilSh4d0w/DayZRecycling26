# Vanilla-Komposter: Werkzeuge, Fass und Zutaten

**Stand der Recherche:** 5. November 2026  
**Lokaler DayZ-Build:** 1.30.164.289 (`ProductVersion 1.30.164289.70`)  
**Modul:** DayZ Recycling 26 – Kompostierung im Fass

## Versionshinweis

Die hier aufgeführten Klassen und Werte wurden am **5. November 2026** aus den installierten Vanilla-PBOs des Builds 1.30.164.289 ausgelesen. `gear_containers.pbo`, `gear_food.pbo`, `gear_consumables.pbo` und `gear_tools.pbo` wurden mit DayZ Tools `BankRev` entpackt; ihre `config.bin`-Dateien wurden mit `CfgConvert` in lesbares Config-Format konvertiert. Die Fass- und Deckel-Logik wurde zusätzlich in `scripts.pbo` geprüft. Modifizierte Server können andere Werte oder zusätzliches Verhalten haben.

`itemSize` und `itemsCargoSize` sind Inventar-Rastermaße in Zellen, nicht die Anzahl der Items. Die Vanilla-Werte sagen nicht automatisch, wie die Mod Zutaten verbrauchen oder wie viel Verschleiß pro Durchgang verursacht.

## Verarbeitungsbehälter

| Eigenschaft | Vanilla-Wert | Bedeutung fürs Rezept |
|---|---:|---|
| Basisklasse | `Barrel_ColorBase` | Gemeinsame Container-Klasse der farbigen Fässer |
| Farbvarianten | `Barrel_Green`, `Barrel_Blue`, `Barrel_Red`, `Barrel_Yellow` | Erben die hier aufgeführten gemeinsamen Werte |
| Inventargröße des Fasses | `itemSize[]={10,15}` | Das Fass selbst belegt im Spielerinventar 10×15 Zellen |
| Cargo-Größe | `itemsCargoSize[]={10,15}` | Das Fass-Cargo hat ein Raster von 10×15 = 150 Zellen |
| Flüssigkeitseinheit | `stackedUnit="ml"` | Fassmenge wird als Milliliter geführt |
| Flüssigkeitsstartwert | `varQuantityInit=0` | Das Fass startet ohne Inhalt |
| Flüssigkeitsmaximum | `varQuantityMax=200000` | Volles Fass: 200.000 ml = 200 Liter |
| Config-Gewicht | `weight=10000` | Vanilla-Konfigurationswert; Gewichtsanzeige kann zustandsabhängig sein |
| Gesundheit | `hitpoints=1300` | Referenz für den Fasszustand; ist kein Verschleißwert der Mod |
| Deckel | `Barrel_ColorBase` verwendet `OpenableBehaviour`; `IsOpen()` liefert den Deckelstatus | Das Vanilla-Script lässt Cargo-Einlagerung und -Entnahme nur bei offenem Fass zu |
| Cargo-Flag | `openable=0` im Cargo-Konfigurationsblock | Kein Ersatz für die separate Deckelprüfung; die tatsächliche Container-Logik liegt im Script |

**Wichtig für „Fass voll“:** Flüssigkeitskapazität und Cargo-Raster sind getrennte Größen in der Konfiguration. Ob Wasserfüllstand und Cargo gleichzeitig wie geplant nutzbar sind, muss im Spiel getestet werden. Ein vollständig belegtes Cargo enthält auch Fett, Guts/SmallGuts und Knochen; diese Zutaten beanspruchen Platz und dürfen bei der Berechnung des verfügbaren Lebensmittelraums nicht doppelt gezählt werden.

## Werkzeuge

Beide Werkzeuge sind für den Kompostierdurchgang vorgesehen und werden vom Spieler in der Hand gehalten. Die aufgeführten Vanilla-`inventorySlot`-Werte beschreiben die vorgesehenen Ausrüstungsplätze; sie verhindern nicht grundsätzlich, ein Item in die Hände zu nehmen.

| Item-Klasse | Anzeigename | Inventargröße | Config-Gewicht | Gesundheit | Vanilla-Ausrüstungsplätze |
|---|---|---:|---:|---:|---|
| `FieldShovel` | Field Shovel | 2×5 Zellen | 1800 | 200 HP | `Backpack_1` |
| `Shovel` | Shovel | 2×8 Zellen | 3000 | 200 HP | `Shoulder`, `Melee` |

Verschleißregel des MVP pro erfolgreichem Durchgang: trocken `Shovel` 15 HP, `FieldShovel` 20 HP und Fass 25 HP; bei Wassernutzung jeweils 50 % weniger (`Shovel` 7,5 HP, `FieldShovel` 10 HP, Fass 12,5 HP). Bei einem Abbruch gibt es keinen Verschleiß. Mindestzustände vor dem Start sind noch festzulegen.

## Erforderliche und optionale Zutaten

| Rolle | Item-Klasse | Vanilla-Menge | Inventargröße | Config-Gewicht | Datenhinweis |
|---|---|---:|---:|---:|---|
| Fett | `Lard` | `varQuantityInit=200`, max. 200; mindestens 50 Quantity = 25 % | 2×2 Zellen | `weight=0` | Vanilla-Klasse und Quantity bestätigt; MVP-Regel verlangt mindestens 25 %, darüber kein Ertragseinfluss. `Lard` besitzt selbst Rotten- und Burned-Stages; bei der Umsetzung als Rezeptzutat gesondert vom Lebensmittel-Allowlist-Check behandeln. |
| Guts | `Guts` | `varQuantityInit=500`, max. 500 | 3×2 Zellen | 100 | Vanilla-Datenreferenz; Rezept prüft nur die Item-Anzahl, Quantity wird ignoriert. |
| Small Guts | `SmallGuts` | `varQuantityInit=200`, max. 200 je Item | 2×1 Zellen je Item | 100 | Vanilla-Datenreferenz je Item; Rezept prüft nur die Item-Anzahl, Quantity wird ignoriert. |
| Knochen | `Bone` | `varQuantityInit=10`, max. 10 Stück je Item | 2×2 Zellen je Bone-Item | 200 | Vanilla-Klasse und Mengenmaximum bestätigt. |
| Wasser | Fass-Flüssigkeitsmenge | max. 200.000 ml | Kein separates Cargo-Item, wenn direkt ins Fass gefüllt | – | Vanilla-Maximum bestätigt. Die MVP-Regel (optional, 50.000 ml Mindestmenge und Verbrauch je nassem Durchgang) ist eine Mod-Regel und muss im Spiel getestet werden. |

Die Mengen- und Größenangaben beschreiben Vanilla-Itemdaten, keine Verbrauchsregel des geplanten Rezepts. Bei trockenem Durchgang wird kein Wasser verbraucht; bei Wassernutzung gilt der feste Verbrauch von 25 % der Kapazität.

## Produkt und Platzbedarf

| Item-Klasse | Vanilla-Menge | Inventargröße | Bedeutung |
|---|---:|---:|---|
| `GardenLime` | `varQuantityInit=5000`, max. 5000 g | 3×5 Zellen | Vanilla-Klasse und Mengenobergrenze bestätigt |

Ein Fass-Cargo, das für den Benchmark vollständig mit Zutaten belegt ist, hat keinen freien Rasterplatz für die Ausgabe. MVP-Ausgaberegel: Produkt bevorzugt sicher auf dem Boden platzieren, bei unsicherer/nicht möglicher Bodenausgabe ins Spielerinventar legen. Ist auch dort kein Platz, die Aktion mit Spielerhinweis abbrechen, ohne Zutaten oder Wasser zu verbrauchen oder Verschleiß anzuwenden.

## Rasterbedarf der Rezeptzutaten

Aus den Vanilla-Itemgrößen ergibt sich folgender Cargo-Platzbedarf für die fest geplanten nicht-organischen Zutaten:

- Variante mit `Guts`: `Lard` 4 Zellen + `Guts` 6 + Bone-Item 4 = **14 Zellen**.
- Variante mit `SmallGuts`: `Lard` 4 Zellen + 2×`SmallGuts` je 2 + Bone-Item 4 = **12 Zellen**.
- Schaufel wird in der Hand gehalten und beansprucht während der Aktion keinen Fass-Cargo-Platz.
- Wasser belegt als Fass-Flüssigkeit laut Config kein Cargo-Raster-Item.

Diese Rechnung nimmt jeweils ein Item `Bone` mit zehn gestapelten Knochen an. Sie berücksichtigt weder die Zellgrößen der organischen Lebensmittel noch mögliche Spielregeln, die Cargo-Zugriff bei geschlossenem Deckel verhindern.

## Abgrenzung

Diese Datei ist die technische Referenz für Vanilla-Werkzeug-, Fass-, Zutaten- und Produktdaten. Rezeptregeln und Ertragsberechnung sind zentral in der [Projektdokumentation](./PROJEKTDOKUMENTATION.md) festgehalten: Wasserbasis, danach Knochenabzug, danach der Faktor aus aktueller Food-Quantity geteilt durch deren jeweilige Maximal-Quantities; das Ergebnis wird auf ganze Gramm aufgerundet und auf 5000 g begrenzt. Ob Flüssigkeit und die geforderte Cargo-Belegung im Spiel gleichzeitig wie geplant nutzbar sind, bleibt eine offene technische Prüfung.

## Offene Prüfungen vor der Implementierung

- Im Spiel prüfen, ob Fass-Flüssigkeitsmenge und Cargo wie vorgesehen gleichzeitig nutzbar sind und ob alle Farbvarianten identisch funktionieren.
- Den festgelegten Verbrauch von 25 % Fasskapazität bei Wassernutzung praktisch testen; die Konfiguration belegt nur das Maximum, nicht die Mod-Verbrauchsregel.
- Cargo-Belegung mit Rezeptzutaten und Lebensmitteln sowie die geplante 95-%-Zulassungsschwelle praktisch prüfen.
- Bodenplatzierung, Inventar-Fallback und Abbruch ohne Verbrauch bei unmöglicher Ausgabe im Ziel-Build testen.
- Verhalten bei bereits beschädigter Schaufel oder beschädigtem Fass entscheiden und die HP-Abzüge im Ziel-Build testen.
- Prüfen, wie sich andere Server-Mods verhalten, falls sie Vanilla-Klassen oder Itemwerte überschreiben.

## Quellen und Prüfmethode

- Installierter Vanilla-Build `1.30.164.289`, Produktversion `1.30.164289.70`.
- Vanilla-PBOs `gear_containers.pbo`, `gear_food.pbo`, `gear_consumables.pbo` und `gear_tools.pbo`; jeweils die enthaltene `config.bin`.
- `scripts.pbo` für Deckelstatus sowie Cargo-Einlagerungs- und -Entnahmeregeln von `Barrel_ColorBase`.
- DayZ Tools `BankRev` und `CfgConvert` zum Extrahieren und Konvertieren. Öffentliche Community-Dumps sind nicht die maßgebliche Quelle für die build-geprüften Werte.
