#include <fcntl.h>
#include <string.h>
#include <unistd.h>

#include "data_operator.h"
#include "data_manager.h"

RVoid execute_ticket_list_operation(const char *filename, bool readonly, const PrioritySortOrder sort_order, const TicketListOperationFunc operation, const void *context)
{
    if (!filename || !operation)
    {
        return RVoid_err("Invalid arguments: filename or operation is NULL");
    }

    int fd = -1;
    TicketList *list = NULL;
    RVoid return_status = RVoid_ok(); // valore di ritorno predefinito: ok

    int open_flags = readonly ? O_RDONLY : (O_RDWR | O_CREAT);
    fd = open(filename, open_flags, 0666);
    if (fd == -1)
    {
        return_status = RVoid_err("Failed to open file");
        goto cleanup;
    }

    // acquisire un lock di scrittura bloccante
    struct flock lock = {
        .l_type = readonly ? F_RDLCK : F_WRLCK,
        .l_whence = SEEK_SET,
        .l_start = 0,
        .l_len = 0 // bloccare l’intero file
    };
    if (fcntl(fd, F_SETLKW, &lock) == -1)
    {
        return_status = RVoid_err("Failed to acquire file lock");
        goto cleanup;
    }

    // --- inizio sezione critica ---

    // caricare i dati dal file
    RTicketListPtr result_list = load_ticket_list_from_fd(fd, sort_order);
    if (RTicketListPtr_is_err(result_list))
    {
        return_status = RVoid_err(result_list.err_msg);
        goto cleanup_unlock; // caricamento fallito, sbloccare prima di uscire
    }
    list = result_list.value;

    // eseguire l'operazione definita dall'utente
    RVoid op_status = operation(list, context);
    if (RVoid_is_err(op_status))
    {
        return_status = op_status;
        goto cleanup_unlock;
    }

    if (!readonly)
    {
        // scrivere i dati modificati nel file
        RVoid save_status = save_ticket_list_to_fd(fd, list);
        if (RVoid_is_err(save_status))
        {
            return_status = save_status;
            goto cleanup_unlock;
        }
    }

    // --- fine sezione critica ---

cleanup_unlock:
    // rilasciare il lock
    lock.l_type = F_UNLCK;
    if (fcntl(fd, F_SETLK, &lock) == -1)
    {
        if (!RVoid_is_err(return_status))
        {
            return_status = RVoid_err("Operation succeeded but failed to release the lock");
        }
    }

cleanup:
    if (fd != -1)
    {
        close(fd);
    }
    if (list)
    {
        ticket_list_destroy(list);
    }

    return return_status;
}

RVoid add_ticket_operation(TicketList *list, const void *context)
{
    if (!list || !context)
    {
        return RVoid_err("Invalid arguments: list or context is NULL");
    }

    const AddTicketContext *add_ticket_context = (const AddTicketContext *)context;

    RTicketPtr result_ticket = ticket_create(
        add_ticket_context->title,
        add_ticket_context->description,
        add_ticket_context->priority,
        add_ticket_context->creator);
    if (RTicketPtr_is_err(result_ticket))
        return RVoid_err(result_ticket.err_msg);
    Ticket *new_ticket = result_ticket.value;

    RVoid insert_result = ticket_list_insert(list, new_ticket);
    ticket_destroy(new_ticket);
    return insert_result;
}

RVoid search_tickets_operation(TicketList *list, const void *context)
{
    if (!list || !context)
    {
        return RVoid_err("Invalid arguments: list or context is NULL");
    }

    SearchTicketsContext *search_tickets_context = (SearchTicketsContext *)context;

    RTicketListPtr result_filtered_list = ticket_list_filter_by_field(list, search_tickets_context->search_field, search_tickets_context->search_value);
    if (RTicketListPtr_is_err(result_filtered_list))
    {
        return RVoid_err(result_filtered_list.err_msg);
    }

    TicketList *filtered_list = result_filtered_list.value;
    search_tickets_context->filtered_list = filtered_list;

    return RVoid_ok();
}

RVoid get_all_tickets_operation(TicketList *list, const void *context)
{
    if (!list || !context)
    {
        return RVoid_err("Invalid arguments: list or context is NULL");
    }

    GetAllTicketsContext *get_all_tickets_context = (GetAllTicketsContext *)context;

    RTicketListPtr result_all_tickets = ticket_list_clone(list);
    if (RTicketListPtr_is_err(result_all_tickets))
    {
        return RVoid_err(result_all_tickets.err_msg);
    }

    get_all_tickets_context->all_tickets = result_all_tickets.value;

    return RVoid_ok();
}

RVoid assign_ticket_operation(TicketList *list, const void *context)
{
    if (!list || !context)
    {
        return RVoid_err("Invalid arguments: list or context is NULL");
    }

    const AssignTicketContext *assign_ticket_context = (const AssignTicketContext *)context;

    Ticket *ticket = ticket_list_find_by_id(list, assign_ticket_context->ticket_id);
    if (!ticket)
    {
        return RVoid_err("Invalid ticket ID: not found");
    }

    RUserArrayPtr users_result = load_user_array_from_file(USERS_JSON);
    if (RUserArrayPtr_is_err(users_result))
    {
        return RVoid_err(users_result.err_msg);
    }

    UserArray *users = users_result.value;
    User *agent = user_array_find_by_username(users, assign_ticket_context->agent_username);
    user_array_destroy(users);

    if (!agent)
    {
        return RVoid_err("Invalid agent username: not found");
    }

    strncpy(ticket->assignee, assign_ticket_context->agent_username, MAX_USERNAME_LENGTH - 1);
    ticket->assignee[MAX_USERNAME_LENGTH - 1] = '\0';

    return RVoid_ok();
}

RVoid modify_ticket_status_operation(TicketList *list, const void *context)
{
    if (!list || !context)
    {
        return RVoid_err("Invalid arguments: list or context is NULL");
    }

    const ModifyTicketStatusContext *modify_ticket_status_context = (const ModifyTicketStatusContext *)context;

    Ticket *ticket = ticket_list_find_by_id(list, modify_ticket_status_context->ticket_id);
    if (!ticket)
    {
        return RVoid_err("Invalid ticket ID: not found");
    }

    return ticket_update_status(ticket, modify_ticket_status_context->new_status);
}

RVoid modify_ticket_priority_operation(TicketList *list, const void *context)
{
    if (!list || !context)
    {
        return RVoid_err("Invalid arguments: list or context is NULL");
    }

    const ModifyTicketPriorityContext *modify_ticket_priority_context = (const ModifyTicketPriorityContext *)context;

    Ticket *ticket = ticket_list_find_by_id(list, modify_ticket_priority_context->ticket_id);
    if (!ticket)
    {
        return RVoid_err("Invalid ticket ID: not found");
    }

    return ticket_update_priority(ticket, modify_ticket_priority_context->new_priority);
}