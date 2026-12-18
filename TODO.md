# Piano di lavoro – Castaways

Ogni **task** dura circa **2 ore** e corrisponde a **un giorno di lavoro**.
I riferimenti tipo *(§4.5)* indicano la sezione della specifica (PDF).

Livelli di voto:
- 🟢 **Sufficiente**: necessario per passare
- 🟡 **Buono**
- 🔵 **Eccellente**

L'ordine è pensato per avere prima una **versione base giocabile** e poi aggiungere il resto.

---

## Riepilogo ore

| Fase | Task | Ore |
|---|---|---|
| 0. Menu principale ✅ | 5 | ~8 (fatto) |
| 1. Strutture dati e nuova partita | 3 | 6 |
| 2. Mappa | 3 | 6 |
| 3. Camp Menu e ciclo dei giorni | 4 | 8 |
| 4. Spedizioni ed eventi | 6 | 12 |
| 5. Luoghi speciali | 2 | 4 |
| 6. Missione finale | 2 | 4 |
| 7. Workshop e Cheats | 2 | 4 |
| 8. Qualità, test e consegna | 6 | 12 |
| **Totale da fare** | **28** | **56 ore** |
| Margine imprevisti (bug, dubbi, ~20%) | | +12 ore |
| **Stima realistica** | | **~68 ore** (più le ~8 già fatte) |

A **2 ore al giorno** sono circa **28 giorni di lavoro** (34 con il margine).

---

## Fase 0 – Menu principale ✅ (fatto)

- [x] `readLine`: lettura sicura di una riga
- [x] `readInt`: lettura di un numero con controllo dell'intervallo
- [x] Main Menu con New game / Credits / Quit e gestione input non validi
- [x] Riconoscimento SOS in Morse e opzione Cheats nascosta *(§3.2)*
- [x] Credits e Cheats Menu (struct `Settings`)

---

## Fase 1 – Strutture dati e nuova partita 🟢

### ✅ Giorno 1 – Definire le strutture dati
- [x] **`Castaway`**: `id` (numero univoco), `health`, puntatore `next` al prossimo castaway.
  > Consiglio: fare subito la **lista dinamica** (richiesta per Eccellente) invece di un array: costa poco di più e si evita di riscrivere tutto dopo.
- [x] **`Tile`** (casella della mappa): tipo di terreno (`char` o `enum`) e stato (nascosta / rivelata / visitata).
- [x] **`Game`** (stato della partita): giorno, Food, Water, Wood, Rope, i 3 oggetti chiave (Oil, Lens, Key), Fishing net e Cistern costruiti (sì/no), Spring scoperta (sì/no), la mappa `Tile map[9][9]`, la testa della lista dei castaway, il contatore `nextId` per i nomi, la combinazione del lucchetto.
- [x] Aggiungere le costanti: `MAP_SIZE 9`, `MAX_DAYS 30`, `MAX_STEPS 8`, …

### ✅ Giorno 2 – Funzioni della lista dei castaway
- [x] `addCastaway(game, health)`: crea un nodo con `malloc`, gli dà `id = nextId++`, lo aggiunge **in fondo** (serve l'ordine di arrivo per la fase Evening).
- [x] `removeCastaway(game, id)`: toglie un nodo dalla lista e fa `free`. Attenzione al caso "è il primo della lista".
- [x] `countCastaways(game)`: conta i nodi.
- [x] `findCastaway(game, id)`: restituisce il puntatore al castaway con quell'id, o `NULL`.
- [x] `freeTeam(game)`: libera tutta la lista a fine partita (niente memory leak).
- [x] Provare le funzioni con un piccolo test (aggiungo 4, ne tolgo 1, stampo).

### ✅ Giorno 3 – `newGame`
- [x] Crea una variabile `Game` e la inizializza usando `Settings` (castaway, salute, risorse).
- [x] Giorno = 1, nessun oggetto, nessuno strumento costruito.
- [x] Chiama la generazione della mappa (Fase 2).
- [x] Avvia il Camp Menu (Fase 3) e, quando la partita finisce, chiama `freeTeam`.

---

## Fase 2 – Mappa 🟢 *(§4.4)*

### ✅ Giorno 4 – Generazione di base
- [x] Funzione `rollDie()` che restituisce un numero da 1 a 6 con `rand() % 6 + 1` (da riusare ovunque).
- [x] Tutte le caselle del bordo sono Beach.
- [x] Camp al centro, `[4][4]`, già visitato.
- [x] Caselle interne: dado → 1–2 Forest, 3 Swamp, 4 Hill, 5 Spring, 6 Path.
- [x] Tutte le caselle partono **nascoste** (tranne il Camp).

### ✅ Giorno 5 – Luoghi speciali sulla mappa
- [x] **Shipwreck** e **Lighthouse** su due caselle del bordo scelte a caso, **diverse** tra loro.
- [x] **Coral Cave** e **Jaguar's Den** su caselle interne a distanza **≥ 3** dal Camp.
  > Distanza in passi = `abs(riga - 4) + abs(col - 4)`.
- [x] Non sovrascrivere mai Camp o altri luoghi speciali: si ripete l'estrazione finché la casella è libera.
- [x] Se non c'è nessuna Spring, trasformare in Spring una casella interna libera a caso.

### ✅ Giorno 6 – Stampa della mappa
- [x] Intestazione: `Island map - Day X` (e durante la spedizione: passi, nome e salute del castaway).
- [x] Numeri di colonna e di riga.
- [x] Nascosta → `?`, rivelata → lettera minuscola, visitata → maiuscola (`toupper` di `<ctype.h>`). Path: `-` rivelato, `=` visitato.
- [x] `#` nella posizione del castaway in spedizione.
- [x] Legenda sotto la mappa.
- [x] Opzione "mostra tutto" (servirà per il cheat *Reveal map* e per fare debug).

---

## Fase 3 – Camp Menu e ciclo dei giorni 🟢 *(§4, §4.1)*

### ✅ Giorno 7 – Camp Menu
- [x] Barra di stato: `Day 7 of 30 | Castaways alive: 4 | Food 6 | Water 3 | Wood 5 | Rope 1` e gli oggetti trovati.
- [x] Le 6 opzioni, lette con `readInt(…, 1, 6)`.
- [x] Le opzioni 1, 2, 3 passano alla fase Evening; le 4, 5, 6 no.
- [x] **Quit** *(§4.8)*: chiede conferma `[Yes/No]` e, se Yes, torna al Main Menu.

### ✅ Giorno 8 – Fase Evening
- [x] In ordine di arrivo, ogni castaway consuma 1 Food e 1 Water; per ogni risorsa mancante perde 2 di salute.
- [x] Le risorse non scendono mai sotto 0.
- [x] I castaway a 0 di salute muoiono e vengono tolti dalla lista (con messaggio).
- [x] Effetti degli strumenti: Fishing net +1 Food, Cistern +1 Water.
- [x] Giorno + 1.
- [x] **Game over** se la squadra è vuota ("Nobody survived the island.") o se finisce il giorno 30 ("The hurricane season has arrived…") → si torna al Main Menu.

### ✅ Giorno 9 – Gather e Rest *(§4.2)*
- [x] **Gather**: ogni castaway con salute ≥ 3 tira il dado (Tabella 1); +2 Water in più se è stata trovata una Spring.
- [x] **Rest**: ogni castaway +3 di salute, massimo 10.
- [x] Stampare cosa succede a ciascuno.

### ✅ Giorno 10 – Storehouse e Team, scelta del castaway
- [x] **Storehouse and Team**: salute di ogni castaway, risorse, oggetti e strumenti costruiti.
- [x] Funzione riutilizzabile `chooseCastaway(game, minHealth)`: mostra i castaway, fa scegliere per numero, rifiuta quelli con salute troppo bassa. Restituisce `NULL` se nessuno è valido (con messaggio).
  > Servirà per le spedizioni (salute ≥ 3) e per la Herbal infusion.

---

## Fase 4 – Spedizioni ed eventi 🟢 *(§4.5)*

### ✅ Giorno 11 – Movimento
- [x] Si sceglie un castaway con salute ≥ 3 (se non ce ne sono: messaggio e nessun giorno consumato).
- [x] Partenza dal Camp, massimo 8 passi.
- [x] Input `w a s d` per muoversi, `r` per tornare; qualsiasi altro input → errore, senza consumare il passo.
- [x] Non si può uscire dalla mappa (messaggio, passo non consumato).
- [x] Ristampare la mappa dopo ogni passo.
- [x] Alla fine dei passi o con `r`: "You return to the camp." e poi fase Evening.

### ✅ Giorno 12 – Visitare una casella
- [x] Funzione `visitTile(game, castaway, row, col)` che guarda il tipo di terreno e chiama l'evento giusto.
- [x] Una casella già visitata non fa niente (tranne luoghi speciali non completati e Lighthouse).
- [x] Dopo l'evento la casella diventa **visitata**.
- [x] Se il castaway arriva a 0 di salute: muore, viene tolto dalla lista e la spedizione finisce.

### ✅ Giorno 13 – Swamp, Spring, Hill
- [x] **Swamp**: dado, 1–2 sanguisughe −2 salute, altrimenti +1 Food.
- [x] **Spring**: +4 Water e `springFound = 1`.
- [x] **Hill**: rivela le 8 caselle intorno (attenzione ai bordi). Un Path rivelato dalla collina **non** rivela la sua catena.

### ✅ Giorno 14 – Path (rivelazione a catena)
- [x] Quando si visita un Path per la prima volta, si rivelano tutti i Path collegati in orizzontale/verticale, anche a catena.
- [x] Soluzione consigliata: funzione **ricorsiva** `revealPath(r, c)` che rivela la casella e richiama sé stessa sui 4 vicini che sono Path e non ancora rivelati.
- [x] Le caselle rivelate restano "rivelate", non "visitate": il loro evento avverrà quando ci si cammina sopra.

### ✅ Giorno 15 – Combattimento e Beach
- [x] Funzione generica `fight(castaway, nome, fatalBlow, damage)`: tira il dado finché o il dado > Fatal Blow (vittoria) o il castaway muore. Stampa ogni tiro come nell'esempio della specifica. Restituisce vittoria/sconfitta.
- [x] **Beach** (Tabella 4): Shells, Crabs +2 Food, Driftwood +2 Wood, Barrel +1 Rope +1 Food, Sharp rocks −(dado) salute, Another survivor → `addCastaway` con 6 di salute.

### ✅ Giorno 16 – Forest
- [x] **Forest** (Tabella 5): Fruit trees +2 Food, Fallen logs +3 Wood, Monkeys (moneta: scappano oppure −2 Food), Wild boar (combattimento 3/2, +4 Food), Snake (combattimento 3/3, +1 Wood), Thorny brambles −2 salute.
- [x] Testare tutti gli eventi con un seed fisso.

---

## Fase 5 – Luoghi speciali *(§4.6)*

### ✅ Giorno 17 – Shipwreck e Jaguar's Den 🟢
- [x] **Shipwreck**: −2 salute; se sopravvive, Lamp Oil + 3 Wood.
- [x] **Jaguar's Den**: `fight` con Fatal Blow 4 e Damage 4; se vince, Lighthouse Key + 4 Food.
- [x] Finché non è completato, il luogo ripete la sfida a ogni visita.
- [x] Quando si hanno tutti e 3 gli oggetti: "You have everything you need to relight the lighthouse!"

### ✅ Giorno 18 – Coral Cave 🟡🔵
- [x] Numero casuale tra 1 e 500.
- [x] Funzione **ricorsiva** `isTribonacci(n, a, b, c)` che controlla se `n` è nella sequenza 0, 0, 1, 1, 2, 4, 7, 13, … (ricorsiva = requisito Eccellente).
- [x] Domanda `[Yes/No]` con controllo dell'input.
- [x] Risposta giusta → Lighthouse Lens. Sbagliata → −3 salute e si riproverà con un altro numero.

---

## Fase 6 – Missione finale 🟢 *(§4.7)*

### ✅ Giorno 19 – Accesso al faro e lucchetto
- [x] Sulla casella Lighthouse: servono i 3 oggetti e almeno 10 Wood, altrimenti "Something is still missing…" e la spedizione continua.
- [x] Combinazione segreta di 4 cifre da 1 a 9, generata **una volta sola** e salvata in `Game` (resta uguale tra un tentativo e l'altro).
- [x] 8 tentativi; lettura di 4 cifre con controllo dell'input.
- [x] Contare cifre giuste al posto giusto e cifre giuste al posto sbagliato.
  > Attenzione alle **cifre ripetute**: prima si contano i giusti al posto giusto, poi per gli altri si usano dei contatori per cifra (1–9), così una cifra non viene contata due volte.

### ✅ Giorno 20 – Vittoria e sconfitta
- [x] Vittoria: "You have been rescued!…", con il giorno raggiunto e i castaway sopravvissuti, poi ritorno al Main Menu.
- [x] Tentativi finiti: −10 Wood, ritorno al camp, si potrà riprovare un altro giorno.
- [x] Verificare che a ogni fine partita (vittoria, game over, quit) la memoria venga liberata.

---

## Fase 7 – Workshop e Cheats 🟡

### Giorno 21 – Workshop *(§4.3)*
- [ ] Menu con i 4 oggetti, il costo e le risorse disponibili.
- [ ] Rope (2 Wood), Herbal infusion (2 Food, un castaway a scelta recupera dado salute, max 10), Fishing net (2 Wood + 2 Rope, unica), Cistern (4 Wood + 1 Rope, unica).
- [ ] Rifiuto con messaggio se le risorse non bastano o se l'oggetto unico è già costruito.
- [ ] Non consuma il giorno.

### Giorno 22 – Applicare i Cheats alla partita *(§3.2)*
- [ ] `newGame` usa davvero tutti i campi di `Settings` (numero e salute dei castaway, risorse).
- [ ] *Reveal map*: tutte le caselle rivelate all'inizio.
- [ ] *Unlock final mission*: i 3 oggetti assegnati e Lighthouse rivelato.
- [ ] Provare una partita con i cheat per arrivare subito alla missione finale.

---

## Fase 8 – Qualità, test e consegna

### Giorno 23 – Input non validi e casi limite 🟡
- [ ] Ripassare tutti gli input: lettere al posto di numeri, righe vuote, numeri fuori intervallo, `W` maiuscola, ecc.
- [ ] Ripassare le FAQ della specifica (§5) una per una e controllare che il gioco le rispetti.

### Giorno 24 – Partite di prova complete
- [ ] Giocare almeno una partita vinta, una persa per fame e una persa per il giorno 30.
- [ ] Annotare e correggere i bug trovati.

### Giorno 25 – Dividere il codice in più file e Makefile
- [ ] Esempio: `main.c`, `menu.c/h`, `team.c/h`, `map.c/h`, `expedition.c/h`, `camp.c/h`, `utils.c/h` (input e dadi).
- [ ] Prototipi e `struct` negli `.h`, con le *include guard* (`#ifndef … #define … #endif`).
- [ ] `Makefile` con `gcc -std=c99 -Wall -Wextra`.

### Giorno 26 – Portabilità e memoria
- [ ] Compilare e provare su Linux (Ubuntu) e Windows.
- [ ] Zero warning con `-Wall -Wextra`.
- [ ] Controllo dei memory leak (es. `valgrind` su Linux).

### Giorno 27 – Documentazione Doxygen 🔵
- [ ] Commenti `/** @brief … @param … @return */` su ogni funzione, struct e file.
- [ ] Creare il `Doxyfile` (`doxygen -g`) e generare la documentazione in `docs/`.

### Giorno 28 – README e relazione
- [ ] Completare il README: comando di compilazione, struttura del progetto, autori.
- [ ] Relazione di **massimo 3 pagine**: struttura del progetto, divisione del lavoro, difficoltà incontrate. Va scritta da voi: la specifica vieta l'uso di AI.
- [ ] Preparare lo zip per Moodle: relazione + codice + documentazione.
