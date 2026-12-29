[English](README.md) | **Italiano**

# Programming Abstractions in C - soluzioni

Soluzioni alle domande di ripasso e agli esercizi di programmazione di
Eric S. Roberts, *Programming Abstractions in C: A Second Course in Computer
Science* (Addison-Wesley, 1997): tutti i 17 capitoli, compreso l'ultimo su Java.

Non abbiamo trovato in rete una raccolta completa di soluzioni per questo libro,
quindi qui tutto è stato scritto da zero: 427 risposte alle domande di ripasso
e 237 esercizi di programmazione. Il repository non riproduce il libro: i testi
degli esercizi sono descritti con parole nostre e per leggere gli originali
serve il libro.

## Contenuto

| Capitolo | Titolo | Domande di ripasso | Esercizi di programmazione |
|---|---|---|---|
| [1](ch01/README.md) | Panoramica dell'ANSI C | 28 | 12 |
| [2](ch02/README.md) | Tipi di dati in C | 34 | 16 |
| [3](ch03/README.md) | Librerie e interfacce | 38 | 13 |
| [4](ch04/README.md) | Introduzione alla ricorsione | 17 | 11 |
| [5](ch05/README.md) | Procedure ricorsive | 14 | 13 |
| [6](ch06/README.md) | Algoritmi di backtracking | 17 | 13 |
| [7](ch07/README.md) | Analisi degli algoritmi | 24 | 14 |
| [8](ch08/README.md) | Tipi di dati astratti | 19 | 16 |
| [9](ch09/README.md) | Efficienza e ADT | 23 | 13 |
| [10](ch10/README.md) | Strutture lineari | 16 | 12 |
| [11](ch11/README.md) | Tabelle dei simboli | 32 | 16 |
| [12](ch12/README.md) | Liste ricorsive | 16 | 14 |
| [13](ch13/README.md) | Alberi | 24 | 15 |
| [14](ch14/README.md) | Alberi di espressione | 26 | 16 |
| [15](ch15/README.md) | Insiemi | 37 | 14 |
| [16](ch16/README.md) | Grafi | 31 | 15 |
| [17](ch17/README.md) | Uno sguardo a Java | 31 | 14 |

Ogni cartella `chNN` contiene:

- `review-questions.md` - le risposte alle domande di ripasso;
- `exNN.c`, oppure una cartella `exNN/` quando la soluzione ha più file;
  `exNN.md` quando l'esercizio chiede una dimostrazione, una spiegazione o
  un'analisi;
- `README.md` - una riga per esercizio: che cosa chiede, i file, come è stato
  provato (in inglese);
- `Makefile` - compila tutti i programmi del capitolo.

I capitoli 1-16 sono in C e usano la libreria del libro, in `cslib/` (`genlib`,
`simpio`, `strlib`, `random`, `exception`, `graphics`). Dove un esercizio estende
un modulo del libro (scanner, pila, coda, buffer dell'editor, tabella dei
simboli, insieme, grafo...), il modulo è stato riscritto qui con i nomi
dell'interfaccia del libro; ogni cartella di capitolo è autonoma. Il capitolo 17
è in Java.

## Compilazione

Per i capitoli in C servono `gcc` e `make`:

```sh
make -C cslib        # crea cslib/libcs.a (avviene anche in automatico)
cd ch05 && make      # compila tutti i programmi del capitolo 5
make ex08            # oppure un solo programma a file singolo
```

Per il capitolo 17 serve un JDK: `cd ch17 && make` compila, `make test` esegue i
test.

## Come è stato verificato

- Ogni programma C compila con gcc 15 (MinGW, `-std=gnu99 -Wall`) senza errori
  né avvisi; tutti i 16 capitoli in C si compilano dai rispettivi Makefile.
- Ogni programma è stato eseguito: sull'esempio di esecuzione del libro quando
  c'è, su input normali e casi limite e, per le strutture dati, con test
  autoverificanti o casuali contro un modello di riferimento. I README dei
  capitoli dicono che cosa è stato eseguito.
- Il capitolo 17 compila con `javac -Xlint:all` su JDK 21 senza avvisi e i suoi
  test passano.

## Cose da sapere

- **Grafica.** `cslib/graphics.c` scrive un file PostScript, `graphics.ps`,
  invece di aprire una finestra. Gli esercizi di grafica sono stati controllati
  leggendo le coordinate in quel file, non guardando un'immagine.
- **Input.** `GetInteger`/`GetReal` della libreria ripetono la richiesta
  all'infinito quando l'input finisce: l'input passato con una pipe deve
  contenere tutti i valori che il programma chiede.
- **Java.** Le applet non funzionano più sui JDK attuali. Le "applet" del
  capitolo 17 sono pannelli AWT con un `main` che apre una finestra, e usano i
  listener al posto del modello di eventi del 1997. Logica e disegno sono stati
  provati senza mostrare finestre; niente è stato provato con un mouse vero.
- **Elenco di parole.** `ch08/words.txt` è la lista ENABLE, di pubblico dominio
  (172.823 parole), usata dagli esercizi sul lessico del capitolo 8.
- **Piattaforma.** Tutto è stato compilato ed eseguito solo su Windows (`long`
  a 32 bit).
- **Limiti.** Sono soluzioni nostre, non quelle dell'editore; alcune figure
  della scansione del libro erano poco leggibili (lo segnalano i README dei
  capitoli interessati). Le dimostrazioni e le risposte scritte non sono state
  riviste da un secondo lettore.

## Crediti e licenza

La libreria in `cslib/` è la libreria di Eric Roberts per i suoi due libri sul
C, nella versione mantenuta in
[xuehao/Roberts.CS1.C](https://github.com/xuehao/Roberts.CS1.C) (GPL-3.0). Questo
repository è distribuito con la stessa licenza; vedi `LICENSE`.
