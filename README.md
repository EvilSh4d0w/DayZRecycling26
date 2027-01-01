# DayZ Recycling 26 – Mod-Ordnerstruktur

Dies ist ein unabhängiges Community-Projekt und steht nicht in Verbindung mit Bohemia Interactive.

## DayZ Recycling 26
DayZ Recycling 26 gibt bestimmten Abfällen und leeren Verpackungen eine neue Verwendung. Dafür gibt es zwei getrennte Recyclingbereiche, die beide an einem geöffneten Ölfass stattfinden.

### Beim Kompostieren
werden verdorbene oder verbrannte Lebensmittel zu Gartenkalk verarbeitet. Dafür braucht man außerdem Fett und Darm. Kompostiert werden kann mit einer Schaufel, Feldschaufel oder Mistgabel. CookZ-Lebensmittel sind dabei noch nicht nutzbar, weil die Mod ihren Verderb nicht zuverlässig erkennen kann.

### Beim Verpackungsrecycling
werden geeignete geöffnete Dosen und Boxen gegen leere CookZ-Verpackungen getauscht. Wasser wird immer benötigt. Mit den passenden Zutaten kann zusätzlich Gartenkalk entstehen. Als Werkzeug dienen Brecheisen, Besen oder Birkenbesen. Für diesen Recyclingbereich muss CookZ installiert sein.

Die beiden Bereiche lassen sich unabhängig voneinander aktivieren. Kompostieren ist standardmäßig eingeschaltet, Verpackungsrecycling ausgeschaltet.

Nach den Spieltests vom 21.11.2026 gelten Kompostierung, Verpackungsrecycling und die Vanilla-Discord-Chatweiterleitung nach Einschätzung des Betreibers vorerst als fertig; das Balancing der beiden Recyclingmodule ist abgeschlossen. Munitions- und Schrottverwertung werden als Rezepte in die Werkbank integriert und nicht als eigenständige Module entwickelt.

Das Werkbankmodul `DZR_CR` ist in Entwicklung. Das aufstellbare `DZR_CR_WorkbenchKit` erzeugt eine stationäre `DZR_CR_Workbench` mit einem vorläufigen Cargo von 10 × 50 Feldern. Die Werkbank muss über die Aktion „Öffnen“ geöffnet werden, bevor ihr Inventar einschließlich der Anbauten und deren Inhalte zugänglich ist. Über „Schließen“ wird der Zugriff wieder gesperrt; nach einem Serverneustart ist sie zunächst geschlossen. Eingelagerte Gegenstände bleiben erhalten. Eine leere Werkbank kann mit einem Schraubendreher wieder zu einem Kit abgebaut werden; Gegenstände und Anbauteile müssen zuvor entfernt werden. Die Cargo-Größe kann in `Source/DZR_CR/CfgVehicles.hpp` geändert werden. Das Rezeptmenü öffnet sich standardmäßig mit `K`; Crafting- und Recyclingvorgänge starten über die Schaltfläche. Während der eingestellten Dauer ist die Werkbank gesperrt. Reparaturrezepte sind vorerst deaktiviert.

Die Kollisionsbox der Werkbankvorschau wird am Modell ausgerichtet; die übrigen Platzierungsprüfungen bleiben aktiv. Die Platzierung in Gebäuden, insbesondere von anderen Mods, muss noch im Spiel geprüft werden.

### Rezeptdateien der Werkbank (Entwicklungsstand)

Der Server legt unter seinem Profil `$profile:DayZRecycling26\DZR_CR` die Ordner `C` für Crafting und `R` für Recycling an. Rezepte in `R` können mit `OperationType: "Repair"` als Reparaturen markiert werden; diese bleiben deaktiviert, bis die Reparaturregeln umgesetzt sind. JSON-Dateien können unmittelbar dort oder in beliebigen Unterordnern wie `C\Vanilla` und `R\MeineMod` liegen. Jede Datei enthält eine oder mehrere Kategorien; jede Kategorie enthält ein oder mehrere Rezepte. Beispiel:

Bei der Erstinstallation und einmalig nach einem Update erstellt der Server fehlende mitgelieferte Vanilla-Werkzeugrezepte unter `C\vanilla` und `R\vanilla`: insgesamt 30 Herstellungs- und 28 Recyclingrezepte. Bereits vorhandene Rezept-IDs werden unabhängig vom Dateinamen nicht erneut angelegt; vorhandene Dateien werden nicht überschrieben. Enthält eine Datei nur einige Rezepte einer Vorlage, werden die fehlenden Rezepte separat ergänzt. Ist die DLC-Klasse `BrickTrowel` nicht verfügbar, werden deren zwei Rezepte ausgelassen und dies im Serverlog vermerkt. Nach der einmaligen Ergänzung bleiben bearbeitete oder gelöschte Rezepte bei Neustarts unverändert. Eine ungültige vorhandene Rezeptdatei muss zuerst korrigiert werden. Die Vorlagen liegen in der Mod unter `DZR_CR\Defaults` und können bei Bedarf manuell übernommen werden. Besen und Birkenbesen haben vorerst keine Recyclingrezepte.

Ein isolierter Server mit DayZ `1.30.164446.90` erstellte und lud alle 58 Rezepte; ihre serverseitige Planung und Ausführung wurden separat geprüft. Der Schutz geänderter und gelöschter Dateien wurde beim Neustart geprüft. Bedienung und Recycling im Client sowie das Verhalten ohne die DLC-Klasse bleiben offen.

```json
{
  "ConfigVersion": 2,
  "Categories": [
    {
      "CategoryName": "Medizin",
      "CraftItems": [
        {
          "Id": "beispiel_verband",
          "RecipeName": "Beispiel: Verband",
          "OperationType": "Crafting",
          "Result": "BandageDressing",
          "ResultCount": 1,
          "DurationSeconds": 30,
          "CraftComponents": [
            { "Classname": "Rag", "Amount": 2, "Destroy": true }
          ],
          "ToolAttachmentsNeed": [],
          "AttachmentsNeed": []
        }
      ]
    }
  ]
}
```

Weitere Rezeptobjekte können durch Kommas getrennt in derselben `CraftItems`-Liste stehen oder auf mehrere Dateien verteilt werden. `CategoryName` bestimmt die Kategorie im Menü. `OperationType` ist optional: Ohne Angabe gilt in `C` `Crafting` und in `R` `Recycling`; möglich sind `Crafting`, `Recycling` und `Repair`. Die `Id` muss über alle Dateien hinweg eindeutig sein. Das Beispiel dient nur zur Erprobung und ist kein abgestimmtes Spielrezept; es wird nicht automatisch angelegt.

Die festen Menütexte und Statusmeldungen sind für die Sprachen der DayZ-Stringtable hinterlegt. Gegenstandsnamen stammen aus der jeweiligen Spiel- oder Modkonfiguration. `CategoryName` und `RecipeName` sind dagegen momentan freie Texte aus der Serverdatei und werden allen Spielern unverändert angezeigt; eine sprachabhängige Übersetzung dieser Felder ist noch nicht umgesetzt.

Rezepte können optional mit `PreviewImage` einen Client-seitig verfügbaren Bildpfad oder ImageSet-Verweis angeben, zum Beispiel `"PreviewImage": "DayZRecycling26/DZR_CR/data/previews/verband.paa"`. Ohne Feld oder mit leerem Wert wird kein Bild angezeigt. Die Bilddatei muss im Client verfügbar sein (etwa in einem geladenen Mod-PBO); Dateien im Server-Profil werden nicht an Clients übertragen. Kann ein angegebener Pfad nicht geladen werden, bleibt die Vorschau verborgen und der Client protokolliert den Fehler.

Alternativ zu `Result` und `ResultCount` kann ein Rezept mit `Results` mehrere Ausgaben beschreiben, beispielsweise für Recyclingrezepte:

```json
"Results": [
  { "Classname": "Nail", "Amount": 3 },
  { "Classname": "WoodenStick", "Amount": 2 }
]
```

Diese Liste ersetzt `Result` und `ResultCount` im jeweiligen Rezept; beide Formen gleichzeitig sind nicht zulässig. Jede Klasse muss existieren und jede Menge positiv sein. Mengen bei Stapelgegenständen beziehen sich auf Einheiten im Stapel; Ausgaben werden auf gültige Stapelgrößen verteilt.

`DurationSeconds` legt die Verarbeitungszeit fest. Materialien werden aus dem Cargo der Werkbank und angebauten Lagern entnommen; das Spielerinventar wird nicht als Materialquelle verwendet. `CraftComponents` enthält Materialien: `Destroy: true` bedeutet Verbrauch, `false` bedeutet, dass die Menge nur vorhanden sein muss; bei fehlendem `Destroy` gilt `false`. `Amount` zählt Einzelstücke beziehungsweise Einheiten im Stapel. `ToolAttachmentsNeed` beschreibt Werkzeuge, die direkt an der Werkbank angebracht sein müssen, und deren Verschleiß `WearHP` in HP. Ein Werkzeug wird nicht verbraucht und kann einen Vorgang nicht starten, wenn es den vorgesehenen Verschleiß nicht mehr übersteht. Das Rezeptmenü zeigt weder Verbrauchshinweise noch den Werkzeugverschleiß an; die konfigurierten Regeln gelten weiterhin. `AttachmentsNeed` enthält weitere benötigte Werkbankanbauten. Leere Listen bedeuten, dass keine entsprechenden Anbauten benötigt werden.

Das Rezeptmenü zeigt für jede Anforderung die anrechenbare Menge als `vorhanden/benötigt` an: Eine erfüllte Menge ist grün mit weißem Namen, eine unvollständige Anforderung rot. Eine bestätigte leere Menge wird als `0/benötigt` dargestellt. Werkzeuge zählen nur, wenn sie direkt angebaut und für den Vorgang ausreichend haltbar sind. Die Prüfung reserviert Mengen innerhalb eines Rezepts, damit dieselben Gegenstände nicht mehrfach gezählt werden. Rezeptnamen sind bei erfüllten Anforderungen weiß, sonst lila; während einer fehlenden oder fehlgeschlagenen Bestandsabfrage sind sie grau und Mengen mit `?` gekennzeichnet, weil der tatsächliche Bestand dann unbekannt ist. Die Anzeige wird im geöffneten Menü etwa alle drei Sekunden serverseitig aktualisiert und ist eine Momentaufnahme; beim Start und Abschluss prüft der Server erneut. Nach einer Änderung der Rezeptdateien das Menü erneut öffnen. Die spätere Buchsperre ist noch nicht umgesetzt.

Am 22.12.2026 bestand die Bestandsprüfung auf einem isolierten DayZ-Server `1.30.164446.90` Tests mit Stapelmengen, mehrfach benötigten Materialien, einem angebauten Lagerfass, fehlenden und abgenutzten Werkzeugen sowie fehlenden und vorhandenen Geräten. Die Datenserialisierung und das unveränderte Neuladen der Rezepte wurden ebenfalls geprüft; der Diagnoseclient `1.30.164484.93` kompilierte.

Auf dem Testserver wurden Bestandsabfragen bei der Absenderprüfung abgelehnt. Die Werkbank vergleicht nun die nicht leeren IDs der serverseitigen Spieleridentitäten statt der Identitätsobjekte; fehlende oder abweichende Identitäten werden weiterhin abgelehnt. Am 25.12.2026 empfing ein verbundener Client auf einem isolierten Server `1.30.164484.93` wiederholt Bestandsantworten; bei leerer Werkbank zeigte das Menü `0/benötigt`, rote Anforderungen und lila Rezeptnamen. Erfüllte Anforderungen, Rezeptstart, Mehrspieler und die vollständige Produktions-Modliste bleiben im verbundenen Client ungeprüft. Auch das wiederholte Verschwinden der Werkbank ist noch nicht behoben.

Das vorherige Format mit `ConfigVersion: 1` und `Recipes` wird nicht automatisch übernommen und muss auf Version 2 umgestellt werden. Diese Versionsnummer betrifft nur das Rezeptformat; die Einstellungen in `Crafting_Recycling.json` behalten ihre eigene `ConfigVersion`.

Beim Serverstart und bei aktiviertem automatischem Nachladen danach regelmäßig werden alle Rezeptdateien eingelesen; die IDs müssen über `C` und `R` hinweg eindeutig sein, auch unabhängig von Groß- und Kleinschreibung. Fehlendes Format, unbekannte Klassen und nicht positive Mengen führen zu einer Fehlermeldung mit Dateipfad im Serverlog. Bei einem Fehler bleibt die letzte vollständig gültige Rezeptliste erhalten; war noch keine gültige Liste verfügbar, bleiben die Rezepte ungeladen.

Der Server erstellt `$profile:DayZRecycling26\Crafting_Recycling.json` mit folgendem Standard:

```json
{
  "ConfigVersion": 1,
  "AutoReloadEnabled": true,
  "ReloadIntervalSeconds": 600
}
```

`AutoReloadEnabled` schaltet das automatische Nachladen mit `true` ein und mit `false` aus. `ReloadIntervalSeconds` bestimmt das Intervall in Sekunden; zulässig sind ganze Zahlen von 1 bis 86400, auch wenn das Nachladen ausgeschaltet ist. Änderungen werden beim nächsten geplanten Nachladen übernommen. Nach dem Ausschalten werden weder Einstellungen noch Rezepte automatisch geprüft; zum Wiedereinschalten die Einstellung ändern und den Server neu starten. Beim Neustart werden die Rezepte unabhängig vom Schalter einmal eingelesen.

Ist die Einstellung während des Betriebs ungültig oder nicht lesbar, bleibt die bisherige Einstellung aktiv und ein Fehler wird protokolliert. Ist sie bereits beim Serverstart ungültig, ist das automatische Nachladen deaktiviert, bis sie korrigiert und der Server neu gestartet wurde. Jeder Ladevorgang wird im Serverlog gemeldet.

Der Betreiber sollte Rezepte vor dem Hochladen vollständig vorbereiten und Dateien möglichst atomar ersetzen, beispielsweise durch Hochladen unter anderem Namen und anschließendes Umbenennen. Eine gültige, aber noch unvollständige Datei kann sonst bereits übernommen werden; gelöschte Dateien entfernen ihre Rezepte beim nächsten erfolgreichen Einlesen. Neue Mods oder Gegenstandsklassen erfordern weiterhin einen Serverneustart. Rezepte und Kategorien werden beim Öffnen des Menüs in begrenzten Paketen an den Client synchronisiert und erst nach vollständigem Empfang übernommen; Änderungen während eines geöffneten Menüs werden beim nächsten Öffnen übernommen. Übertragungsfehler werden im Clientlog und als Ladefehler im Menü gemeldet. Server und Client müssen denselben Modstand verwenden. Verarbeitungsstatus wird per RPC gemeldet. Die Ergebnisse werden mit einer noch ungeprüften festen Position auf der Werkbank erzeugt. Reparatur, Bücher/Baupläne, Ergebniszustandsregeln und Client-/Mehrspielertests sind noch offen. Ein laufender Vorgang behält seine geladene Rezeptversion, läuft auch weiter, wenn der Spieler weggeht, und wird nicht gespeichert: Bei einem Serverneustart endet er ohne Zutatenverbrauch.

Die synchronisierte JSON-Rezeptliste darf maximal 1.048.576 Zeichen umfassen. Der Server prüft jeden Schreibvorgang; der Client verwirft fehlerhafte, unvollständige oder widersprüchliche Übertragungen. Nach 15 Sekunden ohne weiteres Paket wird die Übertragung als fehlgeschlagen gemeldet.

Am 14.12.2026 empfing ein verbundener Testclient mit DayZ `1.30.164446` alle 58 Standardrezepte über diese Übertragung. Das echte Werkbankmenü erzeugte eine Kategorie mit 30 Crafting- beziehungsweise 28 Recycling-Rezeptzeilen. Serverseitige Prüfungen bestätigten die vollständige Übernahme und die Ablehnung widersprüchlicher Pakete. Getestet wurde mit einem isolierten Server und lokaler Testinstrumentierung, nicht mit der vollständigen Produktions-Modliste oder mehreren Clients.

Ein früherer isolierter Test-Build auf DayZ-Server `1.30.164423` bestand 243 serverseitige Prüfungen, darunter das Rezeptformat, automatisches Nachladen, ungültige Eingaben, bestehende Werkbankregressionen und das Erzeugen der vier zusätzlichen HP-Gegenstände. Weitere isolierte Serverstarts prüften Voreinstellungen, Aus- und Wiedereinschalten sowie die Erholung nach ungültigen Rezepten beim Start. Diese Prüfungen stammen von vor der aktuellen Menü- und Ausführungsänderung; sie belegen nicht deren Mehrspielerbetrieb oder Persistenz.

Die Werkbank besitzt Inventarplätze für die Vanilla-Munitionskiste `AmmoBox`, die Holzkiste `WoodenCrate` als Waffenkiste sowie ein blaues und ein gelbes Fass. Im Werkbank-Cargo sind Waffen, Waffenanbauteile, Magazine, Munition und Behälter mit eigenem Inventar gesperrt; Werkzeuge mit Nahkampffunktion, einschließlich Spitzhacke und Vorschlaghammer, bleiben erlaubt. Die angebrachte Munitionskiste nimmt nur lose und verpackte Munition auf. Die angebrachte Waffenkiste nimmt Waffen, Waffenanbauteile und leere Magazine auf; Magazine in Waffen müssen ebenfalls leer sein, eine Patrone im Patronenlager ist erlaubt. Diese Kistenregeln gelten nur an der Werkbank: Kisten mit unzulässigem Inhalt können nicht angebracht werden und ihr Inhalt wird nicht gelöscht. Die angebrachten blauen und gelben Fässer werden mit der Werkbank geöffnet und geschlossen; dabei ändern sich auch ihr Vanilla-Cargozugriff und ihre Regenwasseraufnahme.

Die Modell-Proxys für die Holzkiste unter der Werkbank sowie für das blaue, gelbe und rote Fass verweisen auf die Vanilla-Modelle. Die Munitionskiste hat noch keinen sichtbaren Proxy; ihre Position wird später festgelegt. Beim Anbringen des roten Vanilla-Feuerfasses entsteht automatisch das unsichtbare Holzlager `DZR_CR_FirewoodStorage` mit 10 × 6 Cargo-Feldern ausschließlich für `Firewood` (sechs Vanilla-Stapel). Es kann nicht einzeln entfernt werden; zum Abnehmen des Feuerfasses muss das Holzlager leer und das Fass selbst leer und nicht brennend sein. Die Füllstandsanzeige des Holzlagers wurde entfernt, sein Modell zeigt aber weiterhin die Kiste; die gewünschte sichtbare Pyramide aus Vanilla-Brennholz ist noch nicht umgesetzt. Das allgemeine Cargo des angebauten Feuerfasses wird gesperrt; bereits vorhandener Inhalt bleibt zugänglich und wird nicht gelöscht. Ein Fass mit Cargo-Inhalt kann nicht neu angebaut werden. Ein leeres Cargo des angebauten Feuerfasses wird in der Inventaransicht ausgeblendet; Clientdarstellung und Lagerverhalten bleiben zu testen.

**Vor einem Update von 10 × 20 auf 10 × 6:** Alle bestehenden Holzlager vollständig leeren und den Serverstand sichern. Es gibt keine automatische Migration; das Laden alter Cargo-Positionen außerhalb des kleineren Rasters ist nicht geprüft.

Das angebaute rote Feuerfass soll keinen Vanilla-Feuerflächenschaden erzeugen. Wärme, Kochfunktion und andere Schadensquellen bleiben unverändert; dies ist noch im Spiel zu prüfen. Freistehende Feuerfässer behalten den Vanilla-Flächenschaden.

Bei der Werkbank wurde im Spieltest keine Spielerkollision festgestellt; die Ursache ist noch nicht geklärt und die Geometry-LOD-Kollision muss am Modell geprüft werden.

Für Feuerzeug, Streichhölzer und Handbohrer gibt es eine zusätzliche Anzündaktion an der Werkbank, wenn das Feuerfass angebracht und mit Zunder vorbereitet ist. Im Client-Spieltest konnte das Fass mit einem Feuerzeug entzündet werden. Bei geöffneter Werkbank und Blick auf die Werkbank soll das angebaute Feuerfass durch Halten von `F` geöffnet oder geschlossen werden. Die Hinweise für das Fass und das Rezeptmenü verwenden das Vanilla-Tastensymbol und zeigen die jeweilige Eingabebelegung an; die Darstellung ist noch im Client zu prüfen. Die Fassbelegung ist nicht im Einstellungsmenü sichtbar und kann mit anderen Belegungen kollidieren. Wie bei Vanilla lässt sich das Fass nicht öffnen, solange ein direkter Kochplatz belegt ist. Taste und Kopplung der Lagerfässer müssen noch im Client und Mehrspielerbetrieb getestet werden.

Das angebaute Feuerfass behält seine drei Vanilla-Kochplätze; darauf sind nur Kochtöpfe erlaubt. Pfannen, Kessel, direktes Grillen und Räuchern sind dort gesperrt. Bereits vorhandene, nicht mehr erlaubte Anbauten bleiben entnehmbar, werden aber nicht weiter zum Kochen oder Räuchern verarbeitet. Zunder und Brennstoff bleiben nutzbar. Wie bei Vanilla ist das Fass zum Befüllen mit Zunder und Brennstoff zu öffnen und für die Kochplätze zu schließen; dies ist unabhängig vom Öffnungszustand der Werkbank. Nicht angebaute Feuerfässer behalten ihre Vanilla-Regeln.

Für die PC-Inventaransicht gibt es eine neue einklappbare Darstellung der Cargo-Bereiche von Munitionskiste, Waffenkiste, blauem und gelbem Fass sowie Holzlager, sofern sie keine eigene Anbauansicht benötigen. Der Klappzustand gilt nur für die aktuelle Inventaransicht. Die Werkzeugplätze und das Feuerfass behalten ihre bisherige Darstellung; die neue Bedienung einschließlich Ziehen und Ablegen ist noch nicht im Client getestet.

Die Werkbank besitzt außerdem die HP-Werkzeug- und Geräteslots einschließlich Nägeln und Metallblechen. Sieben HP-Geräte sind als eigene Gegenstände verfügbar: `DZR_CR_HP_Anvil`, `DZR_CR_HP_Drill`, `DZR_CR_HP_Grinder`, `DZR_CR_HP_File`, `DZR_CR_HP_Oiler`, `DZR_CR_HP_SolderingIron` und `DZR_CR_HP_Vise`. Die Geräte müssen vorerst beispielsweise per Admin-Werkzeug bereitgestellt werden; Herstellungsrezepte gibt es noch nicht. Der ursprüngliche Mikroskop-Proxy bleibt ohne Inventarslot und Funktion.

Zusätzlich sind die HP-Modelle als eigene Gegenstände `DZR_CR_HP_Battery`, `DZR_CR_HP_CircuitBoard`, `DZR_CR_HP_Tester` und `DZR_CR_HP_PipeComponent` verfügbar. Sie besitzen noch keine eigenen Rezepte oder Funktionen; das HP-Rohrbauteil ersetzt nicht das Vanilla-Rohr am Werkbankslot.

Die Werkbank und das Kit werden nicht automatisch als Loot verteilt. Serverbetreiber können sie wie beim HP-Beispiel manuell bereitstellen, etwa über ein Admin-Tool oder einen Händler. Für die Central Economy können die folgenden Einträge in das bestehende `<types>`-Element der Missionsdatei `db/types.xml` übernommen werden. `nominal=0` verhindert den automatischen Loot-Spawn; `lifetime` ist hier beispielhaft auf 45 Tage gesetzt und kann serverseitig angepasst werden:

Beim Laden einer gespeicherten Werkbank wird deren verbleibende Lebensdauer auf den für sie konfigurierten CE-`lifetime`-Wert zurückgesetzt. Regelmäßige Serverneustarts können sie dadurch länger erhalten; ein bereits verlorenes Objekt wird nicht wiederhergestellt. Fehlt das Economy-Profil oder ist dessen Lebensdauer nicht positiv, wird ein Serverfehler protokolliert und kein Reset vorgenommen. Das Kit und das Holzlager erhalten keinen eigenen Reset.

Die Werkbank verwendet 50.000 globale HP und deaktiviert die normale Schadensverarbeitung. Das schützt nicht vor ausdrücklicher Löschung, CE-Bereinigung aus anderen Gründen oder Änderungen durch andere Mods; beschädigte bereits gespeicherte Werkbänke werden dadurch nicht ausdrücklich repariert. Das Kit und angebaute Gegenstände erhalten diesen Schutz nicht.

Die Konfiguration nennt die Vanilla-Addons für das Feuerfass sowie die erweiterten Axt- und Rohrzangenklassen ausdrücklich als Abhängigkeiten. Ob die Ladereihenfolge mit dem früheren Verschwinden zusammenhängt, ist nicht nachgewiesen.

Ein isolierter Test auf DayZ-Server `1.30.164484` lud eine mit der vorherigen Version gespeicherte Werkbank samt Cargo und Fass, auch nach erneutem Neustart. Eine neue und die geladene Werkbank meldeten 50.000/50.000 HP und deaktivierten Schaden. Ein gezielter Testschaden veränderte nur eine zum Vergleich ausdrücklich schadensfähige Werkbank. Ausgewählte Inventarregeln wurden serverseitig geprüft; ein Clienttest und die Produktions-Modliste stehen noch aus. Die Ursache des ursprünglichen Verschwindens ist weiterhin unbewiesen.

Mit dem fertigen Dev.19-PBO wurden die drei ergänzten Vanilla-Addons und die zusätzlichen Werkbankslots von Feuerfass, Äxten, Spitzhacke und Rohrzange serverseitig aus der Laufzeitkonfiguration bestätigt. Der isolierte Test wiederholte außerdem Laden, Inventarregeln und den gezielten Schadenstest; tatsächliches Anbringen durch einen Client und die vollständige Produktions-Modliste wurden nicht geprüft.

Zur Untersuchung verschwindender Werkbänke schreibt der Server Einträge mit `[DZR_CR_DIAG]` in sein Scriptlog: etwa 15 Sekunden nach Initialisierung und danach alle 15 Minuten sowie bei Speicher-/Lade-Callbacks, vor und nach dem Lebensdauer-Reset, beim erfolgreichen Abbau vor dem Löschaufruf, bei Zerstörung und beim Entity-Löschcallback. Die Zustandszeilen enthalten unter anderem Persistenz-ID, Position, verbleibende und maximale Lebensdauer, CE-Profilwert, Zustand und direkte Anbauten. Eine anfangs noch nicht vergebene ID kann aus Nullen bestehen; Position und Zeitpunkt zusätzlich vergleichen. Die Diagnose speichert oder erzeugt keine Werkbank und enthält keine Inventarinhalte. Ein Speicher-Callback bestätigt weder einen erfolgreich abgeschlossenen Datenträgerschreibvorgang noch eine vollständige Wiederherstellung; ein Löschcallback allein nennt keinen Grund und kann auch beim Herunterfahren auftreten. Fehlen Einträge, etwa wegen Absturz, fehlender PBO oder bereits vor dem Start fehlendem Objekt, ist das ebenfalls kein eindeutiger Ursachenbeweis. Logs für einen Langzeittest über Neustarts und Logrotation hinweg sichern; Standorte und Objekt-IDs vor Weitergabe auf sensible Informationen prüfen.

Ein isolierter Test auf DayZ-Server `1.30.164484` zeigte Snapshot, Speicher- und Lade-Callbacks, beide Reset-Meldungen und den Löschcallback einer separat entfernten Testwerkbank. Nach regulärem Neustart waren die Testwerkbank, ihr Cargo-Gegenstand und ein angebautes Fass erhalten. Ein voller 15-Minuten-Zyklus, Abbau, Zerstörung, verbundene Clients und die vollständige Produktions-Modliste wurden dabei nicht geprüft.

Die erweiterte Diagnose protokolliert zusätzlich Schadenserlaubnis, Hierarchieparent, Laden in diesem Lauf und Beobachtungsdauer seit Initialisierung. Diese Dauer ist nicht das Gesamtalter der Werkbank. `inActiveFlagRange` verwendet die aktiven Refresher-Positionen der Mission und denselben 3D-Abstand `< REFRESHER_RADIUS` wie die Vanilla-Flaggenanzeige; `-1` bedeutet nicht verfügbar, `0` außerhalb und `1` innerhalb. Dazu kommen Signal-Eignung, nächste aktive Position/Entfernung und rohe CE-Globalwerte. Das ist kein Nachweis einer tatsächlich erfolgten Lebensdauerauffrischung und keine Abfrage proprietärer Mod-Gebietsrechte. Keine aktive Position bedeutet Entfernung `-1`; der Positionswert ist dann nicht auszuwerten. Aufsteller und Abbauer werden bei ihren Aktionen mit Name und Identitäts-ID serverseitig protokolliert. Die Werkbank speichert keinen Besitzer: `owner=not_tracked` bedeutet ausdrücklich unbekannt, nicht besitzerlos. Der Aufsteller ist kein verifizierter aktueller Eigentümer; bei Admin-Spawns oder alten Objekten kann auch er unbekannt sein. Es werden keine neuen Felder in die native Persistenz geschrieben. Vor Weitergabe der Logs Spielernamen, IDs und Standorte entfernen.

Ein isolierter Server-Test auf `1.30.164484` prüfte die erweiterte Diagnose mit injizierten Missionspositionen: fehlende/ leere Liste, Positionen in 59 m und 60,1 m Entfernung sowie außerhalb liegende vertikale Distanz. Auch Laden eines bestehenden Testobjekts, rohe CE-Werte und unbekannter Akteur wurden protokolliert; der Server beendete sich regulär ohne Scriptfehler. Echte Flaggen, Spieleridentitäten und proprietäre Gebiets-/Besitzsysteme waren nicht Teil dieses Tests.

Die Diagnose enthält außerdem absolute/maximale globale HP und den Ruiniert-Status. `forceFarBubbleConfig` zeigt den aus der Klassenkonfiguration ausgelesenen Wert, `not_defined` einen fehlenden Eintrag. `networkRangeNearRaw` und `networkRangeFarRaw` stammen aus `ServerConfigGetInt`; dessen Rückgabe `0` kann auch einen nicht gefundenen Eintrag bedeuten und ist keine Bestätigung einer effektiven Null-Reichweite. Engine-Standardwerte und ein zur Laufzeit gesetztes `ForceFarBubble` sind damit nicht verlässlich auslesbar; `runtimeFarBubble=unavailable` macht diese Grenze ausdrücklich sichtbar. Die Diagnose verändert weder Schadenserlaubnis noch Netzwerkreichweite.

Der finale Dev.18-PBO wurde isoliert auf `1.30.164484` getestet: Die Werkbank meldete 100/100 globale HP und nach kontrollierter Teständerung 50/100 HP. Die vorgegebenen Netzwerkwerte 550/1200 wurden korrekt ausgelesen; bei späten Shutdown-Speicheraufrufen lieferte die API bereits 0/0. Flaggen-Testfälle, Ladezustand, Snapshots und Speicheraufrufe bestanden ohne Scriptfehler; der Server beendete sich regulär. Die isolierte Umgebung enthält weiterhin Asset-/Animationswarnungen und ersetzt keinen Mehrspielertest mit der Server-Modliste. Der gemessene HP-Wert ist kein Nachweis für die effektiven Werte auf dem entfernten Server oder für die Ursache des Verschwindens.

```xml
<type name="DZR_CR_Workbench">
    <nominal>0</nominal>
    <lifetime>3888000</lifetime>
    <restock>0</restock>
    <min>0</min>
    <quantmin>-1</quantmin>
    <quantmax>-1</quantmax>
    <cost>100</cost>
    <flags count_in_cargo="0" count_in_hoarder="0" count_in_map="1" count_in_player="0" crafted="0" deloot="0"/>
</type>
<type name="DZR_CR_WorkbenchKit">
    <nominal>0</nominal>
    <lifetime>3888000</lifetime>
    <restock>0</restock>
    <min>0</min>
    <quantmin>-1</quantmin>
    <quantmax>-1</quantmax>
    <cost>100</cost>
    <flags count_in_cargo="0" count_in_hoarder="0" count_in_map="1" count_in_player="0" crafted="0" deloot="0"/>
</type>
<type name="DZR_CR_FirewoodStorage">
    <nominal>0</nominal>
    <lifetime>3888000</lifetime>
    <restock>0</restock>
    <min>0</min>
    <quantmin>-1</quantmin>
    <quantmax>-1</quantmax>
    <cost>100</cost>
    <flags count_in_cargo="0" count_in_hoarder="0" count_in_map="0" count_in_player="0" crafted="0" deloot="0"/>
</type>
```

Das Holzlager wird automatisch als Anbau erzeugt und nicht als eigenständiger Loot verteilt. In einem isolierten Test auf DayZ-Server `1.30.164484` blieb eine ausgestattete Werkbank einschließlich verschachtelter Inhalte erhalten. Ihre zuvor auf 1.200 Sekunden reduzierte Lebensdauer blieb ohne Reset nach einem Neustart bei 1.200 Sekunden und wurde mit dem Reset auf den konfigurierten Wert von 3.888.000 Sekunden gesetzt. Der Test erfolgte ohne vollständige Produktions-Modliste und ohne verbundenen Client. Die Ursache des auf einem anderen Server gemeldeten Verschwindens ist damit nicht geklärt; vor Änderungen an dessen Economy oder Modversion sollten die Serverdaten gesichert werden.

Am 25.11.2026 kompilierte ein Dev-Build auf einem isolierten DayZ-Server `1.30.164289.70`. Serverseitige Prüfungen bestätigten die Cargo-Größe 10 × 50, das Einlagern eines Gegenstands, die Abbausperre bei gefülltem Cargo, die Erstellung des Kits und die direkte Werkbankerzeugung einschließlich Zustandsübertragung und Schutz gegen doppelte Erzeugung. Diese Prüfungen riefen Methoden direkt auf.

Beim anschließenden Spieltest auf dem UDR-Testserver konnte der Betreiber das Kit per Admin-Tool erzeugen und aufstellen, auf das Inventar zugreifen und die Werkbank mit einem Schraubendreher abbauen; dabei erschien das Kit wieder. Die verwendete Abbauanimation wirkte wie Schlagen statt Schrauben und wurde danach auf die Vanilla-Interaktionsanimation umgestellt; diese Änderung ist noch nicht im Spiel geprüft. Das Einlagern im Client, Mehrspieler und Persistenz nach Neustart sind weiterhin offen.

Am 27.11.2026 kompilierte ein separater Test-Build mit den Lagerplätzen auf DayZ-Server `1.30.164289.70`. Serverseitige Prüfungen umfassten beispielhafte Gegenstandsfilter, gefüllte und leere Magazine, vorbefüllte Kisten und die Erstellung aller vier Anbauten. Sie ersetzen keinen Spieltest: Bedienung und Darstellung im Client, Synchronisation, Umgehungsmöglichkeiten, Fremdmod-Gegenstände und Persistenz nach Neustart sind noch zu prüfen.

Ein weiterer isolierter Test-Build vom 27.11.2026 prüfte auf demselben Server-Build die Registrierung der 31 verwendeten Proxytypen, das serverseitige Anbringen aller 26 HP-Gegenstandstypen, das Holzlager und Anzünd- sowie Abbaubedingungen des roten Feuerfasses. Die Prüfungen riefen Methoden direkt auf; Sichtbarkeit, Positionen, Interaktion, Feuer, Multiplayer und Persistenz wurden damit nicht im Client getestet.

Ein späterer isolierter Test prüfte zusätzlich die automatische Erstellung und Entfernung des Holzlagers, die Sperre bei eingelagertem Holz und die Bedingung der neuen Feuerzeugaktion serverseitig. Auch diese Prüfungen ersetzen keinen Client- oder Neustarttest.

Die Öffnungs- und Zugriffssperre wurde ebenfalls auf dem isolierten Server geprüft, einschließlich Cargo-Transfers und verschachtelter Behälter. Die tatsächliche Bedienung und Synchronisierung im Client und Mehrspielerbetrieb sowie das Verhalten nach einem Neustart müssen noch im Spiel getestet werden.

Ein isolierter Server-Test prüfte die drei Topfplätze und die Fassfilter einschließlich vorhandener unzulässiger Anbauten. In allen drei Töpfen wurde Kochfortschritt mit für den Test vorgewärmten Zutaten festgestellt. Ein vollständiger Spieltest einschließlich Bedienung, normalem Aufheizen und Persistenz steht aus.

Ein weiterer isolierter Test prüfte die Fassaktionen und die Holzlager-Füllstufen bei Einfügen, Mengenänderung und Entfernen von Brennholz. Das Holzlagermodell referenziert für seine vier Füllstufen das Vanilla-Brennholzmodell über Proxys. Deren Darstellung, Position und Animation sowie die Netzwerksynchronisierung müssen noch im Client und nach einem Neustart geprüft werden.

Die Werkbank- und Kitmodelle, HP-Gerätemodelle und Werkzeug-Proxys sowie ihre Texturen und Materialien stammen aus [HP Crafter Workbench von HIOH4IK](https://steamcommunity.com/sharedfiles/filedetails/?id=3133007745) und wurden für dieses Modul bearbeitet. Das Brennholzlager ist ein eigenes Modell; die Fass- und Kisten-Proxys referenzieren Vanilla-Modelle. Für Bestandteile Dritter gelten deren jeweilige Rechte und Nutzungsbedingungen.

## Aktueller Stand

Der Entwicklungsstand der Mod ist mit `0.2.0-dev.19` versioniert; das Crafting-Recycling-Modul trägt `0.1.0-dev.19`. Der stabile Release-Stand bleibt `0.1.1`. Die Kompostierung hat Version `0.1.1`, Verpackungsrecycling und Discord-Chatweiterleitung jeweils `0.1.0`; geplante Module haben noch keine Version. Die Modulversionen sind unabhängig von den `ConfigVersion`-Werten der JSON-Dateien.

Der aktuelle Release-PBO wurde mit DayZ Tools gebaut und auf seinen Inhalt geprüft (19 Einträge, darunter 15 Enforce-Scriptdateien). Am 22.11.2026 wurde derselbe PBO mit DayZ Server 1.30.164289.70 gestartet: Game-, World- und Mission-Scripts kompilierten und die Modulkonfigurationen wurden initialisiert. Die Signatur wurde mit dem beiliegenden öffentlichen Schlüssel geprüft. Der Server-Compile verwendete neue Standardkonfigurationen ohne CookZ; die Discord-Weiterleitung war deaktiviert. Der Betreiber bestätigte, dass die aktuellen Verpackungszeiten und Verschleißwerte während der Spieltests abgestimmt wurden. Die Discord-Weiterleitung wurde mit `*p2p`, `*AC` und Catchall im Spiel auf einem lokalen Vanilla-Testserver erfolgreich geprüft.

Für Version `0.1.1-rc.4` wurden zusätzlich serverseitige Rezeptprüfungen für Kompostierung und Verpackungsrecycling mit CookZ automatisiert ausgeführt. Diese prüfen die Rezeptpläne, ersetzen aber keine Spieleraktionen oder Messungen von Wasserverbrauch und Verschleiß.

Weitere historische Spieltests ergaben:

- **Kompostierung:** Schaufel, Feldschaufel und Mistgabel funktionieren. Bei einem getesteten Abbruch wurden keine Zutaten verbraucht. Wasserverbrauch und Schäden an Werkzeug und Fass wurden dabei nicht überprüft.
- **Verpackungsrecycling:** Die Aktion war mit allen unterstützten Werkzeugen aufrufbar. Mit Brecheisen und Besen wurden Durchgänge mit jeweils einer vollen geöffneten Box und dann einer vollen geöffneten Dose sowie vier geöffneten Dosen und Boxen getestet; die Ausgabe war korrekt. Die Tests erfolgten ohne Fett und Innereien. Wasser wurde verbraucht; die genaue Menge konnte anhand der Prozentanzeige im Spiel nicht überprüft werden.

Diese älteren Einzelnotizen dokumentieren nicht sämtliche Messungen und Grenzfälle der späteren Spieltests. Der Abschlussstatus und das Balancing beruhen auf der Bewertung des Betreibers; die historischen Angaben werden nicht nachträglich um nicht dokumentierte Messergebnisse ergänzt.

## Module, Konfiguration und Rezepte

Kompostierung, Verpackungsrecycling und die Discord-Chatweiterleitung sind voneinander unabhängige Module mit separaten Profilkonfigurationen:

- `$profile:DayZRecycling26/Composting.json` – Kompostierung, standardmäßig aktiviert.
- `$profile:DayZRecycling26/PackagingRecycling.json` – Verpackungsrecycling, standardmäßig deaktiviert.
- `$profile:DZ_IgC_DC_spy/DiscordChat.json` – Discord-Chatweiterleitung (In-Game-Chat), standardmäßig deaktiviert.

Der Server legt alle drei Konfigurationsdateien beim ersten Start mit Standardwerten an. In den serverseitig erzeugten Dateien können die Schalter als `1` (ein) und `0` (aus) dargestellt werden. Ungültige Konfigurationen deaktivieren nur das betroffene Modul; Änderungen erfordern einen Serverneustart. Die `Vanilla_rezepte`- und `CookZ_rezepte`-Schalter wählen die jeweiligen Listen getrennt. `WearEnabled` schaltet den Verschleiß des betreffenden Moduls ein oder aus. Die Rezeptdateien sind in `Source/Scripts/3_Game/DayZRecycling26/Composting/` und `.../PackagingRecycling/` getrennt organisiert. Konfigurations- und Aktionsdaten werden getrennt an Clients synchronisiert; alle Discord-Webhook-URLs bleiben ausschließlich serverseitig.

Die zentralen Standardwerte sind `ConfigVersion: 4`, `Enabled: true`, `Vanilla_rezepte: true`, `CookZ_rezepte: false` und `WearEnabled: true` für Kompostierung sowie `Enabled: false`, `Vanilla_rezepte: true`, `CookZ_rezepte: true`, `WearEnabled: true` für Verpackungsrecycling. Die Kompostierung migriert vorhandene Konfigurationen der Versionen 1, 2 und 3 beim Serverstart automatisch auf Version 4. Zutaten-, Ausgabeklassen, Rezeptparameter und Basis-Erträge des Komposters sind im Script festgelegt. Alle Werkzeug- und Fassverschleißwerte sind separate trockene/nasse HP-Schadenspunkte in `Composting.json`; das Verpackungsmodul nutzt werkzeugspezifische Verschleißwerte (`CrowbarWear`, `CrowbarBarrelWear`, `BroomWear`, `BroomBarrelWear`, `BroomBirchWear`, `BroomBirchBarrelWear`). Bei neu erstellten Verpackungskonfigurationen beträgt der Werkzeugverschleiß 25 HP für die Crowbar und 10 HP für beide Besen; vorhandene Konfigurationen behalten ihre Werte. Die Action-Durchführungszeiten sind pro Werkzeug hardcodiert (Crowbar: 180s, Broom/Broom_Birch: 90s).

### Discord-Chatweiterleitung (`DZ_IgC_DC_spy`)

Das optionale Modul leitet Chatnachrichten an bis zu drei unabhängige Discord-Kanäle weiter. Jeder Kanal hat seinen eigenen Webhook und kann separat aktiviert werden:

1. **Player To Player** (`*p2p`): Nachrichten mit dem Präfix `*p2p`, bestimmt für Spieler-zu-Spieler-Kommunikation.
2. **Admin Call** (`*AC`): Nachrichten mit dem Präfix `*AC`, für Administrator-Anrufe und wichtige Ankündigungen.
3. **Catchall**: Alle restlichen Nachrichten ohne Präfix-Filterung, die nicht in die ersten beiden Kategorien fallen.

Jeder Kanal wird in der Konfiguration separat aktiviert und deaktiviert. Die Webhooks sind geheim und werden ausschließlich serverseitig gespeichert, nicht an Clients synchronisiert. Nachrichten bleiben im DayZ-Chat sichtbar; die Präfixe werden vor dem Versand an Discord entfernt. Der Server prüft Absender, Präfix und Nachrichtenlänge und begrenzt die Weiterleitungsrate.

Die Discord-JSON-Datei bleibt absichtlich frei von Kommentaren, damit sie gültig bleibt. Ihre Struktur:

| Feld | Standard | Erklärung |
|---|---|---|
| `ConfigVersion` | `1` | Versionsnummer des Konfigurationsformats. |
| `PlayerToPlayer.Enabled` | `false` | Aktiviert den Player-to-Player-Kanal; erforderlich ist eine gültige `PlayerToPlayer.WebhookUrl`. |
| `PlayerToPlayer.Prefix` | `*p2p` | Nachrichten müssen damit beginnen; der Präfix wird entfernt, bevor sie zu Discord gesendet werden. |
| `PlayerToPlayer.WebhookUrl` | leer | Discord-Incoming-Webhook-URL für Player-to-Player-Chat. Geheim halten. |
| `AdminCall.Enabled` | `false` | Aktiviert den Admin-Call-Kanal; erforderlich ist eine gültige `AdminCall.WebhookUrl`. |
| `AdminCall.Prefix` | `*AC` | Nachrichten müssen damit beginnen; der Präfix wird entfernt. |
| `AdminCall.WebhookUrl` | leer | Discord-Incoming-Webhook-URL für Admin-Calls. Geheim halten. |
| `Catchall.Enabled` | `false` | Aktiviert den Catchall-Kanal für alle nicht präfix-gefilterten Nachrichten; erforderlich ist eine gültige `Catchall.WebhookUrl`. |
| `Catchall.Prefix` | (leer) | Wird nicht verwendet; Catchall akzeptiert alle Nachrichten. |
| `Catchall.WebhookUrl` | leer | Discord-Incoming-Webhook-URL für Catchall-Chat. Geheim halten. |

Der Präfixvergleich erfolgt am Nachrichtenanfang; Leerzeichen vor dem Präfix werden nicht ignoriert. Pro Spieler wird höchstens eine Nachricht pro Sekunde weitergeleitet. Discord-Erwähnungen in Chattext werden nicht ausgelöst.

### Kompostierung

Im geöffneten Vanilla-Ölfass kann der Spieler mit einer `Shovel`, `FieldShovel` oder `Pitchfork` die Aktion **Kompostieren** starten. Zulässig sind ausschließlich konfigurierte Lebensmittelklassen, deren tatsächlicher Vanilla-Food-Stage `ROTTEN` oder `BURNED` ist. Benötigt werden ein `Lard` mit mindestens 25 % Quantity sowie entweder ein `Guts` oder zwei `SmallGuts`; ein einzelner `Bone`-Stapel ist optional. Jedes nicht zugelassene Cargo-Item oder Attachment blockiert das Rezept. Ertrag, Wasserverbrauch, Zutaten und Verschleiß bleiben über `Composting.json` einstellbar.

`Composting.json` wird als striktes JSON geladen und darf keine Inline-Kommentare enthalten. Die Erläuterungen zu den Feldern stehen deshalb hier:

| Feld | Standard | Erklärung |
|---|---:|---|
| `ConfigVersion` | `4` | Version des JSON-Schemas. Vorhandene Version-1-, Version-2- und Version-3-Konfigurationen werden beim Serverstart automatisch migriert. |
| `Enabled` | `true` | Aktiviert oder deaktiviert die Kompostierung. |
| `Vanilla_rezepte` | `true` | Aktiviert die Vanilla-Lebensmittel-Allowlist. |
| `CookZ_rezepte` | `false` | Schaltet die optionale CookZ-Liste ein. Sie ist derzeit nicht nutzbar, weil der Rotten-/Burned-Status nicht verlässlich geprüft werden kann. |
| `WearEnabled` | `true` | Schaltet Werkzeug- und Fassverschleiß gemeinsam ein oder aus. |
| `WaterRequiredMl` | `50000` | Wassermenge, ab der ein Durchgang als nass gilt. |
| `WaterConsumedMl` | `50000` | Wassermenge, die bei einem erfolgreichen nassen Durchgang verbraucht wird. Sie darf `WaterRequiredMl` nicht überschreiten. |

Verschleißwerte sind absolute HP-Schadenspunkte, keine Prozentsätze. Werkzeug und Fass haben je Werkzeug eigene trockene und nasse Werte:

| Werkzeug | Werkzeug trocken/nass (JSON-Felder; Standard-HP) | Fass trocken/nass (JSON-Felder; Standard-HP) |
|---|---|---|
| Schaufel | `ShovelWearDry` / `ShovelWearWet` (20 / 10) | `ShovelBarrelWearDry` / `ShovelBarrelWearWet` (25 / 12) |
| Feldschaufel | `FieldShovelWearDry` / `FieldShovelWearWet` (30 / 15) | `FieldShovelBarrelWearDry` / `FieldShovelBarrelWearWet` (25 / 12) |
| Mistgabel | `PitchforkWearDry` / `PitchforkWearWet` (5 / 2) | `PitchforkBarrelWearDry` / `PitchforkBarrelWearWet` (5 / 2) |

`WearEnabled` schaltet den gesamten Werkzeug- und Fassverschleiß ein oder aus. Jede Zahl kann unabhängig auf einen Wert zwischen 0 und 100000 HP gesetzt werden.

Nach Abzug der Rezeptzutaten und vorhandener Knochen gilt das hardcodierte Ziel von 95 % als Zielfüllung der verfügbaren Cargo-Fläche für den vollen Flächenertrag. Die Aktion ist ab der Hälfte dieses Ziels möglich, also standardmäßig ab 47,5 % der verbleibenden Cargo-Fläche. Der Flächenfaktor steigt bis zum Ziel linear und bleibt darüber bei 100 %. Der bisherige Faktor aus der Summe der aktuellen Lebensmittel-Quantities geteilt durch die Summe ihrer Maximal-Quantities und der Knochenabzug wirken weiterhin zusätzlich; nass und trocken behalten ihre jeweiligen Basis-Erträge.

CookZ-Kompostrezepte sind vorsorglich standardmäßig aus. CookZ hat in dieser Version keinen verifizierten Rotten-/Burned-Food-Stage-Prädikator. Wird `CookZ_rezepte` eingeschaltet, schlägt die CookZ-Rezeptvalidierung fehl und die Kompostierung wird deaktiviert, statt CookZ-Lebensmittel anhand von Quantity oder `CanDecay` fälschlich als verdorben zu behandeln. Der Erweiterungspunkt für einen künftig verifizierten Stage-Adapter befindet sich in `Composting/DZR26_CookZRezepte.c`.

### Verpackungsrecycling

Im geöffneten Ölfass kann der Spieler mit einem `Crowbar`, `Broom` oder `Broom_Birch` die Aktion **Verpackungen recyceln** starten. Das Verpackungsmodul setzt CookZ voraus und bleibt deaktiviert, wenn CookZ oder dessen leere Verpackungsklassen fehlen. Die Vanilla-Liste akzeptiert nur explizit aufgeführte geöffnete Dosen; jede Eingabe ergibt `CookZ_EmptyCan`. Bei aktivierter CookZ-Liste sind die verifizierten geöffneten CookZ-Boxen und -Dosen zugelassen und ergeben `CookZ_EmptyBox` bzw. `CookZ_EmptyCan`. Nicht geöffnete Verpackungen, beliebige andere Fässer oder unbekannte Cargo-Items sind ungültig. Auch leere geöffnete Verpackungen können zurückgegeben werden. Für alle Verpackungen zusammen muss sich Wasser (`LIQUID_WATER`) im Fass befinden: benötigt und verbraucht wird die Summe ihrer `GetQuantityMax()`-Werte, also 100 % der maximalen Verpackungsmenge. Broom und Broom_Birch verursachen standardmäßig je 10 HP Werkzeug- und 5 HP Fassverschleiß und benötigen 90 Sekunden.

Sind keine `Lard`-/Innereien-Zutaten vorhanden, entstehen nur die leeren Verpackungen. Wenn Zutaten im Fass liegen, ist ausschließlich `Lard` plus entweder ein `Guts` oder genau zwei `SmallGuts` gültig; unvollständige oder gemischte Kombinationen blockieren die Aktion. Bei gültiger Kombination werden die Zutaten verbraucht und zusätzlich `GardenLime` in Höhe von aufgerundet der Hälfte der Summe der aktuellen Verpackungs-Quantities erzeugt. Größere Erträge werden auf mehrere Garden-Lime-Items zu höchstens 5000 g je Item verteilt. Crowbar- und Fassverschleiß sind unabhängig konfigurierbar.

Vor Verbrauch, Wasserabzug oder Verschleiß werden sämtliche Ausgaben angelegt. Schlägt eine Ausgabe fehl, werden bereits vorab angelegte Ausgaben entfernt und Zutaten, Wasser sowie Haltbarkeit bleiben unberührt.

## Geplante Erweiterungen

Die folgenden Funktionen sind Ideen für die weitere Entwicklung und noch nicht Bestandteil der aktuellen Implementierung. Umfang, Balancing und technische Umsetzung können sich im Laufe der Planung ändern.

### CookZ-Rezeptkompatibilität

Die CookZ-Kompostliste bleibt bis zu einem verlässlichen Rotten-/Burned-Stage-Prädikator unbenutzbar. Das Verpackungsmodul setzt CookZ auch für Vanilla-Dosen voraus, da alle Dosen mit `CookZ_EmptyCan` zurückgegeben werden. Die explizit geöffneten CookZ-Eingabetypen ergeben `CookZ_EmptyCan` oder `CookZ_EmptyBox`; beim Start werden die benötigten CookZ-Klassen geprüft und das Verpackungsmodul verweigert die Aktivierung, wenn CookZ fehlt.

### Werkbankrezepte: Munition und Schrott

Munitions- und Schrottverwertung gehören in `DZR_CR`: Munition und Schrott werden als Recyclingrezepte definiert und die gewonnenen Materialien können in Craftingrezepten wiederverwendet werden. Es wird dafür keine separaten Recyclingmodule geben. Die konkreten Rezeptlisten und Erträge müssen noch festgelegt und im Spiel ausbalanciert werden.

### Kompatibilität mit anderen Mods

Alle Recyclingbereiche sollen nach Möglichkeit erweiterbar und mit ausgewählten Fremdmods kompatibel sein. Zusätzliche Gegenstände und Rezepte sollen modular ergänzt werden können, ohne die Vanilla-Funktionen vorauszusetzen oder andere Mods unnötig zu beeinflussen. Welche Mods konkret unterstützt werden, wird zu einem späteren Zeitpunkt festgelegt.

### Custom Random Present

Das Present-System ist ein Konzept und **nicht Bestandteil der aktuellen Implementierung**. Vorgesehen ist eine optionale Present-Chance bei erfolgreicher Kompostierung. Die vollständige optionale Kombination aus 5 Regenwürmern, 20 Federn und 1 Papier soll eine 100-%-Chance auf höchstens ein zusätzliches Item geben. Bei Teilmengen soll die Chance vorläufig aus den konfigurierbaren Anteilen Papier 15 %, Regenwürmer 25 % und Federn 60 % berechnet werden; diese Werte müssen noch im Spiel balanciert werden.

Die möglichen Items sollen in häufige, seltene und sehr seltene Pools fallen. Als noch unverbindliche Testgewichte sind 80 %, 18 % und 2 % vorgesehen. Geplant sind ein Present-Hauptschalter in der Hauptkonfiguration und separate Present-Einstellungs-/Loot-Dateien für Vanilla und unterstützte Mod-Rezeptmodule. Die entsprechenden Dateien sollen nur geladen werden, wenn sowohl Presents als auch das zugehörige Rezeptmodul aktiviert sind.

Es wurden dafür noch keine Konfigurationsdateien, Klassen oder Scripts erstellt. Umsetzung und Tests erfolgen erst nach Abschluss der Konzept- und Balanceentscheidungen.

Zusätzliche Rezepte für Vanilla- und Mod-Gegenstände sollen in den Kategorien der Werkbank ergänzt werden können, ohne dafür separate Module vorauszusetzen.
