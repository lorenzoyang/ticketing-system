#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <stddef.h>

#include "data_manager.h"
#include "cJSON.h"

RVoid save_user_array_to_file(const UserArray *users, const char *filename)
{
    if (!users || !filename)
    {
        return RVoid_err("Invalid arguments: users or filename is NULL");
    }

    cJSON *json_root = user_array_to_json(users);
    if (json_root == NULL)
    {
        return RVoid_err("Failed to convert user array to JSON");
    }

    char *json = cJSON_PrintUnformatted(json_root);
    cJSON_Delete(json_root);
    if (!json)
    {
        return RVoid_err("Failed to print JSON unformatted");
    }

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
    {
        return RUserArrayPtr_err("Invalid argument: filename is NULL");
    }

    FILE *f = fopen(filename, "rb");
    if (!f)
    {
        return RUserArrayPtr_err("Failed to open file for reading");
    }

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

    RUserArrayPtr user_array_result = user_array_from_json(buffer);
    cJSON_free(buffer);
    return user_array_result;
}

RTicketListPtr load_ticket_list_from_fd(const int fd, PrioritySortOrder sort_order)
{
    if (fd < 0)
    {
        return RTicketListPtr_err("Invalid file descriptor");
    }

    // spostare il puntatore del file all’inizio per prepararsi alla lettura
    if (lseek(fd, 0, SEEK_SET) == -1)
    {
        return RTicketListPtr_err("Failed to seek to file start for reading");
    }

    off_t file_size = lseek(fd, 0, SEEK_END);
    if (file_size < 0)
    {
        return RTicketListPtr_err("Failed to get file size");
    }
    // dopo aver ottenuto la dimensione, tornare di nuovo all’inizio del file
    if (lseek(fd, 0, SEEK_SET) == -1)
    {
        return RTicketListPtr_err("Failed to rewind to file start after getting size");
    }
    if (file_size == 0)
    {
        return ticket_list_create(sort_order); // file vuoto, creare una nuova lista
    }

    char *buffer = malloc((size_t)file_size + 1);
    if (!buffer)
    {
        return RTicketListPtr_err("Failed to allocate memory for file buffer");
    }

    long read_size = read(fd, buffer, (size_t)file_size);
    if (read_size < 0)
    {
        free(buffer);
        return RTicketListPtr_err("Failed to read file");
    }
    if (read_size != file_size)
    {
        free(buffer);
        return RTicketListPtr_err("Failed to read file completely");
    }
    buffer[read_size] = '\0';

    RTicketListPtr ticket_list_result = ticket_list_from_json(buffer);
    cJSON_free(buffer);
    return ticket_list_result;
}

RVoid save_ticket_list_to_fd(int fd, const TicketList *list)
{
    if (!list)
    {
        return RVoid_err("Invalid argument: list is NULL");
    }
    if (fd < 0)
    {
        return RVoid_err("Invalid file descriptor");
    }

    cJSON *json_root = ticket_list_to_json(list);
    if (json_root == NULL)
    {
        return RVoid_err("Failed to convert ticket list to JSON");
    }

    char *json = cJSON_PrintUnformatted(json_root);
    cJSON_Delete(json_root);
    if (!json)
    {
        return RVoid_err("Failed to print JSON unformatted");
    }

    // prima svuotare il file, poi scrivere dall’inizio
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
    {
        return RVoid_err("Failed to write to file");
    }

    if ((size_t)written != json_len)
    {
        return RVoid_err("Failed to write complete JSON to file");
    }

    return RVoid_ok();
}
