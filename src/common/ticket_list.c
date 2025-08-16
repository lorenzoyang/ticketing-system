#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#include "ticket_list.h"

TicketList *ticket_list_create(PrioritySortOrder sort_order)
{
    TicketList *list = malloc(sizeof(TicketList));
    if (!list)
    {
        return NULL;
    }

    list->head = NULL;
    list->sort_order = sort_order;
    list->size = 0;

    return list;
}

void ticket_list_destroy(TicketList *list)
{
    if (!list)
        return;

    ticket_list_clear(list);
    free(list);
}

// private function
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

bool ticket_list_insert(TicketList *list, const Ticket *ticket)
{
    if (!list || !ticket)
    {
        return false; // Failed
    }

    // Check if ticket with same title already exists
    if (ticket_list_find_by_title(list, ticket->title) != NULL)
    {
        return false; // Title must be unique
    }

    // Create new node
    TicketNode *new_node = malloc(sizeof(TicketNode));
    if (!new_node)
    {
        return false; // Memory allocation failed
    }

    new_node->ticket = *ticket;
    new_node->next = NULL;

    // If list is empty or new ticket should be first
    if (!list->head || should_insert_before(ticket, &list->head->ticket, list->sort_order))
    {
        new_node->next = list->head;
        list->head = new_node;
        list->size++;
        return true; // Success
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

    return true; // Success
}

bool ticket_list_remove_by_title(TicketList *list, const char *title)
{
    if (!list || !title || !list->head)
    {
        return false; // Failed
    }

    // If head node matches
    if (strcmp(list->head->ticket.title, title) == 0)
    {
        TicketNode *to_delete = list->head;
        list->head = list->head->next;
        free(to_delete);
        list->size--;
        return true;
    }

    // Search for the node to remove
    // head already checked
    TicketNode *current = list->head;
    while (current->next && strcmp(current->next->ticket.title, title) != 0)
    {
        current = current->next;
    }

    if (current->next)
    {
        TicketNode *to_delete = current->next;
        current->next = to_delete->next;
        free(to_delete);
        list->size--;
        return true;
    }

    return false; // Not found
}

Ticket *ticket_list_find_by_title(TicketList *list, const char *title)
{
    if (!list || !title)
    {
        return NULL;
    }

    TicketNode *current = list->head;
    while (current)
    {
        if (strcmp(current->ticket.title, title) == 0)
        {
            return &current->ticket;
        }
        current = current->next;
    }

    return NULL; // Not found
}

// private function
static const char *priority_to_string(TicketPriority priority)
{
    switch (priority)
    {
    case PRIORITY_LOW:
        return "LOW";
    case PRIORITY_MEDIUM:
        return "MEDIUM";
    case PRIORITY_HIGH:
        return "HIGH";
    default:
        return "UNKNOWN";
    }
}

// private function
static const char *status_to_string(TicketStatus status)
{
    switch (status)
    {
    case STATUS_OPEN:
        return "OPEN";
    case STATUS_IN_PROGRESS:
        return "IN_PROGRESS";
    case STATUS_CLOSED:
        return "CLOSED";
    default:
        return "UNKNOWN";
    }
}

void ticket_list_print(const TicketList *list)
{
    if (!list)
    {
        printf("List is NULL\n");
        return;
    }

    printf("=== Ticket List (Priority: %s) ===\n",
           list->sort_order == PRIORITY_ASC ? "LOW->HIGH" : "HIGH->LOW");
    printf("Count: %ld\n", list->size);

    if (!list->head)
    {
        printf("List is empty\n");
        return;
    }

    TicketNode *current = list->head;
    int index = 1;

    while (current)
    {
        printf("\n[%d] Title: %s\n", index, current->ticket.title);
        printf("    Description: %s\n", current->ticket.description);
        printf("    Priority: %s (%d)\n",
               priority_to_string(current->ticket.priority),
               current->ticket.priority);
        printf("    Status: %s\n", status_to_string(current->ticket.status));
        printf("    Created: %s", ctime(&current->ticket.creation_date));
        printf("    Assigned to: %s\n",
               current->ticket.assigned_user_agent ? current->ticket.assigned_user_agent->username : "Unassigned");

        current = current->next;
        index++;
    }
    printf("\n");
}

bool ticket_list_is_empty(const TicketList *list)
{
    return !list || !list->head;
}

size_t ticket_list_size(const TicketList *list)
{
    return list ? list->size : 0;
}

void ticket_list_clear(TicketList *list)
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

    list->head = NULL;
    list->size = 0;
}