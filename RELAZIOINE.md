# Relazione progetto Sistemi Operativi

## Istruzioni per la compilazione e l'esecuzione

*(TODO: Inserire qui i comandi specifici, ad esempio `make all`, e le istruzioni per avviare server e client, come richiesto dalle slide del corso.)*

## Progettazione e implementazione

> **Nota terminologica:** nel seguito indicheremo la coppia di file `.c` e `.h` come *modulo*, una sottocartella contenente più moduli come *componente* e la cartella che contiene più componenti come *progetto*.

Il progetto implementa un sistema di *ticketing* (Help Desk) per la gestione di richieste di supporto. Il software è sviluppato in linguaggio C e utilizza socket TCP (`AF_INET`). La comunicazione avviene su rete IP, dove le entità coinvolte sono identificate dalla coppia indirizzo IP e porta TCP. Per semplicità di test e sviluppo è stato utilizzato l'indirizzo di loopback `127.0.0.1`.

L'architettura segue il modello client-server ed è organizzata in tre componenti principali:

* **Client:** gestisce l'interazione con l'utente tramite un'interfaccia a riga di comando (CLI), raccoglie le richieste e le invia al server.
* **Server:** riceve le richieste dai client, le elabora e gestisce la persistenza e la manipolazione dei dati dei ticket.
* **Common:** contiene le strutture dati condivise, le funzioni di serializzazione/deserializzazione JSON e altre utility comuni.

Sebbene i tre componenti appartengano allo stesso progetto logico, la compilazione è mirata alla produzione di due eseguibili distinti: `client` e `server`. In particolare:

* L'eseguibile **client** viene ottenuto compilando il codice della cartella `client` insieme a quello della cartella `common`.
* L'eseguibile **server** viene ottenuto compilando il codice della cartella `server` insieme a quello della cartella `common`.

> **Scelte progettuali:** questa organizzazione facilita la gestione del codice e la separazione delle responsabilità (Separation of Concerns), mantenendo al tempo stesso una condivisione efficace delle risorse comuni, senza introdurre librerie dinamiche separate che avrebbero reso il processo di compilazione inutilmente più complesso per un progetto di queste dimensioni.

La comunicazione tra client e server avviene tramite socket TCP. Il server si pone in ascolto su una porta specifica (ad esempio 8080) e il client avvia la connessione per inviare le richieste. Per il payload dei messaggi è stato scelto il formato **JSON**.

> **Scelte progettuali:** l'utilizzo del formato JSON rende i messaggi facilmente leggibili e semplifica le operazioni di debug e parsing, evitando la complessità di un protocollo binario o testuale proprietario.

Il flusso di esecuzione del sistema è il seguente:

1. Il **server** viene avviato e si pone in ascolto delle connessioni in ingresso sulla porta specificata.
2. Il **client** viene avviato ed effettua la connessione al server.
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

Poiché il tipo di ritorno (`Type`) varia a seconda della funzione (ad esempio un intero, una `struct User`, ecc.), è stata definita la macro `DEFINE_RESULT_TYPE`, che genera automaticamente le strutture `Result` specifiche per ciascun tipo (ad esempio `RUser` per `User` e `RTicket` per `Ticket`). Per le funzioni che non restituiscono valori è stata invece definita la struttura `RVoid`, contenente solo il flag di stato e il messaggio.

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

Nella cartella `net` sono implementate le funzioni per la comunicazione di rete.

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

Anche sul lato server la cartella `net` gestisce la comunicazione.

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

Il server è progettato per gestire più client in concorrenza, creando un processo figlio per ogni connessione tramite `fork()`. Per prevenire *race condition* e possibili corruzioni del file di archiviazione dei ticket, l'accesso concorrente ai dati è regolato da un meccanismo centralizzato nel modulo `ticket_operations`.

Ogni operazione è protetta tramite un **file lock** ottenuto con la system call `fcntl`:

1. La funzione `execute_ticket_list_operation` apre il file contenente il database dei ticket (file JSON).
2. Acquisisce il lock appropriato in modalità bloccante (`F_SETLKW`):

   * **lock condiviso (`F_RDLCK`)** per operazioni di sola lettura, che consente accessi concorrenti;
   * **lock esclusivo (`F_WRLCK`)** per operazioni di modifica, garantendo la mutua esclusione.
3. Esegue l'operazione in modo logicamente atomico: caricamento dei dati, modifica in memoria e salvataggio su file (con troncamento e riscrittura per evitare aggiornamenti parziali).
4. Rilascia il lock e chiude il descrittore del file.

Questo approccio garantisce che, anche in presenza di richieste simultanee, il database rimanga consistente e nessun aggiornamento venga perso.

## Esecuzione (Test Case)

*(TODO: Inserire screenshot o log testuali di un'esecuzione tipica. Come indicato nelle slide del corso, è necessario fornire evidenza del corretto funzionamento del programma per i casi ritenuti più critici o significativi.)*
