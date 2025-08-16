#include "ticket_list.h"
#include <stdio.h>
#include <string.h>

// Private helper function to determine insertion order
static inline bool should_insert_before(const Ticket *new_ticket, const Ticket *current_ticket, PrioritySortOrder sort_order)
{
    if (sort_order == PRIORITY_ASC)
    {
        // For ascending order: insert if new priority is smaller
        return new_ticket->priority < current_ticket->priority;
    }
    else
    {
        // For descending order: insert if new priority is larger
        return new_ticket->priority > current_ticket->priority;
    }
}

// Private helper function to create a new ticket node
static TicketNode *create_ticket_node(const Ticket *ticket)
{
    if (!ticket)
        return NULL;

    TicketNode *node = malloc(sizeof(TicketNode));
    if (!node)
        return NULL;

    // Copy ticket data
    node->ticket = *ticket;
    node->next = NULL;

    return node;
}

// Initialize an empty ticket list
TicketList *ticket_list_create(PrioritySortOrder sort_order)
{
    TicketList *list = malloc(sizeof(TicketList));
    if (!list)
        return NULL;

    list->head = NULL;
    list->sort_order = sort_order;
    list->size = 0;

    return list;
}

// Destroy the entire list and free all memory
void ticket_list_destroy(TicketList *list)
{
    if (!list)
        return;

    TicketNode *current = list->head;
    while (current)
    {
        TicketNode *next = current->next;
        free(current);
        current = next;
    }

    free(list);
}

// Insert a ticket maintaining priority sort order
bool ticket_list_insert(TicketList *list, const Ticket *ticket)
{
    if (!list || !ticket)
        return false;

    TicketNode *new_node = create_ticket_node(ticket);
    if (!new_node)
        return false;

    // If list is empty or new ticket should be first
    if (!list->head || should_insert_before(ticket, &list->head->ticket, list->sort_order))
    {
        new_node->next = list->head;
        list->head = new_node;
        list->size++;
        return true;
    }

    // Find the correct position to insert
    TicketNode *current = list->head;
    while (current->next && !should_insert_before(ticket, &current->next->ticket, list->sort_order))
    {
        current = current->next;
    }

    // Insert after current
    new_node->next = current->next;
    current->next = new_node;
    list->size++;

    return true;
}

// Remove a ticket by ID
bool ticket_list_remove_by_id(TicketList *list, int ticket_id)
{
    if (!list || !list->head)
        return false;

    // If head is the ticket to remove
    if (list->head->ticket.id == ticket_id)
    {
        TicketNode *temp = list->head;
        list->head = list->head->next;
        free(temp);
        list->size--;
        return true;
    }

    // Search for the ticket to remove
    TicketNode *current = list->head;
    while (current->next && current->next->ticket.id != ticket_id)
    {
        current = current->next;
    }

    if (current->next)
    {
        TicketNode *temp = current->next;
        current->next = temp->next;
        free(temp);
        list->size--;
        return true;
    }

    return false; // Ticket not found
}

// Find a ticket by ID
Ticket *ticket_list_find_by_id(TicketList *list, int ticket_id)
{
    if (!list)
        return NULL;

    TicketNode *current = list->head;
    while (current)
    {
        if (current->ticket.id == ticket_id)
        {
            return &current->ticket;
        }
        current = current->next;
    }

    return NULL; // Ticket not found
}

// Update an existing ticket (maintains sort order if priority changes)
bool ticket_list_update_ticket(TicketList *list, const Ticket *updated_ticket)
{
    if (!list || !updated_ticket)
        return false;

    // Find and remove the old ticket
    Ticket *existing = ticket_list_find_by_id(list, updated_ticket->id);
    if (!existing)
        return false;

    // Check if priority changed - if so, we need to remove and re-insert
    if (existing->priority != updated_ticket->priority)
    {
        ticket_list_remove_by_id(list, updated_ticket->id);
        return ticket_list_insert(list, updated_ticket);
    }
    else
    {
        // Priority unchanged, just update in place
        *existing = *updated_ticket;
        return true;
    }
}

// Get the size of the list
size_t ticket_list_size(const TicketList *list)
{
    return list ? list->size : 0;
}

// Check if the list is empty
bool ticket_list_is_empty(const TicketList *list)
{
    return list ? (list->head == NULL) : true;
}

// Get all tickets with a specific status
TicketList *ticket_list_filter_by_status(const TicketList *list, TicketStatus status)
{
    if (!list)
        return NULL;

    TicketList *filtered_list = ticket_list_create(list->sort_order);
    if (!filtered_list)
        return NULL;

    TicketNode *current = list->head;
    while (current)
    {
        if (current->ticket.status == status)
        {
            if (!ticket_list_insert(filtered_list, &current->ticket))
            {
                ticket_list_destroy(filtered_list);
                return NULL;
            }
        }
        current = current->next;
    }

    return filtered_list;
}

// Get all tickets assigned to a specific agent
TicketList *ticket_list_filter_by_agent(const TicketList *list, const char *agent_username)
{
    if (!list || !agent_username)
        return NULL;

    TicketList *filtered_list = ticket_list_create(list->sort_order);
    if (!filtered_list)
        return NULL;

    TicketNode *current = list->head;
    while (current)
    {
        if (strcmp(current->ticket.assigned_agent_username, agent_username) == 0)
        {
            if (!ticket_list_insert(filtered_list, &current->ticket))
            {
                ticket_list_destroy(filtered_list);
                return NULL;
            }
        }
        current = current->next;
    }

    return filtered_list;
}

// Get all tickets created by a specific user
TicketList *ticket_list_filter_by_creator(const TicketList *list, const char *creator_username)
{
    if (!list || !creator_username)
        return NULL;

    TicketList *filtered_list = ticket_list_create(list->sort_order);
    if (!filtered_list)
        return NULL;

    TicketNode *current = list->head;
    while (current)
    {
        if (strcmp(current->ticket.creator_username, creator_username) == 0)
        {
            if (!ticket_list_insert(filtered_list, &current->ticket))
            {
                ticket_list_destroy(filtered_list);
                return NULL;
            }
        }
        current = current->next;
    }

    return filtered_list;
}
