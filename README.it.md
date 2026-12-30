[English](README.md) | **Italiano**

# Programming Abstractions in C - soluzioni

<img src="images/cover.jpg" alt="Copertina di Programming Abstractions in C" width="220" align="right">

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
simboli, insieme, grafo...), il modulo è stato scritto qui da zero, con una
sua implementazione dietro i nomi dell'interfaccia del libro; ogni cartella di capitolo è autonoma. Il capitolo 17
è in Java.

## Galleria

Immagini prodotte da alcune delle soluzioni (ricavate dall'output dei programmi stessi).

| | | |
|---|---|---|
| ![Fractal coastline](images/ch05-coastline.png)<br>Linea di costa frattale - [ch05/ex12.c](ch05/ex12.c) | ![Recursive tree](images/ch05-tree.png)<br>Albero ricorsivo - [ch05/ex13.c](ch05/ex13.c) | ![Ruler](images/ch05-ruler.png)<br>Righello - [ch05/ex11.c](ch05/ex11.c) |
| ![Solved maze](images/ch06-maze.png)<br>Labirinto con il percorso di soluzione - [ch06/ex05.c](ch06/ex05.c) | ![Plot of sin](images/ch11-plot.png)<br>Grafico di sin(x) - [ch11/ex09.c](ch11/ex09.c) | ![Binary search tree](images/ch13-bst.png)<br>Diagramma di un albero binario di ricerca - [ch13/ex10](ch13/ex10) |
| ![House](images/ch17-house.png)<br>Casa - [ch17/ex05](ch17/ex05) | ![Rainbow](images/ch17-rainbow.png)<br>Arcobaleno - [ch17/ex06](ch17/ex06) | ![Koch snowflake](images/ch17-snowflake.png)<br>Fiocco di neve di Koch - [ch17/ex09](ch17/ex09) |
| ![Random maze](images/ch17-maze.png)<br>Generatore casuale di labirinti - [ch17/ex14](ch17/ex14) | | |

La maggior parte dei programmi lavora sulla console. Tre esecuzioni reali (30 dicembre 2026, MinGW gcc 15.2 e JDK 21):

| | | |
|---|---|---|
| <img src="images/ch06-queens-knight.png" alt="Output su console: otto regine disposte su una scacchiera e un giro del cavallo sulle 64 caselle" width="330"><br>Backtracking: le otto regine ([ch06/ex08.c](ch06/ex08.c)) e un giro del cavallo ([ch06/ex07.c](ch06/ex07.c)) | <img src="images/ch14-basic.png" alt="Sessione con l'interprete BASIC minimale: un programma che calcola il fattoriale di 5 viene scritto, eseguito ed elencato" width="290"><br>L'interprete BASIC minimale di [ch14/ex16](ch14/ex16) alle prese con un piccolo programma per il fattoriale | <img src="images/ch17-tests.png" alt="I programmi di test dei 14 esercizi del capitolo 17, ognuno termina con la riga All tests passed" width="290"><br>`make test` in `ch17`: il programma di test di ciascuno dei 14 esercizi in Java (solo le righe di riepilogo) |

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
- Dopo la stesura, ogni capitolo è stato rivisto una seconda volta sul libro,
  in modo indipendente da chi l'aveva scritto: risposte e soluzioni rilette
  sulle pagine, programmi rieseguiti e quelli non banali riprovati con nuovi
  controlli. Gli errori trovati sono stati corretti.
- Un ultimo passaggio ha confrontato il codice con i listati del libro e ha
  sostituito con implementazioni indipendenti tutto ciò che li seguiva troppo da
  vicino (soprattutto i moduli di supporto); ogni sostituzione è stata
  verificata eseguendo il vecchio e il nuovo programma sugli stessi input e
  confrontando l'output.

## Cose da sapere

- **Copertina.** L'immagine di copertina è una piccola riproduzione della copertina del libro, mostrata solo per identificarlo; appartiene all'editore e non rientra nella licenza di questo repository.
- **Grafica.** `cslib/graphics.c` scrive un file PostScript, `graphics.ps`,
  invece di aprire una finestra. Gli esercizi di grafica sono stati controllati
  leggendo le coordinate in quel file; le immagini della galleria sono ricavate
  da lì.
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
  capitoli interessati). Resta vicino al libro ciò che gli esercizi stessi
  prescrivono: nomi e prototipi delle interfacce, i messaggi e l'output delle
  esecuzioni di esempio e poche funzioni molto brevi. Alcuni messaggi d'errore
  sono diversi da quelli del libro.

## Crediti e licenza

La libreria in `cslib/` è la libreria di Eric Roberts per i suoi due libri sul
C, nella versione mantenuta in
[xuehao/Roberts.CS1.C](https://github.com/xuehao/Roberts.CS1.C) (GPL-3.0). Questo
repository è distribuito con la stessa licenza; vedi `LICENSE`.
