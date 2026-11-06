# Vanilla-Food-Stage-Daten für Verderb und Verbrennung

**Stand der Recherche:** 5. November 2026  
**Lokaler DayZ-Build:** 1.30.164.289 (`ProductVersion 1.30.164289.70`)  
**Verwendungszweck:** Referenz für das geplante Kompostierungsmodul im Ölfass

## Wichtiger Versionshinweis

Die Klassen, Maximalmengen und Food-Stages dieser Referenz wurden am **5. November 2026** direkt aus der installierten Vanilla-Konfiguration des Builds 1.30.164.289 ausgelesen. Dazu wurden `gear_food.pbo` mit DayZ Tools `BankRev` entpackt und `config.bin` mit `CfgConvert` in lesbares Config-Format konvertiert. Der vollständige Installations-Build wurde zusätzlich über die Produktversion von `DayZ_x64.exe` identifiziert.

Das bestätigt die installierte Vanilla-Version, nicht abweichende Serverkonfigurationen oder Änderungen durch andere Mods. Die Tabellenwerte sind daher eine build-genaue Vanilla-Grundlage; ein modifizierter Zielserver muss separat geprüft werden.

Die Liste umfasst Lebensmittelklassen mit einer eigenen `FoodStages.Rotten`-Definition sowie ganze Tierkadaver als gesonderte Sonderfälle. Eine weitere Tabelle führt die Klassen auf, die zusätzlich eine `FoodStages.Burned`-Definition besitzen.

Diese Referenz ist eine Datensammlung, keine vollständige Rezeptfreigabe. Für die Kompostierung sind ausschließlich Lebensmittelklassen zulässig, die eine Rotten- und/oder Burned-Stufe besitzen und sich aktuell tatsächlich in einer dieser Stufen befinden. Sonderfälle wie Cannabis und ganze Tierkadaver sind nicht zugelassen; jedes sonstige Item außer den ausdrücklich festgelegten Rezeptzutaten im Fass verhindert die Verarbeitung. Maßgeblich sind die Rezeptregeln in der [Projektdokumentation](./PROJEKTDOKUMENTATION.md).

## Was die Tabellenwerte bedeuten

`nutrition_properties[]` ist eine Vanilla-Eigenschaft für den Lebensmittelzustand, nicht eine Dünger- oder Gartenlime-Formel. Die ersten fünf Einträge bedeuten laut Vanilla-Script:

1. **Fülle** (`fullnessIndex`)
2. **Energie** (`energy`)
3. **Wasser** (`waterContent`)
4. **Nährstoffindex** (`nutritionalIndex`)
5. **Toxizität** (`toxicity`)

Die folgenden Werte der Vanilla-Arrays können Krankheits-/Agenteninformationen enthalten und sind nicht als Dünger-Ertrag gedacht. `Menge max.` ist `varQuantityMax` des Items (die Vanilla-Itemmenge; bei den meisten Klassen in Gramm skaliert). Sie ist weder eine Empfehlung für die Menge pro Fassdurchlauf noch gleichbedeutend mit der Menge, die bei einem konkreten Item noch vorhanden ist. Rezeptregeln, Ertragsreihenfolge und Rundung sowie die 95-%-Fassfüllung als reine Aktionsvoraussetzung (nicht als Ertragsfaktor) sind in der [Projektdokumentation](./PROJEKTDOKUMENTATION.md) festgehalten; Fass-, Zutaten- und Produktdaten stehen in der [Komposter-Referenz](./VANILLA_KOMPOSTER_WERKZEUGE_UND_ZUTATEN.md).

## Verdorbene Früchte, Beeren und Gemüse

| Item-Klasse | Menge max. | Fülle | Energie | Wasser | Nährstoffindex | Toxizität |
|---|---:|---:|---:|---:|---:|---:|
| `Apple` | 125 | 10 | 75 | 16 | 1 | 0 |
| `Plum` | 75 | 10 | 75 | 21 | 1 | 0 |
| `Pear` | 150 | 10 | 50 | 11 | 1 | 0 |
| `Banana` | 100 | 10 | 100 | 8 | 1 | 0 |
| `Orange` | 110 | 10 | 50 | 28 | 1 | 0 |
| `Tomato` | 100 | 10 | 25 | 20 | 1 | 0 |
| `GreenBellPepper` | 150 | 10 | 50 | 13 | 1 | 0 |
| `Zucchini` | 200 | 10 | 25 | 10 | 1 | 0 |
| `Pumpkin` | 2300 | 2 | 15 | 8 | 1 | 0 |
| `SlicedPumpkin` | 250 | 10 | 50 | 8 | 1 | 0 |
| `Potato` | 200 | 10 | 50 | 5 | 1 | 0 |
| `Kiwi` | 75 | 10 | 75 | 19 | 1 | 0 |
| `SambucusBerry` | 50 | 2 | 37.5 | 24 | 1 | 0 |
| `CaninaBerry` | 50 | 2 | 37.5 | 40 | 1 | 0 |

## Verdorbenes Fleisch

| Item-Klasse | Menge max. | Fülle | Energie | Wasser | Nährstoffindex | Toxizität |
|---|---:|---:|---:|---:|---:|---:|
| `HumanSteakMeat` | 150 | 10 | 25 | 16 | 1 | 0 |
| `GoatSteakMeat` | 150 | 10 | 25 | 16 | 1 | 0 |
| `MouflonSteakMeat` | 230 | 4 | 250 | 16 | 35 | 1 |
| `BoarSteakMeat` | 250 | 10 | 25 | 16 | 1 | 0 |
| `PigSteakMeat` | 250 | 10 | 25 | 16 | 1 | 0 |
| `DeerSteakMeat` | 250 | 10 | 25 | 16 | 1 | 0 |
| `ReindeerSteakMeat` | 250 | 10 | 25 | 16 | 1 | 0 |
| `WolfSteakMeat` | 150 | 10 | 25 | 16 | 1 | 0 |
| `BearSteakMeat` | 500 | 10 | 25 | 16 | 1 | 0 |
| `CowSteakMeat` | 500 | 10 | 25 | 16 | 1 | 0 |
| `SheepSteakMeat` | 150 | 10 | 25 | 16 | 1 | 0 |
| `FoxSteakMeat` | 130 | 10 | 25 | 16 | 1 | 0 |
| `ChickenBreastMeat` | 125 | 10 | 25 | 16 | 1 | 0 |
| `RabbitLegMeat` | 250 | 10 | 15 | 10 | 1 | 0 |
| `Lard` | 200 | 10 | 50 | 20 | 1 | 0 |

## Verdorbener Fisch und Meeresfrüchte

| Item-Klasse | Menge max. | Fülle | Energie | Wasser | Nährstoffindex | Toxizität |
|---|---:|---:|---:|---:|---:|---:|
| `CarpFilletMeat` | 500 | 10 | 15 | 16 | 1 | 0 |
| `CatfishFilletMeat` | 500 | 10 | 15 | 16 | 1 | 0 |
| `MackerelFilletMeat` | 500 | 10 | 10 | 16 | 1 | 0 |
| `WalleyePollockFilletMeat` | 500 | 10 | 10 | 16 | 1 | 0 |
| `SteelheadTroutFilletMeat` | 500 | 10 | 15 | 16 | 1 | 0 |
| `RedCaviar` | 200 | 2 | 37.5 | 8 | 1 | 0 |
| `Bitterlings` | 500 | 10 | 5 | 8 | 1 | 0 |
| `Shrimp` | 149 | 10 | 20 | 30 | 1 | 0 |
| `Carp` | 1000 | 10 | 25 | 25 | 1 | 0 |
| `Catfish` | 1000 | 10 | 25 | 25 | 1 | 0 |
| `Sardines` | 400 | 10 | 10 | 8 | 1 | 0 |
| `Mackerel` | 1000 | 10 | 25 | 25 | 1 | 0 |
| `WalleyePollock` | 1000 | 10 | 25 | 25 | 1 | 0 |
| `SteelheadTrout` | 1000 | 10 | 25 | 25 | 1 | 0 |

## Verdorbene Pilze

| Item-Klasse | Menge max. | Fülle | Energie | Wasser | Nährstoffindex | Toxizität |
|---|---:|---:|---:|---:|---:|---:|
| `AgaricusMushroom` | 150 | 2 | 90 | 40 | 1 | 0 |
| `AmanitaMushroom` | 150 | 2 | 90 | 40 | 1 | 0 |
| `MacrolepiotaMushroom` | 150 | 2 | 90 | 40 | 1 | 0 |
| `LactariusMushroom` | 150 | 2 | 90 | 40 | 1 | 0 |
| `PsilocybeMushroom` | 50 | 2 | 90 | 24 | 1 | 0 |
| `AuriculariaMushroom` | 150 | 2 | 90 | 40 | 1 | 0 |
| `BoletusMushroom` | 150 | 2 | 90 | 40 | 1 | 0 |
| `PleurotusMushroom` | 150 | 2 | 90 | 40 | 1 | 0 |
| `CraterellusMushroom` | 150 | 2 | 90 | 78 | 1 | 0 |

## Verbrannte Lebensmittel

Die folgenden Klassen besitzen in der installierten Vanilla-Konfiguration neben einer Rotten-Stufe auch eine eigene Burned-Stufe. Werte sind wieder in der Reihenfolge `[Fülle, Energie, Wasser, Nährstoffindex, Toxizität]`. Für Klassen ohne Burned-Stufe darf ein verbrannter Zustand nicht allein aus einer Rotten-Definition abgeleitet werden.

| Item-Klasse | Burned-Werte |
|---|---|
| `Apple` | `[5, 100, 0, 1, 0]` |
| `Plum` | `[5, 125, 0, 1, 0]` |
| `Pear` | `[5, 75, 0, 1, 0]` |
| `Tomato` | `[5, 50, 0, 1, 0]` |
| `GreenBellPepper` | `[5, 100, 0, 1, 0]` |
| `Zucchini` | `[5, 125, 0, 1, 0]` |
| `SlicedPumpkin` | `[5, 75, 0, 1, 0]` |
| `Potato` | `[5, 75, 0, 1, 0]` |
| `SambucusBerry` | `[2, 37.5, 0, 1, 0]` |
| `CaninaBerry` | `[2, 37.5, 0, 1, 0]` |
| `HumanSteakMeat` | `[7, 50, 0, 1, 0]` |
| `GoatSteakMeat` | `[5, 50, 0, 1, 0]` |
| `MouflonSteakMeat` | `[4, 250, 0, 50, 1]` |
| `BoarSteakMeat` | `[5, 50, 0, 1, 0]` |
| `PigSteakMeat` | `[5, 50, 0, 1, 0]` |
| `DeerSteakMeat` | `[5, 50, 0, 1, 0]` |
| `ReindeerSteakMeat` | `[5, 50, 0, 1, 0]` |
| `WolfSteakMeat` | `[5, 50, 0, 1, 0]` |
| `BearSteakMeat` | `[5, 50, 0, 1, 0]` |
| `CowSteakMeat` | `[5, 50, 0, 1, 0]` |
| `SheepSteakMeat` | `[5, 50, 0, 1, 0]` |
| `FoxSteakMeat` | `[5, 50, 0, 1, 0]` |
| `ChickenBreastMeat` | `[5, 50, 0, 1, 0]` |
| `RabbitLegMeat` | `[5, 30, 0, 1, 0]` |
| `CarpFilletMeat` | `[5, 30, 0, 1, 0]` |
| `CatfishFilletMeat` | `[5, 30, 0, 1, 0]` |
| `MackerelFilletMeat` | `[5, 30, 0, 1, 0]` |
| `WalleyePollockFilletMeat` | `[5, 30, 0, 1, 0]` |
| `SteelheadTroutFilletMeat` | `[5, 40, 0, 1, 0]` |
| `Lard` | `[7, 100, 0, 1, 0]` |
| `Bitterlings` | `[5, 10, 0, 1, 0]` |
| `Shrimp` | `[5, 35, 0, 1, 0]` |
| `Sardines` | `[5, 20, 0, 1, 0]` |
| `AgaricusMushroom` | `[2, 90, 0, 1, 0]` |
| `AmanitaMushroom` | `[2, 90, 0, 1, 0]` |
| `MacrolepiotaMushroom` | `[2, 90, 0, 1, 0]` |
| `LactariusMushroom` | `[2, 90, 0, 1, 0]` |
| `PsilocybeMushroom` | `[2, 90, 0, 1, 0]` |
| `AuriculariaMushroom` | `[2, 90, 0, 1, 0]` |
| `BoletusMushroom` | `[2, 90, 0, 1, 0]` |
| `PleurotusMushroom` | `[2, 90, 0, 1, 0]` |
| `CraterellusMushroom` | `[2, 90, 0, 1, 0]` |
| `Cannabis` (Sonderfall, nicht fürs Rezept zugelassen) | `[1, 20, 40, 10, 1]` |

`Banana`, `Orange`, `Pumpkin`, `Kiwi`, `RedCaviar`, die ganzen Fischklassen außer `Sardines` sowie die ganzen Tierkadaver haben in der installierten Vanilla-Konfiguration keine eigene Burned-Stufe in ihren `FoodStages`. Sie können daher nicht als `BURNED`-Eingabe zugelassen werden, solange eine Zielversion oder ein Mod dafür keine passende Food-Stage-Definition bereitstellt.

## Sonderfälle und Abgrenzung für das Rezept

Diese Items besitzen ebenfalls eine Rotten-Stufe in der installierten Konfiguration, sind aber nicht ohne ausdrückliche Rezeptentscheidung als gewöhnliche Lebensmittel zu behandeln:

| Klasse / Klassenfamilie | Menge max. | Rotten-Werte `[Fülle, Energie, Wasser, Nährstoffindex, Toxizität]` | Hinweis |
|---|---:|---|---|
| `Cannabis` | 10 | `[1, 100, 293, 10, 1]` | Pflanzliches Item mit Food-Stages, aber kein gewöhnliches Lebensmittel; für die Standardrezepte ausschließen. |
| `DeadRooster`, `DeadChicken_White`, `DeadChicken_Spotted`, `DeadChicken_Brown` | 1000 | `[10, 25, 25, 1, 0]` | Ganze Tierkadaver; getrennt von portioniertem Fleisch behandeln und nur nach Prüfung von Fass-Inventar und Rezeptregeln zulassen. Der gemeinsame Basistyp ist `DeadChicken_ColorBase`. |
| `DeadRabbit` | 2000 | `[10, 25, 25, 1, 0]` | Ganzer Tierkadaver; wie oben gesondert behandeln. |
| `DeadFox` | 3000 | `[10, 25, 25, 1, 0]` | Ganzer Tierkadaver; wie oben gesondert behandeln. |

Umgekehrt sind nicht automatisch alle essbaren Vanilla-Items verderbbar. Ein Item ohne eigene oder geerbte `FoodStages.Rotten`-Definition darf nicht allein aufgrund seiner `Edible_Base`-Vererbung oder eines beschädigten Zustands als verdorbene Rezept-Eingabe angenommen werden. Zum Beispiel haben geschlossene Dosen und die geöffneten Dosenklassen in der geprüften Konfiguration keine eigene Rotten-Food-Stage.

## Abgrenzung

Diese Datei enthält ausschließlich Food-Stage-Daten und deren Einordnung. Rezeptzutaten, Werkzeug- und Fasswerte sowie die Vanilla-Daten für `GardenLime` sind in der [Komposter-Referenz](./VANILLA_KOMPOSTER_WERKZEUGE_UND_ZUTATEN.md) gebündelt. Die geplanten Rezeptregeln und Balancevorgaben stehen in der [Projektdokumentation](./PROJEKTDOKUMENTATION.md).

## Quellen und Prüfmethode

- Installierter Vanilla-Build `1.30.164.289`, Produktversion `1.30.164289.70`.
- `DayZ/Addons/gear_food.pbo`, darin `config.bin` für Itemklassen, Maximalmengen und Food-Stages.
- `DayZ Tools/Bin/PboUtils/BankRev.exe` zum Entpacken und `DayZ Tools/Bin/CfgConvert/CfgConvert.exe` zum Konvertieren der Binärkonfiguration.
- Die ursprünglichen öffentlichen Konfigurations- und Script-Dumps bleiben ein Vergleich, sind aber nicht die maßgebliche Quelle für diese build-geprüften Tabellen.
