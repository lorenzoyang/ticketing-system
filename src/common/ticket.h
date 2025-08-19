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

typedef Ticket *TicketPtr;
DEFINE_RESULT_TYPE(TicketPtr)

RTicketPtr ticket_create(const char *title, const char *description, const TicketPriority priority, const char *creator_username);

void ticket_destroy(const Ticket *ticket);

void ticket_set_next_id(const int next_id);

#endif // TICKET_H