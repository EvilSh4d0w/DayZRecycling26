# DayZ Recycling 26 – Mod-Ordnerstruktur

Dies ist ein unabhängiges Community-Projekt und steht nicht in Verbindung mit Bohemia Interactive.

## DayZ Recycling 26
DayZ Recycling 26 gibt bestimmten Abfällen und leeren Verpackungen eine neue Verwendung. Dafür gibt es zwei getrennte Recyclingbereiche, die beide an einem geöffneten Ölfass stattfinden.

### Beim Kompostieren
werden verdorbene oder verbrannte Lebensmittel zu Gartenkalk verarbeitet. Dafür braucht man außerdem Fett und Darm. Kompostiert werden kann mit einer Schaufel, Feldschaufel oder Mistgabel. CookZ-Lebensmittel sind dabei noch nicht nutzbar, weil die Mod ihren Verderb nicht zuverlässig erkennen kann.

### Beim Verpackungsrecycling
werden geeignete geöffnete Dosen und Boxen gegen leere CookZ-Verpackungen getauscht. Wasser wird immer benötigt. Mit den passenden Zutaten kann zusätzlich Gartenkalk entstehen. Als Werkzeug dienen Brecheisen, Besen oder Birkenbesen. Für diesen Recyclingbereich muss CookZ installiert sein.

Die beiden Bereiche lassen sich unabhängig voneinander aktivieren. Kompostieren ist standardmäßig eingeschaltet, Verpackungsrecycling ausgeschaltet.

Zum aktuellen Teststand: Kompostierung und Verpackungsrecycling wurden im Spiel erfolgreich erprobt, sind aber noch nicht vollständig getestet. Erweiterungen wie Munitions- und Schrottverwertung sind Ideen für später und noch nicht enthalten.

## Aktueller Stand

Der Prototyp ist als PBO gebaut. Eine isolierte lokale DayZ-Serverinstanz (1.30.164.289) hat das PBO geladen und die Scriptmodule kompiliert. Ein trockener Kompostierungsdurchgang wurde auf einem dedizierten Server mit verbundenem Client im Spiel erfolgreich abgeschlossen.

Für Version `0.1.1-rc.4` wurden zusätzlich serverseitige Rezeptprüfungen für Kompostierung und Verpackungsrecycling mit CookZ automatisiert ausgeführt. Diese prüfen die Rezeptpläne, ersetzen aber keine Spieleraktionen oder Messungen von Wasserverbrauch und Verschleiß.

Weitere Spieltests ergaben:

- **Kompostierung:** Schaufel, Feldschaufel und Mistgabel funktionieren. Bei einem getesteten Abbruch wurden keine Zutaten verbraucht. Wasserverbrauch und Schäden an Werkzeug und Fass wurden dabei nicht überprüft.
- **Verpackungsrecycling:** Die Aktion war mit allen unterstützten Werkzeugen aufrufbar. Mit Brecheisen und Besen wurden Durchgänge mit jeweils einer vollen geöffneten Box und dann einer vollen geöffneten Dose sowie vier geöffneten Dosen und Boxen getestet; die Ausgabe war korrekt. Die Tests erfolgten ohne Fett und Innereien. Wasser wurde verbraucht; die genaue Menge konnte anhand der Prozentanzeige im Spiel nicht überprüft werden.

Noch offen sind insbesondere Tests mit Vanilla-Dosen und mit Fett und Innereien sowie die genaue Wasserverbrauchsmenge beim Verpackungsrecycling. Bei der Kompostierung stehen Wasserverbrauch, Verschleiß und weitere Abbruch- und Grenzfälle aus. Das Balancing steht ebenfalls noch aus.

## Module, Konfiguration und Rezepte

Kompostierung, Verpackungsrecycling und die Discord-Chatweiterleitung sind voneinander unabhängige Module mit separaten Profilkonfigurationen:

- `$profile:DayZRecycling26/Composting.json` – Kompostierung, standardmäßig aktiviert.
- `$profile:DayZRecycling26/PackagingRecycling.json` – Verpackungsrecycling, standardmäßig deaktiviert.
- `$profile:DZ_p2p_DC_com/DiscordChat.json` – Discord-Chatweiterleitung, standardmäßig deaktiviert.

Der Server legt alle drei Konfigurationsdateien beim ersten Start mit Standardwerten an. In den serverseitig erzeugten Dateien können die Schalter als `1` (ein) und `0` (aus) dargestellt werden. Ungültige Konfigurationen deaktivieren nur das betroffene Modul; Änderungen erfordern einen Serverneustart. Die `Vanilla_rezepte`- und `CookZ_rezepte`-Schalter wählen die jeweiligen Listen getrennt. `WearEnabled` schaltet den Verschleiß des betreffenden Moduls ein oder aus. Die Rezeptdateien sind in `Source/Scripts/3_Game/DayZRecycling26/Composting/` und `.../PackagingRecycling/` getrennt organisiert. Konfigurations- und Aktionsdaten werden getrennt an Clients synchronisiert; die Discord-Webhook-URL bleibt serverseitig.

Die zentralen Standardwerte sind `Enabled: true`, `Vanilla_rezepte: true`, `CookZ_rezepte: false`, `WearEnabled: true` für Kompostierung sowie `Enabled: false`, `Vanilla_rezepte: true`, `CookZ_rezepte: true`, `WearEnabled: true` für Verpackungsrecycling. Kompostverschleiß verwendet `ShovelWearDry`, `FieldShovelWearDry`, `BarrelWearDry`, `PitchforkWearDry` und `PitchforkBarrelWearDry`; das Verpackungsmodul verwendet `CrowbarWear`, `BarrelWear`, `BroomWear` und `BroomBarrelWear`. Die Dauer der Besenaktion ist über `BroomActionDurationSeconds` einstellbar.

### Discord-Chatweiterleitung (`DZ_p2p_DC_com`)

Das optionale Modul leitet Chatnachrichten mit dem konfigurierten Präfix (standardmäßig `#p2p`) an den Discord-Kanal des eingetragenen Webhooks weiter. Die Nachricht bleibt im DayZ-Chat sichtbar; an Discord wird der Präfix nicht mitgesendet. Die Webhook-URL wird ausschließlich in der serverseitigen Profilkonfiguration gespeichert und niemals an Clients synchronisiert. Die Weiterleitung ist standardmäßig deaktiviert. Trage die Webhook-URL erst auf dem Server ein, aktiviere `Enabled` und starte den Server neu. Der Server prüft Absender, Präfix und Nachrichtenlänge und begrenzt die Weiterleitungsrate.

Die JSON-Datei bleibt absichtlich frei von Kommentaren, damit sie gültig bleibt. Ihre Felder:

| Feld | Standard | Erklärung |
|---|---|---|
| `ConfigVersion` | `1` | **DE:** Versionsnummer des Konfigurationsformats. **EN:** Configuration schema version. |
| `Enabled` | `false` | **DE:** Aktiviert die Weiterleitung; erforderlich ist außerdem eine gültige Webhook-URL. **EN:** Enables forwarding; a valid webhook URL is also required. |
| `Prefix` | `#p2p` | **DE:** Nachrichten müssen damit beginnen; der Präfix wird in Discord entfernt. **EN:** Messages must start with this prefix; it is stripped before posting to Discord. |
| `WebhookUrl` | leer / empty | **DE:** Vollständige Discord-Incoming-Webhook-URL ohne Query-Parameter oder abschließenden Schrägstrich. Geheim halten und nur in der Server-Profilkonfiguration eintragen. **EN:** Full Discord incoming webhook URL without query parameters or a trailing slash. Keep it secret and set it only in the server profile configuration. |

Der Präfixvergleich erfolgt am Nachrichtenanfang; Leerzeichen vor dem Präfix werden nicht ignoriert. **EN:** The prefix is matched at the start of the message; leading spaces are not ignored. Pro Spieler wird höchstens eine Nachricht pro Sekunde weitergeleitet. Discord-Erwähnungen in Chattext werden nicht ausgelöst. **EN:** At most one message per player per second is forwarded, and Discord mentions in chat text are suppressed.

### Kompostierung

Im geöffneten Vanilla-Ölfass kann der Spieler mit einer `Shovel`, `FieldShovel` oder `Pitchfork` die Aktion **Kompostieren** starten. Die Mistgabel verursacht standardmäßig je 1 Punkt Werkzeug- und Fassverschleiß. Zulässig sind ausschließlich konfigurierte Lebensmittelklassen, deren tatsächlicher Vanilla-Food-Stage `ROTTEN` oder `BURNED` ist. Benötigt werden ein `Lard` mit mindestens 25 % Quantity sowie entweder ein `Guts` oder zwei `SmallGuts`; ein einzelner `Bone`-Stapel ist optional. Jedes nicht zugelassene Cargo-Item oder Attachment blockiert das Rezept. Ertrag, Wasserverbrauch, Zutaten und Verschleiß bleiben über `Composting.json` einstellbar.

Nach Abzug der Rezeptzutaten und vorhandener Knochen gilt `MinimumFoodCargoPercent` (standardmäßig 95 %) als Ziel für den vollen Flächenertrag. Die Aktion ist ab der Hälfte dieses Ziels möglich, also standardmäßig ab 47,5 % der verbleibenden Cargo-Fläche. Der Flächenfaktor steigt bis zum Ziel linear und bleibt darüber bei 100 %. Der bisherige Faktor aus der Summe der aktuellen Lebensmittel-Quantities geteilt durch die Summe ihrer Maximal-Quantities und der Knochenabzug wirken weiterhin zusätzlich; nass und trocken behalten ihre jeweiligen Basis-Erträge. Die neue Füllstandsberechnung muss noch im Spiel getestet werden.

CookZ-Kompostrezepte sind vorsorglich standardmäßig aus. CookZ hat in dieser Version keinen verifizierten Rotten-/Burned-Food-Stage-Prädikator. Wird `CookZ_rezepte` eingeschaltet, schlägt die CookZ-Rezeptvalidierung fehl und die Kompostierung wird deaktiviert, statt CookZ-Lebensmittel anhand von Quantity oder `CanDecay` fälschlich als verdorben zu behandeln. Der Erweiterungspunkt für einen künftig verifizierten Stage-Adapter befindet sich in `Composting/DZR26_CookZRezepte.c`.

### Verpackungsrecycling

Im geöffneten Ölfass kann der Spieler mit einem `Crowbar`, `Broom` oder `Broom_Birch` die Aktion **Verpackungen recyceln** starten. Das Verpackungsmodul setzt CookZ voraus und bleibt deaktiviert, wenn CookZ oder dessen leere Verpackungsklassen fehlen. Die Vanilla-Liste akzeptiert nur explizit aufgeführte geöffnete Dosen; jede Eingabe ergibt `CookZ_EmptyCan`. Bei aktivierter CookZ-Liste sind die verifizierten geöffneten CookZ-Boxen und -Dosen zugelassen und ergeben `CookZ_EmptyBox` bzw. `CookZ_EmptyCan`. Nicht geöffnete Verpackungen, beliebige andere Fässer oder unbekannte Cargo-Items sind ungültig. Auch leere geöffnete Verpackungen können zurückgegeben werden. Für alle Verpackungen zusammen muss sich Wasser (`LIQUID_WATER`) im Fass befinden: benötigt und verbraucht werden aufgerundet 10 % der Summe ihrer `GetQuantityMax()`-Werte. Broom und Broom_Birch verursachen standardmäßig je 1 Punkt Werkzeug- und Fassverschleiß und benötigen 180 Sekunden.

Sind keine `Lard`-/Innereien-Zutaten vorhanden, entstehen nur die leeren Verpackungen. Wenn Zutaten im Fass liegen, ist ausschließlich `Lard` plus entweder ein `Guts` oder genau zwei `SmallGuts` gültig; unvollständige oder gemischte Kombinationen blockieren die Aktion. Bei gültiger Kombination werden die Zutaten verbraucht und zusätzlich `GardenLime` in Höhe von aufgerundet der Hälfte der Summe der aktuellen Verpackungs-Quantities erzeugt. Größere Erträge werden auf mehrere Garden-Lime-Items zu höchstens 5000 g je Item verteilt. Crowbar- und Fassverschleiß sind unabhängig konfigurierbar.

Vor Verbrauch, Wasserabzug oder Verschleiß werden sämtliche Ausgaben angelegt. Schlägt eine Ausgabe fehl, werden bereits vorab angelegte Ausgaben entfernt und Zutaten, Wasser sowie Haltbarkeit bleiben unberührt.

## Geplante Erweiterungen

Die folgenden Funktionen sind Ideen für die weitere Entwicklung und noch nicht Bestandteil der aktuellen Implementierung. Umfang, Balancing und technische Umsetzung können sich im Laufe der Planung ändern.

### CookZ-Rezeptkompatibilität

Die CookZ-Kompostliste bleibt bis zu einem verlässlichen Rotten-/Burned-Stage-Prädikator unbenutzbar. Das Verpackungsmodul setzt CookZ auch für Vanilla-Dosen voraus, da alle Dosen mit `CookZ_EmptyCan` zurückgegeben werden. Die explizit geöffneten CookZ-Eingabetypen ergeben `CookZ_EmptyCan` oder `CookZ_EmptyBox`; beim Start werden die benötigten CookZ-Klassen geprüft und das Verpackungsmodul verweigert die Aktivierung, wenn CookZ fehlt.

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
