#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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
    if (!fputs(json, f))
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
    if (!fputs(json, f))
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