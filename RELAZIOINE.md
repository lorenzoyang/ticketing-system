# Relazione progetto Sistemi Operativi

## Istruzioni per la compilazione e l'esecuzione

TODO

## Progettazione ed implementazione

> per semplificare i termini, indicheremo la coppia di file .c e .h come "modulo", sottocartella che contiene più moduli come componente, e cartella che contiene più componenti come progetto.

Il progetto implementa un semplice sistema di ticketing per la gestione di ticket in C basato su socket TCP (AF_INET), dove la comunicazione avviene quindi via internet e le entità coinvolte sono identificate da una coppia di valori: indirizzo IP + porta TCP, anche se per semplicità di test e sviluppo abbiamo usato l'indirizzo di loopback cioè 127.0.0.1.

Il progetto è strutturato in tre componenti principali seguendo il modello client-server: client, server e common:
- client: si occupa di interagire con l'utente tramite una command line interface (CLI), raccogliere le richieste dell'utente e inviarle al server.
- server: si occupa di ricevere le richieste dal client, elaborarle e gestire i dati dei ticket.
- common: contiene le strutture dati condivise, le funzioni di serializzazione/deserializzazione in JSON e altre utilità comuni.

Tutti e tre i componenti appartengono allo stesso progetto, tuttavia, la compilazione per il progetto avviene in modo parziale in modo da produrre due eseguibili distinti: `client` e `server`: si compila la parte di codice della carte client + common per ottenere l'eseguibile client, e si compila la parte di codice della cartella server + common per ottenere l'eseguibile server.
> **scelte progettuali:** abbiamo scelto di strutturare il progetto in questo modo per facilitare la gestione del codice e la separazione delle responsabilità tra client e server, mantenendo comunque una condivisione efficace del codice comune. In alternativa avremmo potuto creare tre progetti separati, producendo due file eseguibili distinti (client e server) e una libreria condivisa (common), ma questa soluzione avrebbe complicato la compilazione e l'esecuzione del progetto senza apportare benefici significativi.

la comunicazione tra client e server avviene tramite socket TCP, con il server che ascolta su una porta specifica (ad esempio 8080) e il client che si connette a questa porta per inviare le richieste. Le richieste e le risposte sono serializzate in formato JSON per facilitare la trasmissione dei dati.
> **scelte progettuali:** abbiamo deciso di usare formato JSON per la comunicazione tra client e server per la sua leggibilità e facilità di parsing, ci liberiamo così della complessità di dover definire un protocollo di comunicazione testuale/binario personalizzato.

Il flusso di esecuzione del sistema è il seguente:
1. Il server viene avviato e inizia ad ascoltare le connessioni in entrata sulla porta specificata.
2. Il client viene avviato e si connette al server sulla porta specificata.
3. Dopo l'interezione con l'utente, ottenuti i dati necessari, il client invia una richiesta serializzata in una stringa JSON al server.
4. Il server riceve la richiesta, la deserializza e la elabora in base al tipo di operazione richiesta
5. Il server dopo la sua elaborazione invia una risposta al client, anch'essa serializzata in stringa JSON.
6. Il client riceve la risposta, la deserializza e mostra il risultato all'utente.

### Common

In questa componente, troviamo le entità dati principali del sistema, come la struttura `Ticket` e `User` e le loro strutture dati correlate (liste di ticket e array di utenti). Inoltre, sono presenti le funzioni per la serializzazione e deserializzazione di queste strutture dati in formato JSON, utilizzando la libreria `cJSON`.

#### Modulo `result`

Fin dall'inizio del progetto, abbiamo deciso di catturare piu' errori possibili senza perderne nessun dettaglio, inizialmente abbiamo deciso di usare i enum (che in fondo sono coomunque costanti interi) per rappresentare i codici di errore dove ogni funzione poteva restituire un codice di errore specifico. Tuttavia, questa progettazione limitava il tipo di ritorno della funzione, la funzione non poteva piu' resituire il risultato in caso di successo, non solo, i codici di errore ci aiutano solo a capire che tipo di errore si e' verificato, ma non forniscono informazioni aggiuntive come messaggi di errore dettagliati.

Quindi abbiamo deciso di creare una struttura dati `Result` che conteine 
- un valore booleano per indicare successo o fallimento
- un valore di tipo `Type` che rappresenta il valore di ritorno della funzione in caso di successo ed in caso di errore questo valore non viene semplicemente inizializzato (per motivi tecnici documentati nel codice sorgente non abbiamo usato inizializzazione predefinita esplicita)
- una stringa di messaggio di errore che fornisce dettagli sull'errore verificatosi.

poiche il `Type` dipende dal contesto della funzione, se una funzione restituisce un intero, il `Type` sara' un intero, se una funzione restituisce una struttura complessa, il `Type` sara' quella struttura complessa, non possiamo di certo definire a mano tutte struct possibili per ogni funzione, abbiamo cosi' definito un  macro (`DEFINE_RESULT_TYPE`) per generare automaticamente le strutture `Result` per ogni tipo di ritorno necessario, ad esempio `RUser` per `User`, `RTicket` per `Ticket` e cosi' via, e per le funzioni che non restituiscono alcun valore cioe' quelle che resituiscono void abbiamo definito la struttura `RVoid` che contiene solo il booleano di successo/fallimento e il messaggio di errore.

abbiamo definito delle funzioni di utilita':
- come `R##Type##_ok` e `R##Type##_err` per facilitare la creazione di oggetti di tipo `Result` dove Type verra' sostituito con il tipo specifico in fase di compilazione, ed i hashtag servono per concatenare i token.
- la funzione `R##Type##_is_err` per verificare se il risultato rappresenta un errore

durante lo sviluppo del progetto, ci siamo poi resi conto di aver scritto tanti if come if (result_is_err(result)) reutrn result; per propagare gli errori verso l'alto, quindi abbiamo deciso di definire una macro `PROPAGATE_ERROR(result)` che semplifica questo pattern comune, migliorando la leggibilita' del codice e riducendo la ripetizione.

#### Modulo `protocol`

Il modulo protocol incapsula i dettagli “di basso livello” della comunicazione su TCP, fornendo primitive riutilizzabili sia dal client che dal server. In particolare, risolve due problemi tipici della programmazione con socket TCP:
1. Invio/ricezione affidabile di un buffer completo: una singola `read()`/`write()` non garantisce di trasferire tutti i byte richiesti (può restituire un numero parziale di byte, oppure essere interrotta da segnali).
   - `send_all(socket_fd, buf, len)`: invia esattamente len byte, ripetendo write() finché non termina o non si verifica un errore; gestisce anche il caso EINTR.
   - `recv_all(socket_fd, buf, len)`: legge esattamente len byte, ripetendo read() finché non termina; gestisce EINTR e distingue la chiusura pulita della connessione (read che ritorna 0) da un EOF inatteso durante una lettura parziale.
2. Delimitazione dei messaggi: TCP è uno stream di byte e non preserva i confini dei messaggi; senza una convenzione applicativa non è possibile sapere dove finisce una richiesta e dove inizia la successiva.
   - `send_with_size_prefix(socket_fd, message)`: invia prima la lunghezza della stringa e poi i suoi byte.
   - `recv_with_size_prefix(socket_fd)`: riceve prima la lunghezza, alloca un buffer di N+1 byte, legge esattamente N byte e aggiunge \0 per ottenere una C-string valida.


### Client

Sul lato client, nella cartella `net` sono presenti le funzioni per la comunicazione con il server:
- Nel modulo `request_sender`: troviamo le funzioni (documentate con il corrispondente testo JSON) che si occupano di inviare le richieste al server 
  - per mandare una richiesta di login:
    ```json
    {
       "command": LOGIN_COMMAND,
       "data": {
           USERNAME_FIELD: "<username>",
           PASSWORD_FIELD: "<password>"
        }
    }
  - per mandare una richiesta di creazione ticket:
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
- Nel modulo `response_handler`: troviamo le funzioni che si occupano di ricevere e gestire le risposte dal server

Il lato client contiene inoltre un modulo `rpc` che si occupa di fornire un'interfaccia di alto livello per l'invio delle richieste e la ricezione delle risposte, nascondendo i dettagli della comunicazione di rete. Poiche' ogni richiesta client consiste in una chiamata di "invio richiesta" seguita da una chiamata di "ricezione risposta", il modulo `rpc` fornisce funzioni che combinano queste due operazioni in un'unica chiamata, semplificando così l'interazione con il server.

### Server

Corrispondentemente, sul lato server, nella cartella `net` sono presenti le funzioni per la comunicazione con il client:
- Nel modulo `response_sender`: troviamo le funzioni (documentate con il corrispondente testo JSON) che si occupano di inviare le risposte al client
    - per mandare una risposta di login:  
    ```json
    In caso di successo:
    {
      "status": JSON_STATUS_SUCCESS,
       "message": "Login successful"
       "data": {
          USERNAME_FIELD: "<username>",
          PASSWORD_FIELD: "<password>",
          USER_TYPE_FIELD: "<type>"
        }
    }

    In caso di fallimento:
    {
      "status": JSON_STATUS_ERROR,
      "message": "Login failed"
    }
    ```
- Nel modulo `request_handler`: troviamo le funzioni che si occupano di ricevere e gestire le richieste dal client

#### Concorrenza e consistenza dei dati (ticket)

Il server gestisce piu' client contemporaneamente (un processo per connessione tramite `fork()`), quindi più richieste possono tentare di leggere o modificare lo stesso archivio di ticket in parallelo. Per evitare race condition e corruzione del file, tutte le operazioni sui ticket sono centralizzate in un unico “punto di accesso” (modulo ticket_operations), che esegue ogni operazione dentro una sezione critica protetta da un lock di file.

In particolare, la funzione `execute_ticket_list_operation` apre il file dei ticket e acquisisce un lock tramite `fcntl` sull’intero file: per operazioni di sola lettura usa un lock condiviso `F_RDLCK` (più lettori possono accedere insieme);
per operazioni che modificano i dati usa un lock esclusivo `F_WRLCK` (mutua esclusione rispetto ad altri lettori/scrittori).
Il lock è acquisito in modalità bloccante (F_SETLKW), quindi se un altro processo sta usando il file, la richiesta attende finché la risorsa non è disponibile.

Una volta acquisito il lock, l’operazione è eseguita in modo atomico a livello logico seguendo lo schema: caricamento da file → modifica in memoria → salvataggio su file. In caso di operazioni di scrittura, il salvataggio riscrive il contenuto in modo coerente (troncamento e riscrittura del file), garantendo che due aggiornamenti concorrenti non si sovrappongano e che non vengano persi aggiornamenti (“lost update”). La funzione rilascia sempre il lock e chiude le risorse anche in caso di errore, evitando deadlock o file lasciati in stato incoerente.

## Esecuzione (Test Case)

TODO

