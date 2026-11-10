# Stringtable – Komposter

Die Datei [stringtable.csv](./stringtable.csv) enthält die lokalisierten Texte des Komposters. Die Skripte referenzieren die Schlüssel mit dem Präfix `#STR_`; DayZ zeigt die Übersetzung der eingestellten Spielsprache an.

## Einträge und Fundstellen

| Schlüssel | Bedeutung (Deutsch) | English text | Fundstelle im Skript |
|---|---|---|---|
| `STR_DZR26_ACTION_COMPOST` | Kompostieren | Compost | [`m_Text`](./Scripts/4_World/DayZRecycling26/DZR26_ActionCompostBarrel.c#L26) |
| `STR_DZR26_COMPOST_FAILED` | Kompostieren fehlgeschlagen. Prüfe Fass, Zutaten und Platz für das Produkt. | Composting failed. Check the barrel, ingredients and room for the product. | [`MessageStatus`](./Scripts/4_World/DayZRecycling26/DZR26_ActionCompostBarrel.c#L77) |
| `STR_DZR26_NO_OUTPUT_SPACE` | Kein Platz für den Gartenkalk. Zutaten und Wasser wurden nicht verbraucht. | There is no room for Garden Lime. Ingredients and water were not consumed. | [`MessageStatus`](./Scripts/4_World/DayZRecycling26/DZR26_CompostRecipe.c#L198) |


- Die Tabelle hat eine Kopfzeile mit 12 Sprachspalten und drei eindeutige Übersetzungsschlüssel.
- Alle drei Schlüssel werden in den oben aufgeführten Skriptstellen verwendet.
- Meldungstexte mit Kommas sind in Anführungszeichen eingeschlossen.
- Leerzeilen zwischen Einträgen sind entfernt, damit jede Datenzeile direkt auf die Kopfzeile folgt.
