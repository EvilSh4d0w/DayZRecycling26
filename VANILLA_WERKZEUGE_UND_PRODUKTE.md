# Vanilla-Werkzeuge und mögliche Produkte

Diese Übersicht dient als Designhilfe für das geplante Munitions-Recycling-Modul von DayZ Recycling 26. Klassennamen stammen aus dem öffentlichen DayZ-Konfigurationsdump vom 26.05.2026 und müssen für den installierten Build 1.30.164.289 noch direkt gegengeprüft werden.

## Geeignete Vanilla-Werkzeuge als Rezept-Eingabe

| Item-Klasse | Deutscher Name / Rolle | Möglicher Einsatz im Mod-Rezept | Einschätzung |
|---|---|---|---|
| `Pliers` | Kombizange | Patronen kontrolliert zerlegen; könnte Pulver und je nach Rezept auch Hülsen liefern | Beste Vanilla-Startoption; entspricht am ehesten der üblichen Handhabung dieser Aktion |
| `Hacksaw` | Metallsäge | Auftrennen/zerlegen mit gröberer Verarbeitung; z. B. geringerer Ertrag und keine intakten Hülsen | Passt zu dem gewünschten Werkzeugunterschied; als Zweitwerkzeug testen |
| `Screwdriver` | Schraubendreher | Alternative einfache Zerlegeoption, falls die Mod dies bewusst erlauben soll | In anderen Ammo-Crafting-Rezepten verwendet, aber thematisch weniger passend als Zange |
| `HandSaw` | Handsäge | Für diese Verarbeitung eher ungeeignet | Nur aufnehmen, falls später ein konkretes Rezeptdesign dafür gefunden wird |

Die Werkzeuge sollten in der Aktion in der Hand gehalten und mit dem Munitionsstapel im Inventar kombiniert werden. Welche Werkzeuge gültig sind und welche Ausbeute sie bewirken, sollte das jeweilige Serverrezept bestimmen.

## Gibt es passende Vanilla-Ausgabe-Items?

Im geprüften Vanilla-Item-/Ammunitionsbestand wurde **kein separates, direkt passendes Item** für loses Schießpulver, leere Patronenhülsen oder einzelne Geschossspitzen gefunden. Die Vanilla-Munitionsitems wie `Ammo_556x45` sind vollständige Patronen; versiegelte `AmmoBox_*`-Items sind Munitionsboxen. Sie sind keine neutralen Komponenten und daher kein passender Ersatz für rückgewonnenes Pulver oder Hülsen.

Andere vorhandene Gegenstände wie `SmallStone`, `MetalWire` oder `MetalPlate` sind zwar Vanilla-Items, repräsentieren aber kein Schießpulver und keine Patronenhülsen. Sie sollten nicht als solche ausgegeben werden, außer ein Serverbetreiber entscheidet sich ausdrücklich für eine abstrakte/vereinfachte Spielbalance.

### Empfohlener Weg für den Prototyp

1. Für ein möglichst reines Script-Prototyping zunächst vorhandene neutrale Items nur dann als Platzhalter verwenden, wenn das Serverkonzept sie passend findet.
2. Für korrekte, modübergreifend nutzbare Komponenten eigene Item-Klassen für Pulver/Hülsen/Spitzen in einer `config.cpp` definieren, dabei vorhandene Vanilla-Modelle und Texturen wiederverwenden.
3. Die Rezepte sollen die Ausgabe-Klassennamen aus der Serverkonfiguration lesen. Dadurch können Serverbetreiber die eigenen Komponenten durch Items anderer Mods ersetzen.

Der zweite Weg benötigt eine kleine Config-/Item-Definition, aber keine eigenen Modelle, Texturen oder Sounds. Somit bleibt die Mod assetarm und scriptgesteuert, ist dann aber nicht buchstäblich nur aus Scriptdateien aufgebaut.

## Munitionsdaten

Signalpistolenmunition, handgehaltene Leuchtmittel und ihre Mengen-/Stapelwerte sind zentral in der [Munitionsreferenz](./VANILLA_MUNITIONEN.md) dokumentiert.

## Quellen

- [DayZ_SA_ClassName_Dump – Ammunition config (Commit 26.05.2026)](https://github.com/ravmustang/DayZ_SA_ClassName_Dump/blob/b5daa78856f9a2dc0df8632c1ea2e96accf33bc9/CurrentConfigs/weapons_ammunition/config.cpp)
- [DayZ_SA_ClassName_Dump – Tools config (Commit 26.05.2026)](https://github.com/ravmustang/DayZ_SA_ClassName_Dump/blob/b5daa78856f9a2dc0df8632c1ea2e96accf33bc9/CurrentConfigs/gear_tools/config.cpp)
- [DayZ_SA_ClassName_Dump – Crafting config (Commit 26.05.2026)](https://github.com/ravmustang/DayZ_SA_ClassName_Dump/blob/b5daa78856f9a2dc0df8632c1ea2e96accf33bc9/CurrentConfigs/gear_crafting/config.cpp)
- [DayZ_SA_ClassName_Dump – Consumables config (Commit 26.05.2026)](https://github.com/ravmustang/DayZ_SA_ClassName_Dump/blob/b5daa78856f9a2dc0df8632c1ea2e96accf33bc9/CurrentConfigs/gear_consumables/config.cpp)
