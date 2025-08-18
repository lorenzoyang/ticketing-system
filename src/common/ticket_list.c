#include "ticket_list.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

static inline bool should_insert_before(const Ticket *new_ticket, const Ticket *current_ticket, const PrioritySortOrder sort_order)
{
    if (sort_order == PRIORITY_ASC)
    {
        // Per ordine crescente: inserisci se la nuova priorità è minore
        return new_ticket->priority < current_ticket->priority;
    }
    else
    {
        // Per ordine decrescente: inserisci se la nuova priorità è maggiore
        return new_ticket->priority > current_ticket->priority;
    }
}

static TicketNode *create_ticket_node(const Ticket *ticket)
{
    if (!ticket)
        return NULL;

    TicketNode *node = malloc(sizeof(TicketNode));
    if (!node)
        return NULL;

    // Copia i dati del ticket
    node->ticket = *ticket;
    node->next = NULL;

    return node;
}

TicketList *ticket_list_create(const PrioritySortOrder sort_order)
{
    TicketList *list = malloc(sizeof(TicketList));
    if (!list)
        return NULL;

    list->head = NULL;
    list->sort_order = sort_order;
    list->size = 0;

    return list;
}

void ticket_list_destroy(const TicketList *list)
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

    free((void *)list);
}

bool ticket_list_insert(TicketList *list, const Ticket *ticket)
{
    if (!list || !ticket)
        return false;

    TicketNode *new_node = create_ticket_node(ticket);
    if (!new_node)
        return false;

    if (!list->head || should_insert_before(ticket, &list->head->ticket, list->sort_order))
    {
        new_node->next = list->head;
        list->head = new_node;
        list->size++;
        return true;
    }

    TicketNode *current = list->head;
    while (current->next && !should_insert_before(ticket, &current->next->ticket, list->sort_order))
    {
        current = current->next;
    }

    new_node->next = current->next;
    current->next = new_node;
    list->size++;

    return true;
}

bool ticket_list_remove_by_id(TicketList *list, int ticket_id)
{
    if (!list || !list->head)
        return false;

    if (list->head->ticket.id == ticket_id)
    {
        TicketNode *temp = list->head;
        list->head = list->head->next;
        free(temp);
        list->size--;
        return true;
    }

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

    return false;
}

Ticket *ticket_list_find_by_id(const TicketList *list, const int ticket_id)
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

    return NULL;
}

bool ticket_list_update_ticket(TicketList *list, const Ticket *updated_ticket)
{
    if (!list || !updated_ticket)
        return false;

    Ticket *existing = ticket_list_find_by_id(list, updated_ticket->id);
    if (!existing)
        return false;

    if (existing->priority != updated_ticket->priority)
    {
        ticket_list_remove_by_id(list, updated_ticket->id);
        return ticket_list_insert(list, updated_ticket);
    }
    else
    {
        *existing = *updated_ticket;
        return true;
    }
}

size_t ticket_list_size(const TicketList *list)
{
    return list ? list->size : 0;
}

bool ticket_list_is_empty(const TicketList *list)
{
    return list ? (list->head == NULL) : true;
}

TicketList *ticket_list_filter_by_status(const TicketList *list, const TicketStatus status)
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
