#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "ticket_list.h"
#include "cJSON.h"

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

RVoid ticket_list_print(const TicketList *list)
{
    if (!list)
        return RVoid_err("Invalid argument: list is NULL");

    if (ticket_list_is_empty(list))
    {
        printf("\n");
        printf("=============================================================\n");
        printf("                       NESSUN TICKET                       \n");
        printf("=============================================================\n");
        printf("\nNon ci sono ticket disponibili al momento.\n");

        return RVoid_ok();
    }

    printf("\n");
    printf("=============================================================\n");
    printf("                      ELENCO TICKET                        \n");
    printf("                      Totale: %zu                          \n", list->size);
    printf("=============================================================\n");

    TicketNode *current = list->head;
    int count = 1;
    while (current)
    {
        const Ticket *t = &current->ticket;

        printf("\n[TICKET #%d]\n", count);
        printf("-------------------------------------------------------------\n");
        printf(" ID: %d\n", t->id);
        printf(" Titolo: %s\n", t->title);
        printf(" Descrizione: %s\n", t->description);
        printf(" Data creazione: %s\n", format_datetime(t->creation_date));
        printf(" Priorita: %s\n", ticket_priority_to_string(t->priority));
        printf(" Stato: %s\n", ticket_status_to_string(t->status));
        printf(" Agente assegnato: %s\n", t->assignee[0] ? t->assignee : "(nessuno)");
        printf(" Creatore: %s\n", t->creator);
        printf("-------------------------------------------------------------\n");

        current = current->next;
        count++;
    }

    printf("\nVisualizzazione completata - %zu ticket mostrati\n", list->size);

    return RVoid_ok();
}

size_t ticket_list_size(const TicketList *list)
{
    return list ? list->size : 0;
}

bool ticket_list_is_empty(const TicketList *list)
{
    return list ? (list->head == NULL) : true;
}

RCharPtr ticket_list_to_json(const TicketList *list)
{
    if (!list)
        return RCharPtr_err("Invalid argument: list is NULL");

    cJSON *root = cJSON_CreateArray();
    if (!root)
        return RCharPtr_err("Failed to create JSON array");

    TicketNode *current = list->head;
    while (current)
    {
        const Ticket *t = &current->ticket;
        cJSON *obj = cJSON_CreateObject();
        if (!obj)
        {
            cJSON_Delete(root);
            return RCharPtr_err("Failed to create JSON object");
        }

        cJSON_AddNumberToObject(obj, ID_FIELD, t->id);
        cJSON_AddStringToObject(obj, TITLE_FIELD, t->title);
        cJSON_AddStringToObject(obj, DESCRIPTION_FIELD, t->description);
        cJSON_AddNumberToObject(obj, CREATION_DATE_FIELD, (double)t->creation_date);
        cJSON_AddNumberToObject(obj, PRIORITY_FIELD, (int)t->priority);
        cJSON_AddNumberToObject(obj, STATUS_FIELD, (int)t->status);
        cJSON_AddStringToObject(obj, ASSIGNEE_FIELD, t->assignee);
        cJSON_AddStringToObject(obj, CREATOR_FIELD, t->creator);
        cJSON_AddItemToArray(root, obj);
        current = current->next;
    }

    char *json = cJSON_Print(root);
    cJSON_Delete(root);
    if (!json)
        return RCharPtr_err("Failed to convert JSON to string");

    return RCharPtr_ok(json);
}

RTicketListPtr ticket_list_from_json(const char *json)
{
    if (!json)
        return RTicketListPtr_err("Invalid argument: json is NULL");

    cJSON *root = cJSON_Parse(json);
    cJSON_free((void *)json);
    if (!root)
        return RTicketListPtr_err("Failed to parse JSON");

    if (!cJSON_IsArray(root))
    {
        cJSON_Delete(root);
        return RTicketListPtr_err("JSON root is not an array");
    }

    RTicketListPtr result_list = ticket_list_create(DEFAULT_PRIORITY_SORT_ORDER);
    if (RTicketListPtr_is_err(result_list))
    {
        cJSON_Delete(root);
        return result_list;
    }
    TicketList *list = result_list.value;

    int count = cJSON_GetArraySize(root);
    int max_id = 0;
    for (int i = 0; i < count; ++i)
    {
        cJSON *item = cJSON_GetArrayItem(root, i);
        if (!item || !cJSON_IsObject(item))
        {
            ticket_list_destroy(list);
            cJSON_Delete(root);
            return RTicketListPtr_err("Invalid JSON object for Ticket");
        }

        cJSON *jid = cJSON_GetObjectItem(item, ID_FIELD);
        cJSON *jtitle = cJSON_GetObjectItem(item, TITLE_FIELD);
        cJSON *jdesc = cJSON_GetObjectItem(item, DESCRIPTION_FIELD);
        cJSON *jcreation = cJSON_GetObjectItem(item, CREATION_DATE_FIELD);
        cJSON *jpriority = cJSON_GetObjectItem(item, PRIORITY_FIELD);
        cJSON *jstatus = cJSON_GetObjectItem(item, STATUS_FIELD);
        cJSON *jassignee = cJSON_GetObjectItem(item, ASSIGNEE_FIELD);
        cJSON *jcreator = cJSON_GetObjectItem(item, CREATOR_FIELD);

        if (!jid || !cJSON_IsNumber(jid) ||
            !jtitle || !cJSON_IsString(jtitle) ||
            !jdesc || !cJSON_IsString(jdesc) ||
            !jcreation || !cJSON_IsNumber(jcreation) ||
            !jpriority || !cJSON_IsNumber(jpriority) ||
            !jstatus || !cJSON_IsNumber(jstatus) ||
            !jassignee || !cJSON_IsString(jassignee) ||
            !jcreator || !cJSON_IsString(jcreator))
        {
            ticket_list_destroy(list);
            cJSON_Delete(root);
            return RTicketListPtr_err("Malformed ticket object");
        }

        Ticket t;
        memset(&t, 0, sizeof(t));
        t.id = (int)cJSON_GetNumberValue(jid);
        if (t.id > max_id)
            max_id = t.id;
        snprintf(t.title, MAX_TITLE_LENGTH, "%s", cJSON_GetStringValue(jtitle));
        snprintf(t.description, MAX_DESCRIPTION_LENGTH, "%s", cJSON_GetStringValue(jdesc));
        t.creation_date = (time_t)cJSON_GetNumberValue(jcreation);
        t.priority = (TicketPriority)(int)cJSON_GetNumberValue(jpriority);
        t.status = (TicketStatus)(int)cJSON_GetNumberValue(jstatus);
        snprintf(t.assignee, MAX_USERNAME_LENGTH, "%s", cJSON_GetStringValue(jassignee));
        snprintf(t.creator, MAX_USERNAME_LENGTH, "%s", cJSON_GetStringValue(jcreator));

        RVoid r = ticket_list_insert(list, &t);
        if (RVoid_is_err(r))
        {
            ticket_list_destroy(list);
            cJSON_Delete(root);
            return RTicketListPtr_err(r.err_msg);
        }
    }

    // imposta l'ID del prossimo ticket a max_id + 1 per evitare collisioni
    if (max_id > 0)
    {
        ticket_set_next_id(max_id + 1);
    }

    cJSON_Delete(root);
    return RTicketListPtr_ok(list);
}

/**
 * Le funzioni private di ricerca
 */

// Funzione privata di ricerca per il creatore del ticket
static RVoid search_ticket_by_creator(const Ticket *ticket, const void *search_value)
{
    const char *search_creator = (const char *)search_value;
    if (strcmp(ticket->creator, search_creator) == 0)
        return RVoid_ok();
    return RVoid_err("No match found");
}

// Funzione privata di ricerca per il titolo del ticket
static RVoid search_ticket_by_title(const Ticket *ticket, const void *search_value)
{
    const char *search_title = (const char *)search_value;
    if (strcmp(ticket->title, search_title) == 0)
        return RVoid_ok();
    return RVoid_err("No match found");
}

// Funzione privata di ricerca per la priorità del ticket
static RVoid search_ticket_by_priority(const Ticket *ticket, const void *search_value)
{
    const int search_priority = *((const int *)search_value);
    if ((int)ticket->priority == search_priority)
        return RVoid_ok();
    return RVoid_err("No match found");
}

// Funzione privata di ricerca per lo stato del ticket
static RVoid search_ticket_by_status(const Ticket *ticket, const void *search_value)
{
    const int search_status = *((const int *)search_value);
    if ((int)ticket->status == search_status)
        return RVoid_ok();
    return RVoid_err("No match found");
}

// Funzione privata di ricerca per l'agente assegnato del ticket
static RVoid search_ticket_by_assignee(const Ticket *ticket, const void *search_value)
{
    const char *search_assignee = (const char *)search_value;
    if (strcmp(ticket->assignee, search_assignee) == 0)
        return RVoid_ok();
    return RVoid_err("No match found");
}

RTicketListPtr ticket_list_filter_by_field(const TicketList *list, const char *search_field, const void *search_value)
{
    if (!list || !search_field || !search_value)
        return RTicketListPtr_err("Invalid arguments: list, search_field or search_value is NULL");

    TicketSearchFunc search_func = NULL;
    if (strcmp(search_field, CREATOR_FIELD) == 0)
    {
        search_func = search_ticket_by_creator;
    }
    else if (strcmp(search_field, TITLE_FIELD) == 0)
    {
        search_func = search_ticket_by_title;
    }
    else if (strcmp(search_field, PRIORITY_FIELD) == 0)
    {
        search_func = search_ticket_by_priority;
    }
    else if (strcmp(search_field, STATUS_FIELD) == 0)
    {
        search_func = search_ticket_by_status;
    }
    else if (strcmp(search_field, ASSIGNEE_FIELD) == 0)
    {
        search_func = search_ticket_by_assignee;
    }

    if (!search_func)
        return RTicketListPtr_err("Invalid search field");

    RTicketListPtr create_result = ticket_list_create(list->sort_order);
    if (RTicketListPtr_is_err(create_result))
        return RTicketListPtr_err("Failed to create filtered ticket list");

    TicketList *filtered_tickets = create_result.value;

    TicketNode *current = list->head;
    while (current)
    {
        RVoid match_result = search_func(&current->ticket, search_value);
        if (RVoid_is_ok(match_result))
        {
            RVoid insert_result = ticket_list_insert(filtered_tickets, &current->ticket);
            if (RVoid_is_err(insert_result))
            {
                ticket_list_destroy(filtered_tickets);
                return RTicketListPtr_err(insert_result.err_msg);
            }
        }
        current = current->next;
    }

    return RTicketListPtr_ok(filtered_tickets);
}

RTicketListPtr ticket_list_clone(const TicketList *list)
{
    if (!list)
        return RTicketListPtr_err("Invalid arguments: list is NULL");

    RTicketListPtr clone_result = ticket_list_create(list->sort_order);
    if (RTicketListPtr_is_err(clone_result))
        return clone_result;

    TicketList *clone = clone_result.value;

    TicketNode *current = list->head;
    while (current)
    {
        RVoid insert_result = ticket_list_insert(clone, &current->ticket);
        if (RVoid_is_err(insert_result))
        {
            ticket_list_destroy(clone);
            return RTicketListPtr_err(insert_result.err_msg);
        }
        current = current->next;
    }

    return RTicketListPtr_ok(clone);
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
