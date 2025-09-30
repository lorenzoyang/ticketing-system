#ifndef RESULT_H
#define RESULT_H

#include <stdbool.h>
#include <stddef.h>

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
 * Questa macro definisce automaticamente:
 * - una struct `R<Type>` che contiene: lo stato di successo (`ok`),
 *   un valore (`value`) e un messaggio di errore (`err_msg`);
 * - funzioni inline per costruire risultati di successo e di errore;
 * - una funzione inline per verificare se il risultato rappresenta un errore.
 *
 * Convenzioni:
 * - Se `ok == true` → `value` contiene un valore valido e `err_msg == NULL`.
 * - Se `ok == false` → `value` non viene inizializzato esplicitamente.
 *   Non si utilizza `(Type){0}` perché:
 *     - se `Type` è uno struct annidato, il compilatore richiederebbe
 *       la forma `{(Type){0}}`, altrimenti segnala un warning;
 *     - se `Type` è un tipo primitivo, quell’inizializzazione genererebbe
 *       a sua volta warning o addirittura errori di compilazione.
 *
 *   In questo caso `err_msg` punta sempre a una stringa descrittiva:
 *   se l’utente passa NULL, viene usata `UNKNOWN_ERROR`.
 *
 * Esempio d’uso:
 * @code
 * DEFINE_RESULT_TYPE(int);
 * Rint r = Rint_ok(42);
 * if (Rint_is_err(r)) { handle_error(r.err_msg); }
 * @endcode
 */
#define DEFINE_RESULT_TYPE(Type)                                   \
    typedef struct R##Type##_s                                     \
    {                                                              \
        bool ok;                                                   \
        Type value;                                                \
        const char *err_msg;                                       \
    } R##Type;                                                     \
    static inline R##Type R##Type##_ok(Type v)                     \
    {                                                              \
        return (R##Type){.ok = true, .value = v, .err_msg = NULL}; \
    }                                                              \
    static inline R##Type R##Type##_err(const char *msg)           \
    {                                                              \
        if (msg == NULL)                                           \
            msg = UNKNOWN_ERROR;                                   \
        return (R##Type){.ok = false, .err_msg = msg};             \
    }                                                              \
    static inline bool R##Type##_is_err(R##Type r)                 \
    {                                                              \
        return !r.ok;                                              \
    }

/**
 * @struct RVoid
 * @brief Tipo Result specializzato per funzioni che non restituiscono valori.
 *
 * Poiché in C non è possibile avere un campo di tipo `void`,
 * `RVoid` rappresenta il risultato di funzioni che segnalano solo
 * successo/fallimento ed eventualmente un messaggio di errore.
 */
typedef struct
{
    bool ok;
    const char *err_msg;
} RVoid;

static inline RVoid RVoid_ok()
{
    return (RVoid){true, NULL};
}

static inline RVoid RVoid_err(const char *msg)
{
    if (msg == NULL)
        msg = UNKNOWN_ERROR;
    return (RVoid){false, msg};
}

static inline bool RVoid_is_err(RVoid r)
{
    return !r.ok;
}

static inline bool RVoid_is_ok(RVoid r)
{
    return r.ok;
}

/**
 * @def PROPAGATE_ERR(result_var, FuncReturnType)
 * @brief Macro per propagare errori nelle funzioni che restituiscono i tipi Result.
 *
 * Si assume che `result_var` sia una variabile di un tipo Result, ad esempio `RVoid` o `Rint`.
 * Se `result_var` rappresenta un errore (`ok == false`), la macro
 * restituisce immediatamente un nuovo risultato di errore
 * del tipo specificato da `FuncReturnType`, copiando il messaggio di errore
 *
 * @warning Si sconsiglia di passare espressione come chiamata di una funzione che restituisce un Result al posto di una variabile,
 * perché in questo caso la macro potrebbe valutare l'espressione più di una volta,
 * con effetti indesiderati.
 */
#define PROPAGATE_ERR(result_var, FuncReturnType)              \
    do                                                         \
    {                                                          \
        if (!(result_var).ok)                                  \
        {                                                      \
            return FuncReturnType##_err((result_var).err_msg); \
        }                                                      \
    } while (0)

#endif // RESULT_H
