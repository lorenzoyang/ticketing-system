#ifndef TICKET_OPERATIONS_H
#define TICKET_OPERATIONS_H

#include "ticket_list.h"

/**
 * @typedef TicketListOperationFunc
 * @brief Tipo di funzione puntatore per operazioni sulla lista dei ticket.
 *
 * Ogni funzione di questo tipo riceve come argomenti:
 * - la lista dei ticket da elaborare,
 * - un puntatore a un contesto generico (struct) che contiene i parametri
 *   specifici necessari all’operazione.
 */
typedef RVoid (*TicketListOperationFunc)(TicketList *list, const void *context);

/**
 * @brief Esegue un’operazione sulla lista dei ticket in modo atomico e sicuro.
 *
 * Poiché più client o processi possono accedere e modificare contemporaneamente
 * il file che memorizza i ticket, questa funzione garantisce la coerenza dei dati
 * applicando la seguente sequenza:
 *
 * 1. Lettura dello stato corrente della lista dal file.
 * 2. Applicazione dell’operazione richiesta tramite la funzione puntatore `operation`.
 * 3. Scrittura della lista aggiornata nuovamente sul file.
 *
 * L’intera procedura (lettura → operazione → scrittura) è atomica, così da
 * prevenire inconsistenze dovute ad accessi concorrenti.
 *
 * La consistenza dei dati è garantita dal meccanismo di lock:
 * - se `readonly` è true, viene acquisito un lock di sola lettura e nessuna modifica viene scritta sul file;
 * - se `readonly` è false, viene acquisito un lock in scrittura e la lista aggiornata viene salvata.
 *
 * @param filename     Nome del file che contiene la lista dei ticket.
 * @param readonly     Se true, l’operazione viene eseguita in sola lettura
 *                     (lock condiviso, nessuna scrittura sul file).
 * @param sort_order   Criterio di ordinamento da applicare alla lista.
 * @param operation    Funzione che definisce l’operazione da eseguire sulla lista.
 * @param context      Puntatore al contesto che contiene i parametri
 *                     specifici per l’operazione.
 */
RVoid execute_ticket_list_operation(const char *filename, bool readonly, const PrioritySortOrder sort_order, const TicketListOperationFunc operation, const void *context);

/**
 * @struct AddTicketContext
 * @brief Contesto per l’operazione di aggiunta di un nuovo ticket.
 *
 * Contiene le informazioni necessarie per creare e inserire un ticket
 * all’interno della lista.
 */
typedef struct
{
    const char *title;
    const char *description;
    int priority;
    const char *creator;
} AddTicketContext;

RVoid add_ticket_operation(TicketList *list, const void *context);

/**
 * @struct SearchTicketsContext
 * @brief Contesto per l’operazione di ricerca di ticket.
 *
 * Definisce i criteri di ricerca e la lista filtrata in cui verranno
 * memorizzati i risultati.
 */
typedef struct
{
    const char *search_field;
    const void *search_value;
    TicketList *filtered_list;
} SearchTicketsContext;

RVoid search_tickets_operation(TicketList *list, const void *context);

/**
 * @struct GetAllTicketsContext
 * @brief Contesto per l’operazione di recupero di tutti i ticket.
 *
 * Contiene la lista di tutti i ticket recuperati.
 */
typedef struct
{
    TicketList *all_tickets;
} GetAllTicketsContext;

RVoid get_all_tickets_operation(TicketList *list, const void *context);

/**
 * @struct AssignTicketContext
 * @brief Contesto per l’operazione di assegnazione di un ticket a un agente.
 *
 * Contiene l’ID del ticket da assegnare e il nome utente dell’agente a cui
 * il ticket deve essere assegnato.
 */
typedef struct
{
    int ticket_id;
    const char *agent_username;
} AssignTicketContext;

RVoid assign_ticket_operation(TicketList *list, const void *context);

/**
 * @struct ModifyTicketStatusContext
 * @brief Contesto per l’operazione di modifica dello stato di un ticket.
 *
 * Contiene l’ID del ticket da modificare e il nuovo stato da assegnare.
 */
typedef struct
{
    int ticket_id;
    TicketStatus new_status;
} ModifyTicketStatusContext;

RVoid modify_ticket_status_operation(TicketList *list, const void *context);

/**
 * @struct ModifyTicketPriorityContext
 * @brief Contesto per l’operazione di modifica della priorità di un ticket.
 *
 * Contiene l’ID del ticket da modificare e la nuova priorità da assegnare.
 */
typedef struct
{
    int ticket_id;
    TicketPriority new_priority;
} ModifyTicketPriorityContext;

RVoid modify_ticket_priority_operation(TicketList *list, const void *context);

#endif // TICKET_OPERATIONS_H