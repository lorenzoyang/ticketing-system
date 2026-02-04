# Relazione progetto Sistemi Operativi

- Stefano **Di Bona**, 7137009, stefano.dibona@edu.unifi.it
- Lorenzo **Yang**, 7136074, lorenzo.yang@edu.unifi.it
- Data di consegna: 04/02/2026

## Istruzioni per la compilazione e l'esecuzione

Il progetto è stato sviluppato in linguaggio `C` ed è pensato per essere compilato ed eseguito in ambiente Linux/Unix. La compilazione è gestita tramite il `Makefile`, che automatizza la generazione degli eseguibili e la gestione delle dipendenze.

### Requisiti

Per la corretta compilazione ed esecuzione del progetto sono necessari:
- un compilatore gcc compatibile con lo standard C99
- il comando make
- un sistema operativo Linux (o ambiente equivalente)

### Compilazione

Per compilare l’intero progetto da zero è sufficiente posizionarsi nella directory principale (dove si trova il `Makefile`) ed eseguire:
```bash
make rebuild
```
In caso di modifiche al solo codice sorgente (.c/.h) è invece sufficiente eseguire:
```bash
make
```

Il comando produce due eseguibili all’interno della directory `build/`:
- `serverapp` – eseguibile del server
- `clientapp` – eseguibile del client

Durante la compilazione vengono utilizzati i seguenti flag principali:
- `-Wall -Wextra` per l’abilitazione dei warning
- `-std=c99` per garantire la conformità allo standard C99
- directory di inclusione per i file header comuni e per la libreria `cJSON`

Il `Makefile` gestisce automaticamente anche la ricompilazione dei soli file modificati e le dipendenze sugli header.

### Esecuzione del progetto

Prima di avviare i client è necessario eseguire il server.

Il server può essere avviato con il comando:
```bash
make run-server
```
In alternativa, è possibile eseguire direttamente l’eseguibile:
```bash
./build/serverapp
```

Una volta avviato il server, uno o più client possono essere eseguiti in terminali separati tramite:
```bash
make run-client
```
oppure direttamente:
```bash
./build/clientapp
```
Il client si connette al server e presenta un menu interattivo che consente di inviare, consultare e (se autenticati come agenti) modificare i ticket.

#### Pulizia e ricompilazione

Per rimuovere tutti i file generati dalla compilazione è disponibile il comando:
```bash
make clean
```

### Dati iniziali e ambiente di test

Per facilitare le attività di testing, debug e verifica funzionale, è stata predisposta la cartella `data/`, contenente sia dati di esempio sia strumenti per la loro rigenerazione automatica.

In particolare, la cartella include:
- `data/users.json`, che contiene un insieme di utenti di prova con credenziali semplici (username u1–u6 e password p1–p6). Gli utenti `u5` e `u6` sono configurati come agenti di supporto, mentre i restanti utenti sono utenti standard.
- `data/tickets.json`, che contiene un insieme di ticket iniziali, con campi coerenti con le strutture dati del progetto (id, title, description, creation_date, priority, status, assignee, creator).
- `data/seed_data.c`, un programma di inizializzazione che genera i file JSON utilizzando le stesse strutture e funzioni del progetto, garantendo coerenza con la logica applicativa e con il formato di serializzazione.
- `data/run_seed_data.sh`, uno script che compila ed esegue il programma di seed, consentendo di rigenerare in modo deterministico i dati iniziali all’interno della cartella `data/`.

Questo approccio consente di disporre di un ambiente di test riproducibile, con dati consistenti e facilmente rigenerabili, riducendo il rischio di errori dovuti a file di input non allineati con l’implementazione.

## Progettazione e implementazione

> **Nota terminologica:** nel seguito indicheremo la coppia di file `.c` e `.h` come *modulo*, una sottocartella contenente più moduli come *componente* e la cartella che contiene più componenti come *progetto*.

Il progetto implementa un sistema di *ticketing* (Help Desk) per la gestione di richieste di supporto. Il software è sviluppato in linguaggio C e utilizza socket TCP (`AF_INET`). La comunicazione avviene su rete IP, dove le entità coinvolte sono identificate dalla coppia indirizzo IP e porta TCP. Per semplicità di test e sviluppo è stato utilizzato l'indirizzo di loopback `127.0.0.1`.

L'architettura segue il modello client-server ed è organizzata in tre componenti principali:

* **Client:** gestisce l'interazione con l'utente tramite un'interfaccia a riga di comando (CLI), raccoglie le richieste e le invia al server.
* **Server:** riceve le richieste dai client, le elabora e gestisce la persistenza e la manipolazione dei dati dei ticket.
* **Common:** contiene le strutture dati condivise, le funzioni di serializzazione/deserializzazione JSON e altre utility comuni.

Sebbene i tre componenti appartengano allo stesso progetto logico, la compilazione è mirata alla produzione di due eseguibili distinti: `clientapp` e `serverapp`. In particolare:

* L'eseguibile **clientapp** viene ottenuto compilando il codice della cartella `client` insieme a quello della cartella `common`.
* L'eseguibile **serverapp** viene ottenuto compilando il codice della cartella `server` insieme a quello della cartella `common`.

> **Scelte progettuali:** questa organizzazione facilita la gestione del codice e la separazione delle responsabilità (Separation of Concerns), mantenendo al tempo stesso una condivisione efficace delle risorse comuni, senza introdurre librerie dinamiche separate che avrebbero reso il processo di compilazione inutilmente più complesso per un progetto di queste dimensioni.

La comunicazione tra client e server avviene tramite socket TCP. Il server si pone in ascolto su una porta specifica (ad esempio 8080) e il client avvia la connessione per inviare le richieste. Per il payload dei messaggi è stato scelto il formato **JSON**.

> **Scelte progettuali:** l'utilizzo del formato JSON rende i messaggi facilmente leggibili e semplifica le operazioni di debug e parsing, evitando la complessità di un protocollo binario o testuale proprietario.

Il flusso di esecuzione del sistema è il seguente:

1. Il **server** viene avviato e si pone in ascolto delle connessioni in ingresso sulla porta specificata.
2. Il **client** viene avviato ed effettua la connessione al server: possono essere avviati più client in concorrenza; la correttezza della gestione delle richieste simultanee è responsabilità del server.
3. In seguito all'interazione con l'utente, il client genera una richiesta, la serializza in una stringa JSON e la invia al server.
4. Il server riceve la richiesta, la deserializza e la elabora in base al comando specificato.
5. Al termine dell'elaborazione, il server invia una risposta, anch'essa serializzata in JSON, al client.
6. Il client riceve la risposta, la deserializza e presenta il risultato all'utente.

### Componente Common

In questa componente risiedono le principali entità dati, come le strutture `Ticket` e `User`, le relative collezioni (liste di ticket e array di utenti) e le funzioni per la gestione del formato JSON, basate sulla libreria `cJSON`.

#### Modulo `result`

Per garantire una gestione degli errori più espressiva rispetto al classico ritorno di codici interi o `enum`, è stato implementato un meccanismo personalizzato. Un semplice codice di errore, infatti, non consente di restituire contemporaneamente un valore in caso di successo o un messaggio descrittivo in caso di fallimento.

È stata quindi definita una struttura generica `Result`, che incapsula:

* un valore booleano che indica il successo o il fallimento dell'operazione;
* un campo di tipo `Type` che rappresenta il valore di ritorno in caso di successo (non inizializzato in caso di errore);
* una stringa contenente un messaggio di dettaglio in caso di errore.

Poiché il tipo di ritorno (`Type`) varia a seconda della funzione (ad esempio un intero, una `struct User`, ecc.), è stata definita la macro `DEFINE_RESULT_TYPE`, che genera automaticamente le strutture `Result` specifiche per ciascun tipo con la convenzione di aggiungere `R` come prefisso (ad esempio `RUser` per `User` e `RTicket` per `Ticket`). Per le funzioni che non restituiscono valori è stata invece definita la struttura `RVoid`, contenente solo il flag di stato e il messaggio.

Sono state inoltre implementate alcune funzioni di utilità:

* `R##Type##_ok` e `R##Type##_err`, utilizzate come costruttori per facilitare la creazione dei risultati;
* `R##Type##_is_err`, per verificare rapidamente se un'operazione è terminata con errore.

Infine, per evitare la ripetizione di costrutti del tipo `if (result_is_err(result)) return result;`, è stata introdotta la macro `PROPAGATE_ERROR(result)`, che semplifica la propagazione degli errori verso il chiamante e migliora la leggibilità complessiva del codice.

#### Modulo `protocol`

Il modulo `protocol` astrae i dettagli di basso livello della comunicazione TCP e fornisce primitive utilizzate sia dal client sia dal server per risolvere due problematiche comuni.

1. **Invio e ricezione affidabile:** una singola chiamata a `read()` o `write()` non garantisce il trasferimento completo del buffer richiesto.

   * `send_all(socket_fd, buf, len)`: invia esattamente `len` byte, iterando la `write()` fino al completamento o a un errore, gestendo anche le interruzioni da segnali (`EINTR`).
   * `recv_all(socket_fd, buf, len)`: legge esattamente `len` byte, gestendo `EINTR` e distinguendo tra chiusura pulita della connessione ed EOF inatteso.

2. **Delimitazione dei messaggi (framing):** poiché TCP è uno stream di byte privo di confini di messaggio, è necessario introdurre un protocollo applicativo.

   * `send_with_size_prefix(socket_fd, message)`: invia prima la lunghezza del messaggio e successivamente i byte della stringa.
   * `recv_with_size_prefix(socket_fd)`: legge la lunghezza, alloca dinamicamente un buffer di dimensione `N+1`, legge `N` byte e aggiunge il terminatore `\0`, restituendo una C-string valida.

### Componente Client

Nella cartella `client/net` sono implementate le funzioni per la comunicazione di rete.

* **Modulo `request_sender`:** contiene le funzioni per costruire e inviare i comandi JSON.

  * Esempio di richiesta di login:

  ```json
  {
    "command": LOGIN_COMMAND,
    "data": {
      USERNAME_FIELD: "<username>",
      PASSWORD_FIELD: "<password>"
    }
  }
  ```

  * Esempio di creazione di un ticket:

  ```json
  {
    "command": CREATE_TICKET_COMMAND,
    "data": {
      TITLE_FIELD: "<ticket_title>",
      DESCRIPTION_FIELD: "<ticket_description>",
      PRIORITY_FIELD: "<ticket_priority>",
      CREATOR_FIELD: "<ticket_creator>"
    }
  }
  ```

* **Modulo `response_handler`:** gestisce la ricezione e l'interpretazione delle risposte inviate dal server.

Il client include inoltre un modulo **RPC** (Remote Procedure Call) che fornisce un livello di astrazione più alto. Poiché ogni interazione segue lo schema "invio richiesta – attesa risposta", il modulo RPC incapsula queste operazioni in un'unica chiamata di funzione, nascondendo al resto dell'applicazione la complessità della comunicazione di rete.

### Componente Server

Anche sul lato server la cartella `server/net` gestisce la comunicazione.

* **Modulo `response_sender`:** si occupa dell'invio delle risposte JSON.

  * Esempio di risposta al login:

  ```json
  // Successo
  {
    "status": JSON_STATUS_SUCCESS,
    "message": "Login successful",
    "data": {
      USERNAME_FIELD: "<username>",
      PASSWORD_FIELD: "<password>",
      USER_TYPE_FIELD: "<type>"
    }
  }

  // Fallimento
  {
    "status": JSON_STATUS_ERROR,
    "message": "Login failed"
  }
  ```

* **Modulo `request_handler`:** riceve le richieste, ne identifica il tipo e le indirizza alla logica applicativa appropriata.

#### Concorrenza e consistenza dei dati

Il server è progettato per gestire più client in concorrenza, creando un processo figlio per ogni connessione tramite `fork()`. Poiché i processi figli condividono lo stesso database persistente dei ticket (file JSON `data/tickets.json`), è necessario sincronizzare l'accesso in lettura/scrittura per prevenire *race condition*, aggiornamenti persi e corruzioni del file.

Per questo motivo, tutte le operazioni che accedono ai ticket sono convogliate nel modulo `ticket_operations` tramite la funzione `execute_ticket_list_operation`, che implementa una sezione critica protetta da un **lock cooperativo sul file** ottenuto con `fcntl`.

Il flusso è il seguente:

1. `execute_ticket_list_operation` apre il file dei ticket con i flag appropriati:
  * `O_RDONLY` per operazioni di sola lettura;
  * `O_RDWR | O_CREAT` per operazioni di modifica (crea il file se assente).
2. Acquisisce un lock in modalità bloccante con `F_SETLKW` sull'intero file:
  * **lock condiviso (`F_RDLCK`)** per operazioni di sola lettura, consentendo accessi concorrenti;
  * **lock esclusivo (`F_WRLCK`)** per operazioni di scrittura, garantendo la mutua esclusione.
3. All'interno della sezione critica:
  * carica il contenuto dal descrittore, deserializza il JSON e costruisce una `TicketList` in memoria (eventualmente ordinata secondo `sort_order`);
  * esegue l'operazione applicativa vera e propria tramite *function pointer* (callback) e relativo contesto (`context`);
  * se l'operazione non è `readonly`, serializza la lista aggiornata e aggiorna il file in modo consistente riscrivendone integralmente il contenuto, così da evitare dati residui e garantire che non rimangano scritture parziali.
4. Rilascia il lock, chiude il descrittore e dealloca le strutture in memoria.

Questo approccio garantisce una **atomicità logica** delle operazioni sui ticket (lettura → eventuale modifica → scrittura) e mantiene consistente il database anche in presenza di richieste simultanee provenienti da più processi.

## Esecuzione (Test Case)

In questa sezione vengono presentati alcuni casi di test significativi che dimostrano il corretto funzionamento del sistema di ticketing e la conformità ai requisiti funzionali, in particolare per quanto riguarda la gestione dei ruoli e le operazioni sui ticket.

**Test Case 1 – Visualizzazione dei ticket da parte di un utente standard**

![Test Case](./img/test-case-1.png)

Dopo l’autenticazione come utente standard, il client consente la visualizzazione esclusiva dei ticket creati dall’utente stesso. Il server filtra correttamente i risultati sulla base del campo Creatore, restituendo solo i ticket associati all’utente autenticato, come mostrato nello screenshot.

Questo test verifica:
- il corretto funzionamento dei controlli di accesso;
- l’impossibilità per un utente standard di visualizzare ticket di altri utenti.

**Test Case 2 – Modifica dello stato di un ticket (agente)**

![Test Case](./img/test-case-2.png)

Nel secondo test, un agente di supporto visualizza l’elenco completo dei ticket e seleziona un ticket da modificare. Viene quindi cambiato lo stato del ticket da “In lavorazione” a “Chiuso”. Il server applica correttamente la modifica, aggiorna il database persistente e restituisce un messaggio di conferma.

Questo test dimostra:
- la corretta distinzione dei privilegi tra utenti standard e agenti;
- il corretto aggiornamento dei dati persistenti;
- il funzionamento delle operazioni di modifica protette da autenticazione.
