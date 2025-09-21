#ifndef TICKET_H
#define TICKET_H

#include <time.h>
#include <stdbool.h>

#include "user.h"
#include "result.h"
#include "protocol.h"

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

#define INITIAL_TICKET_STATUS STATUS_OPEN

const char *ticket_status_to_string(TicketStatus status);

RVoid validate_ticket_status(int status);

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

const char *ticket_priority_to_string(TicketPriority priority);

RVoid validate_ticket_priority(int priority);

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
    int id; // identificatore univoco del ticket (generato automaticamente)
    char title[MAX_TITLE_LENGTH];
    char description[MAX_DESCRIPTION_LENGTH];
    time_t creation_date;
    TicketPriority priority;
    TicketStatus status;
    char assignee[MAX_USERNAME_LENGTH]; // identificatore dell'user: username
    char creator[MAX_USERNAME_LENGTH];  // identificatore dell'user: username
} Ticket;

const char *format_datetime(time_t timestamp);

typedef Ticket *TicketPtr;
DEFINE_RESULT_TYPE(TicketPtr)

#define ID_FIELD "id"
#define TITLE_FIELD "title"
#define DESCRIPTION_FIELD "description"
#define CREATION_DATE_FIELD "creation_date"
#define PRIORITY_FIELD "priority"
#define STATUS_FIELD "status"
#define ASSIGNEE_FIELD "assignee"
#define CREATOR_FIELD "creator"

#define SEARCH_FIELD "search_field"
#define SEARCH_VALUE "search_value"

#define NEW_STATUS "new_status"
#define NEW_PRIORITY "new_priority"

RTicketPtr ticket_create(const char *title, const char *description, const TicketPriority priority, const char *creator);

void ticket_destroy(const Ticket *ticket);

void ticket_set_next_id(const int next_id);

RVoid ticket_print(const Ticket *ticket, int display_number);

RVoid ticket_update_status(Ticket *ticket, const TicketStatus new_status);

RVoid ticket_update_priority(Ticket *ticket, const TicketPriority new_priority);

#endif // TICKET_H