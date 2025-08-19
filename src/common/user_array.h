#ifndef USER_ARRAY_H
#define USER_ARRAY_H

#include <stddef.h>
#include <stdbool.h>

#include "user.h"
#include "result.h"

/**
 * @brief Array dinamico di User.
 *
 * Struttura che contiene un buffer contiguo di elementi di tipo @c User, il
 * numero di elementi validi (@c size) e la capacità allocata (@c capacity).
 * Il buffer è gestito internamente dalle funzioni fornite in questa API.
 */
typedef struct
{
    User *data;
    size_t size;
    size_t capacity;
} UserArray;

/**
 * @typedef UserArrayPtr
 * @brief Puntatore a UserArray.
 *
 * Usato insieme al macro {@code DEFINE_RESULT_TYPE} per generare il tipo
 * risultato RUserArrayPtr (presente in `result.h`).
 */
typedef UserArray *UserArrayPtr;
/**
 * @brief Tipo risultato per operazioni che restituiscono un UserArrayPtr.
 */
DEFINE_RESULT_TYPE(UserArrayPtr)

/**
 * @brief Crea un nuovo UserArray con capacità iniziale.
 *
 * Alloca e inizializza una struttura @c UserArray. È responsabilità del
 * chiamante distruggere l'array con @c user_array_destroy() una volta che non è
 * più necessario.
 *
 * @return RUserArrayPtr Ok con il puntatore a @c UserArray in caso di successo,
 *         Err con messaggio descrittivo in caso di errore di allocazione.
 */
RUserArrayPtr user_array_create(void);

/**
 * @brief Distrugge un UserArray liberando la memoria associata.
 *
 * Accetta anche il valore @c NULL (in questo caso non fa nulla).
 *
 * @param arr Puntatore all'array da distruggere (può essere NULL).
 */
void user_array_destroy(const UserArray *arr);

/**
 * @brief Aggiunge un elemento in coda all'array.
 *
 * Se necessario la capacità viene aumentata automaticamente. L'elemento viene
 * copiato nel buffer interno.
 *
 * @param arr  Array di destinazione (non NULL).
 * @param user Elemento da aggiungere (non NULL).
 * @return RVoid Ok se l'elemento è stato aggiunto, Err con descrizione in caso
 *         di errore (es. allocazione fallita o argomenti invalidi).
 */
RVoid user_array_push(UserArray *arr, const User *user);

/**
 * @brief Rimuove e restituisce l'ultimo elemento dell'array.
 *
 * Se il parametro @p user è non-NULL, copia l'elemento rimosso nel buffer
 * puntato. L'operazione decrementa la dimensione dell'array.
 *
 * @param arr  Array sorgente (non NULL e non vuoto).
 * @param user Buffer dove scrivere l'elemento rimosso.
 * @return RVoid Ok se l'operazione ha successo, Err se @p arr è NULL o vuoto.
 */
RVoid user_array_pop(UserArray *arr, User *user);

/**
 * @brief Inserisce un elemento in una posizione specificata.
 *
 * Gli elementi successivi sono spostati a destra; la capacità viene
 * aumentata se necessario.
 *
 * @param arr   Array di destinazione (non NULL).
 * @param index Posizione di inserimento (0 <= index <= size).
 * @param user  Elemento da inserire (non NULL).
 * @return RVoid Ok se inserito, Err in caso di argomenti non validi o errore di
 *         allocazione.
 */
RVoid user_array_insert(UserArray *arr, const size_t index, const User *user);

/**
 * @brief Rimuove l'elemento in una posizione specificata.
 *
 * Gli elementi successivi sono spostati a sinistra per riempire il buco.
 *
 * @param arr   Array da cui rimuovere (non NULL).
 * @param index Posizione dell'elemento da rimuovere (0 <= index < size).
 * @return RVoid Ok se rimosso, Err se argomenti non validi.
 */
RVoid user_array_remove(UserArray *arr, const size_t index);

/**
 * @brief Restituisce l'elemento in una posizione specificata.
 *
 * Se l'array è NULL o l'indice è fuori dai limiti, restituisce un RUserPtr con
 * errore. Altrimenti restituisce un RUserPtr con il puntatore all'elemento
 * richiesto.
 *
 * @param arr   Array da cui leggere (non NULL).
 * @param index Posizione dell'elemento da leggere (0 <= index < size).
 * @return RUserPtr Ok con il puntatore all'elemento, Err se argomenti non validi.
 */
RUserPtr user_array_get(const UserArray *arr, const size_t index);

/**
 * @brief Sovrascrive l'elemento in posizione @p index.
 *
 * @param arr   Array di destinazione (non NULL).
 * @param index Indice da sovrascrivere (0 <= index < size).
 * @param user  Nuovo valore (non NULL).
 * @return RVoid Ok se l'operazione ha avuto successo, Err altrimenti.
 */
RVoid user_array_set(UserArray *arr, const size_t index, const User *user);

/**
 * @brief Numero di elementi attualmente memorizzati.
 * @param arr Array target (se NULL viene restituito 0).
 * @return size_t Numero di elementi.
 */
size_t user_array_size(const UserArray *arr);

/**
 * @brief Capacità attuale (numero di elementi che possono essere memorizzati
 *        senza riallocazione).
 * @param arr Array target (se NULL viene restituito 0).
 * @return size_t Capacità corrente.
 */
size_t user_array_capacity(const UserArray *arr);

/**
 * @brief Verifica se l'array è vuoto.
 * @param arr Array target (se NULL è considerato vuoto).
 * @return true se l'array è vuoto o NULL, false altrimenti.
 */
bool user_array_empty(const UserArray *arr);

/**
 * @brief Rimuove tutti gli elementi (size diventa 0) mantenendo la capacità
 *        invariata.
 * @param arr Array target.
 */
void user_array_clear(UserArray *arr);

/**
 * @brief Ridimensiona la capacità dell'array.
 *
 * Se la nuova capacità è minore di @c size la chiamata fallisce.
 *
 * @param arr          Array da ridimensionare (non NULL).
 * @param new_capacity Nuova capacità richiesta (>= size).
 * @return RVoid Ok se il resize ha successo, Err altrimenti.
 */
RVoid user_array_resize(UserArray *arr, const size_t new_capacity);

#endif // USER_ARRAY_H