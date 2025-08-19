#ifndef RESULT_H
#define RESULT_H

#include <stdbool.h>

/**
 * @brief Messaggio di errore di default se non viene fornito uno specifico.
 *
 * Utilizzato dalle funzioni helper che costruiscono risultati in caso di errore
 * quando l'utente passa NULL come messaggio.
 */
#define UNKNOWN_ERROR "Unknown error"

/**
 * @def DEFINE_RESULT_TYPE(Type)
 * @brief Macro per dichiarare un tipo Result parametrizzato.
 *
 * Questa macro definisce:
 * - un record R<Type> che contiene: bool ok, Type value e const char *err_msg;
 * - funzioni inline per costruire risultati di successo e di errore;
 * - una funzione inline per testare se il risultato rappresenta un errore.
 *
 * Convenzioni:
 * - Se ok == true -> value contiene il valore valido e err_msg == NULL.
 * - Se ok == false -> value viene inizializzato al valore "zero" (usando (Type){0})
 *   e err_msg punta a una stringa descrittiva (mai NULL: se l'utente passa NULL
 *   viene usato UNKNOWN_ERROR).
 *
 * Esempio d'uso:
 * @code
 * DEFINE_RESULT_TYPE(int);
 * Rint r = Rint_ok(42);
 * if (Rint_is_err(r)) { handle_error(r.err_msg); }
 * @endcode
 */
#define DEFINE_RESULT_TYPE(Type)                         \
    typedef struct                                       \
    {                                                    \
        bool ok;                                         \
        Type value;                                      \
        const char *err_msg;                             \
    } R##Type;                                           \
    static inline R##Type R##Type##_ok(Type v)           \
    {                                                    \
        return (R##Type){true, v, NULL};                 \
    }                                                    \
    static inline R##Type R##Type##_err(const char *msg) \
    {                                                    \
        if (msg == NULL)                                 \
            msg = UNKNOWN_ERROR;                         \
        return (R##Type){false, (Type){0}, msg};         \
    }                                                    \
    static inline bool R##Type##_is_err(R##Type r)       \
    {                                                    \
        return !r.ok;                                    \
    }

/**
 * @struct RVoid
 * @brief Tipo Result specializzato per funzioni che non restituiscono valore.
 *
 * Poiché in C non è possibile avere un campo di tipo `void` per contenere il
 * valore, `RVoid` rappresenta il risultato di funzioni che comunicano solo
 * successo/fallimento e un messaggio di errore opzionale.
 */
typedef struct
{
    bool ok;
    const char *err_msg;
} RVoid;

/** @brief Costruisce un RVoid di successo (err_msg == NULL).
 * @return Un RVoid che indica successo (ok == true, err_msg == NULL).
 */
static inline RVoid RVoid_ok(void)
{
    return (RVoid){true, NULL};
}

/**
 * @brief Costruisce un RVoid in errore.
 * @param msg Messaggio di errore; se NULL verrà usato UNKNOWN_ERROR.
 * @return Un RVoid che indica errore (ok == false, err_msg == msg o UNKNOWN_ERROR).
 */
static inline RVoid RVoid_err(const char *msg)
{
    if (msg == NULL)
        msg = UNKNOWN_ERROR;
    return (RVoid){false, msg};
}

/**
 * @brief Verifica se un RVoid rappresenta un errore.
 *
 * @param r Il risultato da verificare (passato per valore).
 * @return true se @p r è un errore (r.ok == false), false se rappresenta
 *         un risultato di successo (r.ok == true).
 */
static inline bool RVoid_is_err(RVoid r)
{
    return !r.ok;
}

#endif // RESULT_H
