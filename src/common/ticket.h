#ifndef TICKET_H
#define TICKET_H

#include <time.h>
#include <stdbool.h>

#include "user.h"

#define MAX_TITLE_LENGTH 100
#define MAX_DESCRIPTION_LENGTH 256

/**
 * @enum TicketStatus
 * @brief Lifecycle status of a ticket.
 */
typedef enum
{
    STATUS_OPEN = 1,
    STATUS_IN_PROGRESS,
    STATUS_CLOSED
} TicketStatus;

/**
 * @enum TicketPriority
 * @brief Priority levels for a ticket.
 */
typedef enum
{
    PRIORITY_LOW = 1,
    PRIORITY_MEDIUM,
    PRIORITY_HIGH
} TicketPriority;

/**
 * @struct Ticket
 * @brief Represents a single support ticket.
 *
 * Fields:
 *  - id: unique identifier assigned by ticket_create / ticket_set_next_id.
 *  - title: short title describing the issue.
 *  - description: detailed description of the issue.
 *  - creation_date: time_t when the ticket was created.
 *  - priority: priority level.
 *  - status: current status.
 *  - assigned_agent_username: username of assigned agent (empty string if none).
 *  - creator_username: username of the user who created the ticket.
 */
typedef struct
{
    int id;
    char title[MAX_TITLE_LENGTH];
    char description[MAX_DESCRIPTION_LENGTH];
    time_t creation_date;
    TicketPriority priority;
    TicketStatus status;
    char assigned_agent_username[MAX_USERNAME_LENGTH];
    char creator_username[MAX_USERNAME_LENGTH];
} Ticket;

/**
 * @brief Create a new ticket.
 * @param title Null-terminated title (must be shorter than MAX_TITLE_LENGTH).
 * @param description Null-terminated description (must be shorter than MAX_DESCRIPTION_LENGTH).
 * @param priority Priority for the ticket.
 * @param creator_username Username of the creator (must be shorter than MAX_USERNAME_LENGTH).
 * @return Pointer to an allocated Ticket on success, or NULL on invalid args or allocation failure.
 */
Ticket *ticket_create(const char *title, const char *description, const TicketPriority priority, const char *creator_username);

/**
 * @brief Free a ticket allocated by ticket_create.
 * @param ticket Pointer returned by ticket_create (NULL allowed).
 */
void ticket_destroy(const Ticket *ticket);

/**
 * @brief Set the next ticket id to be used by ticket_create.
 * @param next_id Next ID value (must be > 0).
 */
void ticket_set_next_id(const int next_id);

#endif // TICKET_H