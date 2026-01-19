- Per la macro **DEFINE\_RESULT\_TYPE**:
  1. La prima implementazione prevedeva una `struct` con tre campi distinti: `ok`, `value` ed `err_msg`. In caso di errore, `value` veniva inizializzato di default con `(Type){0}`. Tuttavia, questa scelta generava warning quando `Type` era a sua volta uno `struct`.
  2. Per risolvere il problema, siamo passati a una soluzione in cui, in caso di errore, il campo `value` non viene inizializzato. Il suo contenuto rimane quindi indefinito, ma ciò non causa problemi pratici, in quanto non deve essere utilizzato in quella condizione.
  3. Un’ulteriore possibilità sarebbe stata quella di utilizzare una `union`, che modellerebbe in maniera più rigorosa il concetto di “risultato”: può contenere **o** un valore valido **o** un messaggio di errore. L’unione infatti condivide lo stesso blocco di memoria tra i campi, garantendo che solo uno sia valido alla volta. Questa soluzione offre due vantaggi principali: minore consumo di memoria e semantica più chiara per gli sviluppatori. Tuttavia, presenta anche diversi svantaggi:
     - l’accesso ai campi risulterebbe più macchinoso (`.data.value` o `.data.err_msg` invece di `.value` o `.err_msg`);
     - introdurrebbe una disomogeneità rispetto a `RVoid`, che non necessita di un campo `value` e quindi non avrebbe senso rappresentarlo tramite una `union`;
     - non impedirebbe comunque agli sviluppatori di accedere a `value` anche in caso di errore (quando in realtà la memoria è occupata da `err_msg`), producendo valori casuali e potenzialmente fuorvianti.

Per queste ragioni, abbiamo preferito mantenere l’approccio attuale, che pur con qualche limite risulta più semplice, coerente e sicuro nell’utilizzo.

---

### data_manager

la funzione per salvare tickets su file usa fd e non direttamente la stringa del path, perche' mi serve fd per ganrantire la atomicita' delle operazioni, per questo viene implementato in modo diverso rispetto a quello per salvere users.

### documentazione

ho documentato solo una funzione complessa, e tutti "tipi" creati come struct o enum.

le documentazioni si trovano nei file header.