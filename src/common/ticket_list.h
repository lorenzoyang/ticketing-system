#ifndef TICKET_LIST_H
#define TICKET_LIST_H

#include <stdbool.h>

#include "ticket.h"

/**
 * @struct TicketNode
 * @brief Node in a singly-linked list that stores a Ticket.
 *
 * The node stores a copy of the Ticket value. Nodes are allocated and freed
 * by the list implementation; callers receive pointers to Ticket values that
 * are valid until the node is removed or the list is destroyed.
 */
typedef struct TicketNode
{
    Ticket ticket;
    struct TicketNode *next;
} TicketNode;

/**
 * @enum PrioritySortOrder
 * @brief Sort order used by the ticket list to keep tickets ordered by priority.
 *
 * PRIORITY_ASC  - lower numeric priority values come first (ascending).
 * PRIORITY_DESC - higher numeric priority values come first (descending).
 */
typedef enum
{
    PRIORITY_ASC = 0,
    PRIORITY_DESC = 1
} PrioritySortOrder;

/**
 * @struct TicketList
 * @brief An ordered, singly-linked container of Ticket elements.
 *
 * Fields:
 *  - head: Pointer to the first node in the list (NULL when empty).
 *  - sort_order: Determines ordering by ticket->priority.
 *  - size: Number of tickets currently stored.
 *
 * The list stores copies of Ticket values inside nodes. The API is responsible
 * for allocating and freeing TicketList and its nodes.
 */
typedef struct
{
    TicketNode *head;
    PrioritySortOrder sort_order;
    size_t size;
} TicketList;

/**
 * @brief Create a ticket list with given priority sort order.
 * @param sort_order Order for priority sorting (PRIORITY_ASC or PRIORITY_DESC).
 * @return Allocated TicketList or NULL on failure.
 */
TicketList *ticket_list_create(const PrioritySortOrder sort_order);

/**
 * @brief Destroy a TicketList and free all nodes.
 * @param list List to destroy (NULL allowed).
 */
void ticket_list_destroy(const TicketList *list);

/**
 * @brief Insert a ticket into the list, preserving priority order.
 * @param list Target list.
 * @param ticket Ticket to insert (copied into a new node).
 * @return true on success, false on invalid args or allocation failure.
 */
bool ticket_list_insert(TicketList *list, const Ticket *ticket);

/**
 * @brief Remove a ticket with the given id from the list.
 * @param list Target list.
 * @param ticket_id ID of ticket to remove.
 * @return true if removed, false if not found or invalid args.
 */
bool ticket_list_remove_by_id(TicketList *list, int ticket_id);

/**
 * @brief Find a ticket by id.
 * @param list Target list.
 * @param ticket_id ID to search.
 * @return Pointer to ticket within the list, or NULL if not found.
 *
 * Note: the returned pointer is valid until the ticket is removed or the list is destroyed.
 */
Ticket *ticket_list_find_by_id(const TicketList *list, const int ticket_id);

/**
 * @brief Update an existing ticket in the list. If priority changed, the ticket
 *        is reinserted to maintain ordering.
 * @param list Target list.
 * @param updated_ticket Ticket containing updated fields (must have valid id).
 * @return true on success, false if ticket not found or invalid args.
 */
bool ticket_list_update_ticket(TicketList *list, const Ticket *updated_ticket);

/**
 * @brief Number of tickets in the list.
 */
size_t ticket_list_size(const TicketList *list);

/**
 * @brief Check whether the list is empty.
 */
bool ticket_list_is_empty(const TicketList *list);

/**
 * @brief Create a new list with tickets filtered by status.
 * @return New TicketList containing copies of matching tickets, or NULL on error.
 */
TicketList *ticket_list_filter_by_status(const TicketList *list, const TicketStatus status);

/**
 * @brief Create a new list with tickets assigned to agent_username.
 */
TicketList *ticket_list_filter_by_agent(const TicketList *list, const char *agent_username);

/**
 * @brief Create a new list with tickets created by creator_username.
 */
TicketList *ticket_list_filter_by_creator(const TicketList *list, const char *creator_username);

#endif // TICKET_LIST_H