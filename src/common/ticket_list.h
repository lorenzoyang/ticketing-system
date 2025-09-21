#ifndef TICKET_LIST_H
#define TICKET_LIST_H

#include <stdbool.h>

#include "ticket.h"
#include "result.h"
#include "protocol.h"

#define TICKETS_FIELD "tickets"

/**
 * @struct TicketNode
 * @brief Nodo di una lista semplicemente concatenata che contiene un Ticket.
 *
 * Ogni nodo mantiene una copia locale di un oggetto `Ticket` e un puntatore
 * al nodo successivo nella lista. I nodi vengono allocati e liberati
 * internamente dall'implementazione della `TicketList`.
 *
 */
typedef struct TicketNode
{
    Ticket ticket;
    struct TicketNode *next;
} TicketNode;

/**
 * @enum PrioritySortOrder
 * @brief Criterio di ordinamento per i Ticket nella lista.
 *
 * Definisce se i Ticket devono essere mantenuti in ordine crescente o
 * decrescente in base al campo `priority`.
 */
typedef enum
{
    PRIORITY_ASC = 0,
    PRIORITY_DESC = 1
} PrioritySortOrder;

#define DEFAULT_PRIORITY_SORT_ORDER PRIORITY_DESC

/**
 * @struct TicketList
 * @brief Lista semplicemente concatenata di Ticket ordinata per priorità.
 *
 * La lista mantiene copie dei Ticket all'interno di nodi `TicketNode`
 * e garantisce che siano memorizzati in base al criterio di ordinamento
 * specificato.
 *
 * - `head`: puntatore al primo nodo della lista (NULL se vuota).
 * - `sort_order`: criterio di ordinamento definito da `PrioritySortOrder`.
 * - `size`: numero totale di Ticket contenuti nella lista.
 */
typedef struct
{
    TicketNode *head;
    PrioritySortOrder sort_order;
    size_t size;
} TicketList;

typedef TicketList *TicketListPtr;
DEFINE_RESULT_TYPE(TicketListPtr)

RTicketListPtr ticket_list_create(const PrioritySortOrder sort_order);

void ticket_list_destroy(const TicketList *list);

RVoid ticket_list_insert(TicketList *list, const Ticket *ticket);

RVoid ticket_list_print(const TicketList *list);

size_t ticket_list_size(const TicketList *list);

bool ticket_list_is_empty(const TicketList *list);

RCharPtr ticket_list_to_json(const TicketList *list);

RTicketListPtr ticket_list_from_json(const char *json);

RTicketListPtr ticket_list_filter_by_field(const TicketList *list, const char *search_field, const void *search_value);

RTicketListPtr ticket_list_clone(const TicketList *list);

Ticket *ticket_list_find_by_id(const TicketList *list, const int ticket_id);

/**
 * @typedef TicketSearchFunc
 * @brief Tipo di funzione per la ricerca di Ticket in base a un campo specifico.
 *
 * Queste funzioni prendono un puntatore a un `Ticket` e un puntatore a un valore di ricerca
 * e restituiscono un `RVoid` che indica se il Ticket corrisponde al criterio di ricerca.
 */
typedef RVoid (*TicketSearchFunc)(const Ticket *, const void *);

#endif // TICKET_LIST_H