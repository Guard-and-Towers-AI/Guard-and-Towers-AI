KI Vorlesung Realisierung der KI

1. Hauptprogramm einer KI für Schach
Folie
Check Spiellogik funktioniert wenn ein Spieler gewinnt geht das spiel noch weiter (need to be fixed).

KI:

Alhpa-Beta
-> 

Startzustand ist gegeben -> Für Baum Erstellung ein Array mit alle mögliche legale Züge speichern.
Frage: Wie tief soll die Suche erfolgen? Wie lange soll die KI nach nem Move evaluieren? 

MiniMax = Bottom-Up-Propagierung
Minimax mittels Tiefensuche unter Verwendung von alpha und beta
Baum ist noch nicht gegeben. Welchen Move soll die KI benutzen ohne den Baum zu kennen (randomize)?
Unrealistisch den ganzen Baum zu generieren

Wie erstelle ich die Heuristik also die Bewertung für die Auswahl des Zuges
Wächter sind nah am Ziel?
Wächter wird demnächst von Türmen geschlagen
Figurenpunktzahl wie bei Schach -> Soldat 1 (hohe von Turm -> Anzahl wird addiert), Wächter 99 
