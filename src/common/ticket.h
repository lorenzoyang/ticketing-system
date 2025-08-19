#ifndef TICKET_H
#define TICKET_H

#include <time.h>
#include <stdbool.h>

#include "user.h"
#include "result.h"

#define MAX_TITLE_LENGTH 100
#define MAX_DESCRIPTION_LENGTH 256

/**
 * @enum TicketStatus
 * @brief Stato di avanzamento del ticket.
 *
 * Rappresenta le possibili fasi del ciclo di vita di un ticket.
 */
typedef enum
{
    STATUS_OPEN = 1,    // Ticket appena aperto, non ancora preso in carico
    STATUS_IN_PROGRESS, // Ticket in lavorazione da parte di un agente
    STATUS_CLOSED       // Ticket risolto o chiuso
} TicketStatus;

/**
 * @enum TicketPriority
 * @brief Livello di priorità del ticket.
 *
 * Valori numerici crescenti indicano priorità maggiore.
 */
typedef enum
{
    PRIORITY_LOW = 1,
    PRIORITY_MEDIUM,
    PRIORITY_HIGH
} TicketPriority;

/**
 * @struct Ticket
 * @brief Struttura che rappresenta un ticket.
 *
 * Contiene le informazioni principali associate a un ticket:
 * identificatore univoco, titolo, descrizione, data di creazione,
 * priorità, stato, utente creatore e agente assegnato.
 */
typedef struct
{
    int id; // Identificatore univoco del ticket (generato automaticamente)
    char title[MAX_TITLE_LENGTH];
    char description[MAX_DESCRIPTION_LENGTH];
    time_t creation_date;
    TicketPriority priority;
    TicketStatus status;
    char assigned_agent_username[MAX_USERNAME_LENGTH];
    char creator_username[MAX_USERNAME_LENGTH];
} Ticket;

/**
 * @typedef TicketPtr
 * @brief Puntatore a Ticket.
 *
 * Usato insieme al macro {@code DEFINE_RESULT_TYPE} per generare il tipo
 * risultato RTicketPtr (presente in `result.h`).
 */
typedef Ticket *TicketPtr;
/**
 * @brief Tipo risultato per operazioni che restituiscono un TicketPtr.
 */
DEFINE_RESULT_TYPE(TicketPtr)

/**
 * @brief Crea un nuovo ticket.
 *
 * Alloca dinamicamente un oggetto {@link Ticket}, lo inizializza e ne assegna
 * un identificatore univoco incrementale.
 *
 * @param title Titolo del ticket (stringa C, non NULL).
 * @param description Descrizione del ticket (stringa C, non NULL).
 * @param priority Priorità del ticket.
 * @param creator_username Username del creatore (non NULL).
 * @return RTicketPtr risultato: in caso di successo contiene il puntatore al
 *         nuovo Ticket; in caso di errore contiene una stringa descrittiva.
 */
RTicketPtr ticket_create(const char *title, const char *description, const TicketPriority priority, const char *creator_username);

/**
 * @brief Distrugge un ticket precedentemente creato.
 *
 * Libera la memoria associata al ticket. L'oggetto passato non deve più
 * essere utilizzato dopo la chiamata.
 *
 * @param ticket Puntatore al Ticket da rilasciare (può essere NULL).
 */
void ticket_destroy(const Ticket *ticket);

/**
 * @brief Imposta il prossimo ID assegnabile ai ticket.
 *
 * Utile per caricare dati persistenti ed evitare collisioni di ID.
 * Se @p next_id <= 0 la chiamata viene ignorata.
 *
 * @param next_id Nuovo valore del prossimo ID (deve essere > 0 per avere effetto).
 */
void ticket_set_next_id(const int next_id);

#endif // TICKET_H