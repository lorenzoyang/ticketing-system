#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "user_input.h"

/**
 * Funzioni private di supporto
 */
static void clear_input_buffer();
static void print_input_header(const char *title);

RVoid ticket_data_from_client(char *title, const int title_size, char *description, const int description_size, TicketPriority *priority)
{
    if (!title || !description || !priority)
    {
        return RVoid_err("Invalid argument: title, description, or priority is NULL");
    }

    clear_screen();
    print_input_header("CREAZIONE NUOVO TICKET");

    printf("Inserisci il titolo del ticket:\n");
    printf("> ");
    RVoid read_result = read_line(title, title_size);
    if (RVoid_is_err(read_result))
    {
        return read_result;
    }
    if (title[0] == '\0')
    {
        return RVoid_err("Title cannot be empty");
    }

    printf("\nInserisci la descrizione del ticket:\n");
    printf("> ");
    read_result = read_line(description, description_size);
    if (RVoid_is_err(read_result))
    {
        return read_result;
    }
    if (description[0] == '\0')
    {
        return RVoid_err("Description cannot be empty");
    }

    printf("\n");
    RVoid priority_result = ticket_priority_from_client(priority, "Seleziona la priorita del ticket:");
    if (RVoid_is_err(priority_result))
    {
        return priority_result;
    }

    return RVoid_ok();
}

RVoid str_search_value_from_client(const char *field_name, char *search_value, const int search_value_size)
{
    if (!field_name || !search_value)
    {
        return RVoid_err("Invalid argument: field_name or search_value is NULL");
    }

    printf("\nInserisci il valore da cercare per '%s':\n", field_name);
    printf("> ");
    RVoid read_result = read_line(search_value, search_value_size);
    if (RVoid_is_err(read_result))
    {
        return read_result;
    }

    if (search_value[0] == '\0')
    {
        return RVoid_err("Search value cannot be empty");
    }

    return RVoid_ok();
}

RVoid ticket_priority_from_client(TicketPriority *priority, const char *prompt)
{
    if (!priority)
    {
        return RVoid_err("Invalid argument: priority is NULL");
    }

    int priority_input;

    while (1)
    {
        printf("%s\n", prompt);
        printf("   1. Bassa\n");
        printf("   2. Media\n");
        printf("   3. Alta\n");
        printf("---------------------------------------------\n");

        priority_input = read_int("Inserisci il numero corrispondente alla priorita: ");

        if (priority_input >= PRIORITY_LOW && priority_input <= PRIORITY_HIGH)
        {
            *priority = (TicketPriority)priority_input;
            break;
        }
        else
        {
            printf("\n❌ Opzione non valida. Riprova.\n");
            printf("Premi Invio per continuare...");
            getchar();
            printf("\n");
        }
    }

    return RVoid_ok();
}

RVoid ticket_status_from_client(TicketStatus *status, const char *prompt)
{
    if (!status)
    {
        return RVoid_err("Invalid argument: status is NULL");
    }

    int status_input;

    while (1)
    {
        printf("%s\n", prompt);
        printf("   1. Aperto\n");
        printf("   2. In Lavorazione\n");
        printf("   3. Chiuso\n");
        printf("---------------------------------------------\n");

        status_input = read_int("Inserisci il numero corrispondente allo stato: ");

        if (status_input >= STATUS_OPEN && status_input <= STATUS_CLOSED)
        {
            *status = (TicketStatus)status_input;
            break;
        }
        else
        {
            printf("\n❌ Opzione non valida. Riprova.\n");
            printf("Premi Invio per continuare...");
            getchar();
            printf("\n");
        }
    }

    return RVoid_ok();
}

RVoid ticket_id_from_client(int *ticket_id, const char *prompt)
{
    if (!ticket_id)
    {
        return RVoid_err("Invalid argument: ticket_id is NULL");
    }

    *ticket_id = read_int(prompt);

    if (*ticket_id <= 0)
    {
        return RVoid_err("Ticket ID must be a positive number");
    }

    return RVoid_ok();
}

RVoid username_from_client(char *username, const int username_size, const char *prompt)
{
    if (!username)
    {
        return RVoid_err("Invalid argument: username is NULL");
    }

    printf("%s\n", prompt);
    printf("> ");
    RVoid read_result = read_line(username, username_size);
    if (RVoid_is_err(read_result))
    {
        return read_result;
    }

    if (username[0] == '\0')
    {
        return RVoid_err("Username cannot be empty");
    }

    return RVoid_ok();
}

RVoid read_line(char *buffer, const int size)
{
    if (fgets(buffer, size, stdin) == NULL)
    {
        return RVoid_err("Failed to read input");
    }

    size_t len = strlen(buffer);
    if (len > 0 && buffer[len - 1] == '\n')
    {
        buffer[len - 1] = '\0';
    }
    else
    {
        // Se non viene letto un carattere di nuova riga, significa che l'input è stato troncato.
        // Scarta il contenuto rimanente nel buffer.
        clear_input_buffer();
    }

    return RVoid_ok();
}

int read_int(const char *prompt)
{
    char buffer[64];
    long value;
    char *endptr;

    while (1)
    {
        printf("%s", prompt);

        if (!fgets(buffer, sizeof(buffer), stdin))
        {
            printf("\n❌ Errore di input.\n");
            continue;
        }

        if (strlen(buffer) == sizeof(buffer) - 1 && buffer[sizeof(buffer) - 2] != '\n')
        {
            printf("❌ Input troppo lungo. Inserisci un numero più corto.\n");
            // Scarta il contenuto rimanente nel buffer.
            clear_input_buffer();
            continue;
        }

        value = strtol(buffer, &endptr, 10);

        if (endptr == buffer || (*endptr != '\n' && *endptr != '\0'))
        {
            printf("❌ Input non valido. Inserisci un numero.\n");
            continue;
        }

        return (int)value;
    }
}

void clear_screen()
{
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

static void clear_input_buffer()
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
        ;
}

static void print_input_header(const char *title)
{
    printf("\n");
    printf("=============================================================\n");
    printf("%*s%s%*s\n", (int)(32 - strlen(title) / 2), "", title, (int)(32 - strlen(title) / 2), "");
    printf("=============================================================\n");
    printf("\n");
}
