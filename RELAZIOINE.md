# Relazione progetto Sistemi Operativi

## Istruzioni per la compilazione e l'esecuzione

(TODO: Inserire qui i comandi specifici, es. `make all`, e come avviare server e client come richiesto dalle slide del corso )

## Progettazione ed implementazione

> **Nota terminologica:** nel seguito indicheremo la coppia di file `.c` e `.h` come "modulo", una sottocartella contenente più moduli come "componente", e la cartella contenente più componenti come "progetto".

Il progetto implementa un sistema di *ticketing* (Help Desk) per la gestione di richieste di supporto. Il software è sviluppato in linguaggio C e si basa sull'utilizzo di socket TCP (`AF_INET`). La comunicazione avviene tramite rete IP, dove le entità coinvolte sono identificate dalla coppia indirizzo IP e porta TCP (per semplicità di test e sviluppo è stato utilizzato l'indirizzo di loopback `127.0.0.1`).

L'architettura segue il modello client-server ed è strutturata in tre componenti principali:

- **Client:** si occupa dell'interazione con l'utente tramite un'interfaccia a riga di comando (CLI), raccogliendo le richieste e inviandole al server.
- **Server:** riceve le richieste dai client, le elabora e gestisce la persistenza e la manipolazione dei dati dei ticket.
- **Common:** contiene le strutture dati condivise, le funzioni di serializzazione/deserializzazione JSON e altre utility trasversali.

Sebbene i tre componenti appartengano al medesimo progetto logico, la compilazione è parziale e mirata alla produzione di due eseguibili distinti: `client` e `server`. Nello specifico:

- L'eseguibile **client** è ottenuto compilando il codice della cartella `client` insieme alla cartella `common`.
- L'eseguibile **server** è ottenuto compilando il codice della cartella `server` insieme alla cartella `common`.

> **Scelte progettuali:** Questa strutturazione facilita la gestione del codice e la separazione delle responsabilità (SoC), mantenendo al contempo una condivisione efficace delle risorse comuni senza la necessità di creare librerie dinamiche separate, che avrebbero complicato inutilmente il processo di compilazione per un progetto di queste dimensioni.

La comunicazione tra client e server avviene tramite socket TCP. Il server si pone in ascolto su una porta specifica (es. 8080) e il client avvia la connessione per inviare le richieste. Per il payload dei messaggi è stato scelto il formato **JSON**.

> **Scelte progettuali:** L'adozione del formato JSON per la comunicazione offre vantaggi in termini di leggibilità, debug e facilità di parsing, evitando la complessità derivante dalla definizione di un protocollo binario o testuale proprietario.

Il flusso di esecuzione del sistema è il seguente:

1. Il **Server** viene avviato e si pone in ascolto delle connessioni in entrata sulla porta specificata.
2. Il **Client** viene avviato ed effettua la connessione al server.
3. A seguito dell'interazione con l'utente, il client genera una richiesta, la serializza in una stringa JSON e la invia al server.
4. Il server riceve la richiesta, la deserializza e la elabora in base al comando specificato.
5. Al termine dell'elaborazione, il server invia una risposta (anch'essa serializzata in JSON) al client.
6. Il client riceve la risposta, la deserializza e presenta il risultato all'utente.

### Componente Common

In questa componente risiedono le entità dati principali, quali le strutture `Ticket` e `User`, le relative collezioni (liste di ticket, array di utenti) e le funzioni per la gestione del formato JSON (basate sulla libreria `cJSON`).

#### Modulo `result`

Per garantire una gestione robusta degli errori senza perdere dettagli informativi, è stato implementato un meccanismo personalizzato rispetto al classico ritorno di codici interi o `enum`. Un semplice codice di errore, infatti, non permette di restituire contemporaneamente il dato in caso di successo o un messaggio descrittivo in caso di fallimento.

È stata quindi definita una struttura generica `Result` che incapsula:

- Un valore booleano per indicare il successo o il fallimento dell'operazione.
- Un campo di tipo `Type` che rappresenta il valore di ritorno in caso di successo (in caso di errore, questo valore non viene inizializzato).
- Una stringa contenente il messaggio di dettaglio in caso di errore.

Poiché il tipo di ritorno (`Type`) varia in base alla funzione (può essere un intero, una `struct User`, ecc.), è stata definita la macro `DEFINE_RESULT_TYPE` per generare automaticamente le strutture `Result` specifiche per ogni tipo (es. `RUser` per `User`, `RTicket` per `Ticket`). Per le funzioni `void` è stata definita la struttura `RVoid`, contenente solo il flag di stato e il messaggio.

Sono state inoltre implementate funzioni di utilità:

- `R##Type##_ok` e `R##Type##_err`: costruttori per facilitare la creazione degli oggetti `Result` (dove l'operatore `##` concatena il tipo specifico in fase di pre-compilazione).
- `R##Type##_is_err`: per la verifica rapida dello stato di errore.

Infine, per evitare la proliferazione di blocchi `if (result_is_err(result)) return result;`, è stata definita la macro `PROPAGATE_ERROR(result)`, che semplifica la propagazione degli errori verso il chiamante, migliorando notevolmente la leggibilità del codice.

#### Modulo `protocol`

Il modulo `protocol` astrae i dettagli di basso livello della comunicazione TCP, fornendo primitive utilizzate sia dal client che dal server per risolvere due problematiche tipiche:

1. **Invio/ricezione affidabile:** Una singola chiamata a `read()` o `write()` non garantisce il trasferimento completo del buffer richiesto.
   - `send_all(socket_fd, buf, len)`: Invia esattamente `len` byte, iterando la `write()` fino al completamento o errore, gestendo l'interruzione da segnali (`EINTR`).
   - `recv_all(socket_fd, buf, len)`: Legge esattamente `len` byte, gestendo `EINTR` e distinguendo tra chiusura pulita della connessione ed EOF inatteso.

2. **Delimitazione dei messaggi (Framing):** Poiché TCP è uno stream di byte privo di confini di messaggio intrinseci, è necessario un protocollo applicativo per delimitare le richieste.
   - `send_with_size_prefix(socket_fd, message)`: Invia preliminarmente la lunghezza della stringa (header) seguita dai byte del messaggio.
   - `recv_with_size_prefix(socket_fd)`: Legge la lunghezza, alloca dinamicamente un buffer di dimensione `N+1`, legge `N` byte e aggiunge il terminatore `\0`, restituendo una C-string valida.


### Componente Client

Nella cartella `net` sono implementate le funzioni per la comunicazione:

- **Modulo `request_sender**`:** Contiene le funzioni per costruire e inviare i comandi JSON.
  - Esempio richiesta di login:
  ```json
  {
     "command": LOGIN_COMMAND,
     "data": {
         USERNAME_FIELD: "<username>",
         PASSWORD_FIELD: "<password>"
      }
  }

  ```

  - Esempio creazione ticket:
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

- **Modulo `response_handler`:** Gestisce la ricezione e l'interpretazione delle risposte inviate dal server.

Il client include inoltre un modulo **RPC** (Remote Procedure Call) che fornisce un livello di astrazione superiore. Poiché ogni interazione segue il pattern "invio richiesta - attesa risposta", il modulo RPC combina queste operazioni in un'unica chiamata di funzione, nascondendo al resto dell'applicazione la complessità della gestione di rete.

### Componente Server

Analogamente al client, la cartella `net` gestisce la comunicazione:

- **Modulo `response_sender`:** Si occupa dell'invio delle risposte JSON.
  - Esempio risposta login:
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

- **Modulo `request_handler`:** Riceve le richieste, ne identifica il tipo e le indirizza alla logica di business appropriata.

#### Concorrenza e consistenza dei dati

Il server è progettato per gestire client multipli in concorrenza (un processo figlio per ogni connessione, generato tramite `fork()`). Per prevenire *race condition* e corruzione dei dati sul file di archiviazione dei ticket, l'accesso concorrente è regolato da un meccanismo centralizzato nel modulo `ticket_operations`.

Ogni operazione è protetta da un **file lock** (tramite la syscall `fcntl`):

1. La funzione `execute_ticket_list_operation` apre il file database dei ticket.
2. Acquisisce il lock appropriato in modalità bloccante (`F_SETLKW`):
   - **Lock condiviso (`F_RDLCK`)** per operazioni di sola lettura (permette letture parallele).
   - **Lock esclusivo (`F_WRLCK`)** per operazioni di modifica (garantisce mutua esclusione).
3. Esegue l'operazione atomicamente a livello logico: caricamento dati  modifica in memoria  salvataggio su file (con troncamento e riscrittura per evitare aggiornamenti parziali).
4. Rilascia il lock e chiude il descrittore del file.

Questo approccio garantisce che, anche in presenza di richieste simultanee, il database rimanga consistente e nessun aggiornamento vada perso.

## Esecuzione (Test Case)

(TODO: Inserire screenshot o log testuali di un'esecuzione tipica. Come indicato nelle slide del corso, è necessario fornire evidenza del corretto funzionamento per i casi ritenuti più critici o interessanti )
