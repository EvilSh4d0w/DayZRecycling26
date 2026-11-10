# DayZ-Vanilla-Munition – Arbeitsübersicht

Diese Liste ist nach Kaliber bzw. Munitionsfamilie, Waffenart und Munitionsart sortiert. Sie erfasst die im verwendeten Dump gefundenen konkreten Vanilla-`CfgMagazines`-Munitionklassen, nicht Munition aus Mods. Vorlagen-/Basisklassen sind separat vermerkt.

> **Was die Stapelgröße bedeutet:** Die Spalte nennt die Anzahl loser Patronen, die ein einzelnes Munitions-Item im Inventar höchstens enthält (`CfgMagazines.count`). Sie ist nicht die Kapazität eines Waffenmagazins und auch nicht die Gesamtmenge, die ein Spieler tragen kann: Mehrere Stapel können separat im Inventar liegen. Vanilla erlaubt dabei einzelne Stapel über 20 Patronen, z. B. .22 mit 50 und .380 mit 35.
>
> **Versionsstand dieser Recherche:** Auf dem lokalen System ist DayZ **1.30.164.289** installiert. Die folgende Liste verwendet den neuesten hier gefundenen öffentlichen Community-Konfigurationsdump (Commit vom 26.05.2026). Dieser Dump ist nicht von Bohemia Interactive herausgegeben und lässt sich nicht eindeutig genau diesem installierten Build zuordnen. Die Zahlen sind daher ein aktueller Recherche-Ausgangspunkt, aber keine behauptete 1:1-Prüfung aller Werte gegen Build 1.30.164.289. Vor dem Festlegen von Mod-Standardrezepten müssen die `count`-Werte und Vererbungen mit den Vanilla-Daten dieses Builds gegengeprüft werden. Modifizierte Server können andere Stapelgrenzen haben; ein 100er-Stapel ist daher nicht automatisch Vanilla.

## Feuerwaffenmunition

| Kaliber / Familie | Waffenart | Munitionsart | Item-Klasse | Max. Patronen pro Inventarstapel |
|---|---|---|---|---:|
| .22 | Kleinkaliber | Standard | `Ammo_22` | 50 |
| .308 Win | Gewehr | Standard | `Ammo_308Win` | 20 |
| .308 Win | Gewehr | Leuchtspur | `Ammo_308WinTracer` | 20 |
| .357 | Revolver | Standard | `Ammo_357` | 20 |
| .380 ACP | Pistole | Standard | `Ammo_380` | 35 |
| .45 ACP | Pistole | Standard | `Ammo_45ACP` | 25 |
| 5.45×39 | Gewehr | Standard | `Ammo_545x39` | 20 |
| 5.45×39 | Gewehr | Leuchtspur | `Ammo_545x39Tracer` | 20 |
| 5.56×45 | Gewehr | Standard | `Ammo_556x45` | 20 |
| 5.56×45 | Gewehr | Leuchtspur | `Ammo_556x45Tracer` | 20 |
| 7.62×39 | Gewehr | Standard | `Ammo_762x39` | 20 |
| 7.62×39 | Gewehr | Leuchtspur | `Ammo_762x39Tracer` | 20 |
| 7.62×54 | Gewehr | Standard | `Ammo_762x54` | 20 |
| 7.62×54 | Gewehr | Leuchtspur | `Ammo_762x54Tracer` | 20 |
| 9×19 | Pistole / Maschinenpistole | Standard | `Ammo_9x19` | 25 |
| 9×39 | Gewehr | Standard | `Ammo_9x39` | 20 |
| 9×39 | Gewehr | AP (panzerbrechend) | `Ammo_9x39AP` | 20 |
| 12 Gauge | Schrotflinte | Schrot | `Ammo_12gaPellets` | 10 |
| 12 Gauge | Schrotflinte | Flintenlaufgeschoss | `Ammo_12gaSlug` | 10 |
| 12 Gauge | Schrotflinte | Gummigeschoss | `Ammo_12gaRubberSlug` | 10 |
| 12 Gauge | Schrotflinte | Beanbag / weniger tödlich | `Ammo_12gaBeanbag` | 10 |

Die Itemklassennamen enthalten keine eigene `Subsonic`-Kennzeichnung. Ob eine konkrete 9×39-Variante im Spiel als unterschallig einzustufen ist, muss anhand ihrer Vanilla-Projektilwerte der Zielversion geprüft werden; nicht allein aus dem Kalibernamen ableiten.

## Handgehaltene Leuchtmittel (keine Munition)

Diese Items kann der Charakter als Lichtquelle in der Hand halten. Sie sind nicht mit der Signalpistolenmunition `Ammo_Flare*` in der Tabelle darunter zu verwechseln und haben kein Patronenkaliber.

| Item-Klasse | Gegenstand / Farbe | Vanilla-Menge |
|---|---|---|
| `Roadflare` | Straßenfackel / Handfackel | Nicht als Patronenstapel geführt; `varQuantityMax=20` |
| `Chemlight_Red` | Knicklicht, rot | Nicht als Patronenstapel geführt; erbt `varQuantityMax=100` |
| `Chemlight_Green` | Knicklicht, grün | Nicht als Patronenstapel geführt; erbt `varQuantityMax=100` |
| `Chemlight_Blue` | Knicklicht, blau | Nicht als Patronenstapel geführt; erbt `varQuantityMax=100` |
| `Chemlight_White` | Knicklicht, weiß | Nicht als Patronenstapel geführt; erbt `varQuantityMax=100` |
| `Chemlight_Yellow` | Knicklicht, gelb | Nicht als Patronenstapel geführt; erbt `varQuantityMax=100` |

`varQuantityMax` ist hier die Item-/Leuchtladung und nicht die Anzahl von Leuchtfackeln in einem Inventarstapel. Für Rezepte wären diese Gegenstände daher separat und ausdrücklich zu behandeln.

## Sonstige Vanilla-Munitionsklassen

Diese Klassen sind ebenfalls im Dump unter `CfgMagazines` aufgeführt. Sie sind keine gewöhnlichen Patronen für die geplante Pulver-/Hülsen-Rückgewinnung und sollten daher nicht automatisch in die ersten Zerlegungsrezepte aufgenommen werden.

| Familie / Kaliber | Waffenart / Verwendung | Munitionsart | Item-Klasse | Max. Patronen pro Inventarstapel |
|---|---|---|---|---:|
| Armbrust | Armbrust | Jagdbolzen | `Ammo_HuntingBolt` | 5 |
| Armbrust | Armbrust | Improvisierter Bolzen, Variante 1 | `Ammo_ImprovisedBolt_1` | 5 |
| Armbrust | Armbrust | Improvisierter Bolzen, Variante 2 | `Ammo_ImprovisedBolt_2` | 5 |
| Armbrust | Armbrust / Sondermunition | Cupid-Bolzen | `Ammo_CupidsBolt` | 5 |
| Kein übliches Patronenkaliber (Signalmunition) | Signalpistole | Gelbe Leuchtfackel | `Ammo_Flare` | 5 |
| Kein übliches Patronenkaliber (Signalmunition) | Signalpistole | Rote Leuchtfackel | `Ammo_FlareRed` | 5* |
| Kein übliches Patronenkaliber (Signalmunition) | Signalpistole | Grüne Leuchtfackel | `Ammo_FlareGreen` | 5* |
| Kein übliches Patronenkaliber (Signalmunition) | Signalpistole | Blaue Leuchtfackel | `Ammo_FlareBlue` | 5* |
| 40 mm | Granatwerfer | Explosiv | `Ammo_40mm_Explosive` | 1* |
| 40 mm | Granatwerfer | Chemisch / Gas | `Ammo_40mm_ChemGas` | 1* |
| 40 mm | Granatwerfer | Rauch, rote Variante | `Ammo_40mm_Smoke_Red` | 1* |
| 40 mm | Granatwerfer | Rauch, grüne Variante | `Ammo_40mm_Smoke_Green` | 1* |
| 40 mm | Granatwerfer | Rauch, weiße Variante | `Ammo_40mm_Smoke_White` | 1* |
| 40 mm | Granatwerfer | Rauch, schwarze Variante | `Ammo_40mm_Smoke_Black` | 1* |
| Granatwerfermunition | Granatwerfer / M4-Granatwerfer | Granate | `Ammo_GrenadeM4` | 1 |
| RPG-7 | Raketenwerfer | HE (Sprengkopf) | `Ammo_RPG7_HE` | 1 |
| RPG-7 | Raketenwerfer | AP (panzerbrechend) | `Ammo_RPG7_AP` | 1 |
| LAW | Raketenwerfer | HE (Sprengkopf) | `Ammo_LAW_HE` | 1 |

\* Die Stapelgröße ist von einer Basisklasse abgeleitet bzw. im Dump nicht direkt am Varianten-Eintrag gesetzt. Basisklassen wie `Ammo_40mm_Base` und `Ammo_40mm_Smoke_ColorBase` sind Vorlagen und keine konkreten Rezept-Items. Diese geerbten Werte bitte in der Zielversion verifizieren.

Weitere Vorlagenklassen im Dump, die nicht als eigenständige Munitions-Items in der Tabelle gezählt werden: `Ammo_40mm_Base` und `Ammo_40mm_Smoke_ColorBase`.

Die drei farbigen Leuchtfackel-Items erben ihre Stapelgröße von `Ammo_Flare` (5). `Ammo_Flare` verwendet das Projektil `Bullet_Flare`; die Varianten verwenden `Bullet_FlareRed`, `Bullet_FlareGreen` und `Bullet_FlareBlue`. Es handelt sich um einzelne Signalgeschosse für die Signalpistole, nicht um normale Patronen mit einem üblichen Kaliber.

## Handgranaten und Wurfgranaten

Granaten sind keine Patronen und keine stapelbaren Munitionsstapel. Sie werden hier der Vollständigkeit halber aufgeführt; für die geplante Pulver-/Hülsen-Rückgewinnung sollten sie zunächst nicht als Standardrezepte gelten.

| Gruppe | Item-Klasse | Typ |
|---|---|---|
| Splittergranate | `RGD5Grenade` | Sprenggranate |
| Splittergranate | `M67Grenade` | Sprenggranate |
| Blendgranate | `FlashGrenade` | Blend-/Schockgranate |
| Rauchgranate M18 | `M18SmokeGrenade_Red` | Rauch, rot |
| Rauchgranate M18 | `M18SmokeGrenade_Green` | Rauch, grün |
| Rauchgranate M18 | `M18SmokeGrenade_Yellow` | Rauch, gelb |
| Rauchgranate M18 | `M18SmokeGrenade_Purple` | Rauch, violett |
| Rauchgranate M18 | `M18SmokeGrenade_White` | Rauch, weiß |
| Rauchgranate RDG2 | `RDG2SmokeGrenade_Black` | Rauch, schwarz |
| Rauchgranate RDG2 | `RDG2SmokeGrenade_White` | Rauch, weiß |
| Chemische Granate | `Grenade_ChemGas` | Chemische/Gasgranate |

`M18SmokeGrenade_Red_Contaminated` ist eine Sondervariante der roten M18-Rauchgranate und kein allgemeines Standardrezept-Item. Basisklassen wie `M18SmokeGrenade_ColorBase` und `RDG2SmokeGrenade_ColorBase` sind Vorlagen, keine konkreten Farbvarianten.

## Bedeutung für die Mod-Rezepte

- Rezepte an die konkrete Item-Klasse binden; Kaliber und Munitionsart zusätzlich als Rezept-/Ertragsmerkmale verwenden.
- Die Vanilla-Stapelgröße ist ein sinnvoller Ausgangspunkt für `requiredAmount`; nicht zur Laufzeit den möglicherweise modifizierten Maximalstapel als Ertragsbasis verwenden.
- Standard-, Leuchtspur- und AP-Munition getrennt behandeln, wenn Ertrag oder Nebenprodukte abweichen sollen.
- Ein mögliches zusätzliches Leuchtspur-Nebenprodukt pro erfolgreicher Verarbeitung würfeln, nicht pro Patrone.
- Nicht-Patronenitems (Bolzen, Signalpistolenmunition, handgehaltene Leuchtmittel, Granaten und Raketen) zunächst dokumentieren, aber nicht ohne ausdrücklich konfigurierte Rezepte verarbeiten.

## Quelle

- [DayZ_SA_ClassName_Dump – `weapons_ammunition/config.cpp` (Commit 26.05.2026)](https://github.com/ravmustang/DayZ_SA_ClassName_Dump/blob/b5daa78856f9a2dc0df8632c1ea2e96accf33bc9/CurrentConfigs/weapons_ammunition/config.cpp) – Munitionsklassen und Stapelwerte.
- [DayZ_SA_ClassName_Dump – `gear_consumables/config.cpp` (Commit 26.05.2026)](https://github.com/ravmustang/DayZ_SA_ClassName_Dump/blob/b5daa78856f9a2dc0df8632c1ea2e96accf33bc9/CurrentConfigs/gear_consumables/config.cpp) – Straßenfackel und Knicklichter.
- [DayZ_SA_ClassName_Dump – `weapons_explosives/config.cpp` (Commit 26.05.2026)](https://github.com/ravmustang/DayZ_SA_ClassName_Dump/blob/b5daa78856f9a2dc0df8632c1ea2e96accf33bc9/CurrentConfigs/weapons_explosives/config.cpp) – Granaten und Rauchgranaten.
