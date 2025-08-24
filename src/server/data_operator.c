#include <fcntl.h>
#include <unistd.h>

#include "data_operator.h"
#include "data_manager.h"

RVoid execute_ticket_list_operation(const char *filename, const PrioritySortOrder sort_order, const TicketListOperation operation, const void *context)
{
    if (!filename || !operation)
        return RVoid_err("Invalid arguments: filename or operation is NULL");

    int fd = -1;
    TicketList *list = NULL;
    RVoid return_status = RVoid_ok(); // valore di ritorno predefinito: ok

    fd = open(filename, O_RDWR | O_CREAT, 0666);
    if (fd == -1)
    {
        return_status = RVoid_err("Failed to open file");
        goto cleanup;
    }

    // Acquisire un lock di scrittura bloccante
    struct flock lock = {
        .l_type = F_WRLCK,
        .l_whence = SEEK_SET,
        .l_start = 0,
        .l_len = 0 // bloccare l’intero file
    };
    if (fcntl(fd, F_SETLKW, &lock) == -1)
    {
        return_status = RVoid_err("Failed to acquire file lock");
        goto cleanup;
    }

    // --- Inizio sezione critica ---

    // Caricare i dati dal file
    RTicketListPtr result_list = load_ticket_list_from_fd(fd, sort_order);
    if (RTicketListPtr_is_err(result_list))
    {
        return_status = RVoid_err(result_list.err_msg);
        goto cleanup_unlock; // caricamento fallito, sbloccare prima di uscire
    }
    list = result_list.value;

    // Eseguire l'operazione definita dall'utente
    RVoid op_status = operation(list, context);
    if (RVoid_is_err(op_status))
    {
        return_status = op_status;
        goto cleanup_unlock;
    }

    // Scrivere i dati modificati nel file
    RVoid save_status = save_ticket_list_to_fd(fd, list);
    if (RVoid_is_err(save_status))
    {
        return_status = save_status;
        goto cleanup_unlock;
    }

    // --- Fine sezione critica ---

cleanup_unlock:
    // Rilasciare il lock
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

RVoid add_ticket_operation(TicketList *list, const AddTicketContext *context)
{
    if (!list || !context)
        return RVoid_err("Invalid arguments: list or context is NULL");

    RTicketPtr result_ticket = ticket_create(context->title, context->description, context->priority, context->creator);
    if (RTicketPtr_is_err(result_ticket))
        return RVoid_err(result_ticket.err_msg);
    Ticket *new_ticket = result_ticket.value;

    RVoid insert_result = ticket_list_insert(list, new_ticket);
    if (RVoid_is_err(insert_result))
    {
        ticket_destroy(new_ticket);
        return RVoid_err(insert_result.err_msg);
    }

    return RVoid_ok();
}