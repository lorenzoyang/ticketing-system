#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "ticket_list.h"

// funzione privata (static) di supporto per determinare se un nuovo ticket deve essere inserito prima di un ticket esistente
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

RTicketListPtr ticket_list_create(const PrioritySortOrder sort_order)
{
    TicketList *list = malloc(sizeof(TicketList));
    if (!list)
        return RTicketListPtr_err("Failed to allocate memory for ticket list");

    list->head = NULL;
    list->sort_order = sort_order;
    list->size = 0;

    return RTicketListPtr_ok(list);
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

RVoid ticket_list_insert(TicketList *list, const Ticket *ticket)
{
    if (!list || !ticket)
        return RVoid_err("Invalid arguments: list or ticket is NULL");

    TicketNode *new_node = malloc(sizeof(TicketNode));
    if (!new_node)
        return RVoid_err("Failed to allocate memory for new ticket node");
    new_node->ticket = *ticket;
    new_node->next = NULL;

    if (!list->head || should_insert_before(ticket, &list->head->ticket, list->sort_order))
    {
        new_node->next = list->head;
        list->head = new_node;
        list->size++;
        return RVoid_ok();
    }

    TicketNode *current = list->head;
    while (current->next && !should_insert_before(ticket, &current->next->ticket, list->sort_order))
    {
        current = current->next;
    }

    new_node->next = current->next;
    current->next = new_node;
    list->size++;

    return RVoid_ok();
}

RVoid ticket_list_remove_by_id(TicketList *list, int ticket_id)
{
    if (!list || !list->head)
        return RVoid_err("Invalid arguments: list or head is NULL");

    if (list->head->ticket.id == ticket_id)
    {
        TicketNode *temp = list->head;
        list->head = list->head->next;
        free(temp);
        list->size--;
        return RVoid_ok();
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
        return RVoid_ok();
    }

    return RVoid_err("Ticket with the given ID does not exist");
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

RVoid ticket_list_update_ticket(TicketList *list, const Ticket *updated_ticket)
{
    if (!list || !updated_ticket)
        return RVoid_err("Invalid arguments: list or updated_ticket is NULL");

    Ticket *existing = ticket_list_find_by_id(list, updated_ticket->id);
    if (!existing)
        return RVoid_err("Ticket with the given ID does not exist");

    if (existing->priority != updated_ticket->priority)
    {
        ticket_list_remove_by_id(list, updated_ticket->id);
        return ticket_list_insert(list, updated_ticket);
    }
    else
    {
        *existing = *updated_ticket;
        return RVoid_ok();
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
