#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <stddef.h>

#include "data_manager.h"
#include "cJSON.h"

RVoid save_user_array_to_file(const UserArray *users, const char *filename)
{
    if (!users || !filename)
        return RVoid_err("Invalid arguments: users or filename is NULL");

    RCharPtr result = user_array_to_json(users);
    if (RCharPtr_is_err(result))
        return RVoid_err(result.err_msg);

    char *json = result.value;

    FILE *f = fopen(filename, "wb");
    if (!f)
    {
        cJSON_free(json);
        return RVoid_err("Failed to open file for writing");
    }
    if (fputs(json, f) == EOF)
    {
        fclose(f);
        cJSON_free(json);
        return RVoid_err("Failed to write JSON to file");
    }

    fclose(f);
    cJSON_free(json);
    return RVoid_ok();
}

RUserArrayPtr load_user_array_from_file(const char *filename)
{
    if (!filename)
        return RUserArrayPtr_err("Invalid argument: filename is NULL");

    FILE *f = fopen(filename, "rb");
    if (!f)
        return RUserArrayPtr_err("Failed to open file for reading");

    fseek(f, 0, SEEK_END);
    long file_size = ftell(f);
    rewind(f);

    if (file_size <= 0)
    {
        fclose(f);
        return RUserArrayPtr_err("File is empty or invalid");
    }

    char *buffer = malloc((size_t)file_size + 1);
    if (!buffer)
    {
        fclose(f);
        return RUserArrayPtr_err("Failed to allocate memory for file buffer");
    }

    size_t read_size = fread(buffer, 1, (size_t)file_size, f);
    fclose(f);

    if (read_size != (size_t)file_size)
    {
        free(buffer);
        return RUserArrayPtr_err("Failed to read file completely");
    }
    buffer[read_size] = '\0';

    return user_array_from_json(buffer);
}

RVoid save_ticket_list_to_file(const TicketList *list, const char *filename)
{
    if (!list || !filename)
        return RVoid_err("Invalid arguments: list or filename is NULL");

    RCharPtr result = ticket_list_to_json(list);
    if (RCharPtr_is_err(result))
        return RVoid_err(result.err_msg);

    char *json = result.value;

    FILE *f = fopen(filename, "wb");
    if (!f)
    {
        cJSON_free(json);
        return RVoid_err("Failed to open file for writing");
    }
    if (fputs(json, f) == EOF)
    {
        fclose(f);
        cJSON_free(json);
        return RVoid_err("Failed to write JSON to file");
    }

    fclose(f);
    cJSON_free(json);
    return RVoid_ok();
}

RTicketListPtr load_ticket_list_from_file(const char *filename, PrioritySortOrder sort_order)
{
    if (!filename)
        return RTicketListPtr_err("Invalid argument: filename is NULL");

    FILE *f = fopen(filename, "rb");
    if (!f)
        return RTicketListPtr_err("Failed to open file for reading");

    fseek(f, 0, SEEK_END);
    long file_size = ftell(f);
    rewind(f);

    if (file_size < 0)
    {
        fclose(f);
        return RTicketListPtr_err("Failed to get file size");
    }

    if (file_size == 0)
    {
        fclose(f);
        RTicketListPtr result = ticket_list_create(sort_order);
        return result;
    }

    char *buffer = malloc((size_t)file_size + 1);
    if (!buffer)
    {
        fclose(f);
        return RTicketListPtr_err("Failed to allocate memory for file buffer");
    }

    size_t read_size = fread(buffer, 1, (size_t)file_size, f);
    fclose(f);

    if (read_size != (size_t)file_size)
    {
        free(buffer);
        return RTicketListPtr_err("Failed to read file completely");
    }
    buffer[read_size] = '\0';

    return ticket_list_from_json(buffer);
}

RTicketListPtr load_ticket_list_from_fd(const int fd, PrioritySortOrder sort_order)
{
    if (fd < 0)
        return RTicketListPtr_err("Invalid file descriptor");

    // Spostare il puntatore del file all’inizio per prepararsi alla lettura
    if (lseek(fd, 0, SEEK_SET) == -1)
        return RTicketListPtr_err("Failed to seek to file start for reading");

    off_t file_size = lseek(fd, 0, SEEK_END);
    if (file_size < 0)
        return RTicketListPtr_err("Failed to get file size");
    // Dopo aver ottenuto la dimensione, tornare di nuovo all’inizio del file
    if (lseek(fd, 0, SEEK_SET) == -1)
        return RTicketListPtr_err("Failed to rewind to file start after getting size");
    if (file_size == 0)
        return ticket_list_create(sort_order); // File vuoto, creare una nuova lista

    char *buffer = malloc((size_t)file_size + 1);
    if (!buffer)
        return RTicketListPtr_err("Failed to allocate memory for file buffer");

    long read_size = read(fd, buffer, (size_t)file_size);
    if (read_size < 0)
    {
        free(buffer);
        return RTicketListPtr_err("An error occurred while reading the file");
    }
    if (read_size != file_size)
    {
        free(buffer);
        return RTicketListPtr_err("Failed to read file completely");
    }
    buffer[read_size] = '\0';

    return ticket_list_from_json(buffer);
}

RVoid save_ticket_list_to_fd(int fd, const TicketList *list)
{
    if (!list)
        return RVoid_err("Invalid argument: list is NULL");
    if (fd < 0)
        return RVoid_err("Invalid file descriptor");

    RCharPtr result = ticket_list_to_json(list);
    if (R_is_err(result))
        return RVoid_err(result.err_msg);

    char *json = result.value;

    // Prima svuotare il file, poi scrivere dall’inizio
    if (ftruncate(fd, 0) != 0)
    {
        cJSON_free(json);
        return RVoid_err("Failed to truncate file");
    }
    if (lseek(fd, 0, SEEK_SET) == -1)
    {
        cJSON_free(json);
        return RVoid_err("Failed to seek to beginning of file for writing");
    }

    size_t json_len = strlen(json);
    long written = write(fd, json, json_len);
    cJSON_free(json);

    if (written == -1)
        return RVoid_err("Failed to write to file");

    if ((size_t)written != json_len)
        return RVoid_err("Failed to write complete JSON to file");

    return RVoid_ok();
}

RVoid execute_ticket_list_operation(const char *filename, const PrioritySortOrder sort_order, const TicketListOperation operation, const CreateTicketContext *context)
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
        perror("fcntl(F_SETLKW)");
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