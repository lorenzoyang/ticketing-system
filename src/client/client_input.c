#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "client_input.h"

static void clear_input_buffer();

RVoid ticket_data_from_client(char *title, const int title_size, char *description, const int description_size, TicketPriority *priority)
{
    if (!title || !description || !priority)
        return RVoid_err("Invalid argument: title, description, or priority is NULL");

    int priority_input;

    printf("Inserisci il titolo del ticket: ");
    RVoid read_result = read_line(title, title_size);
    if (RVoid_is_err(read_result))
        return read_result;
    if (title[0] == '\0')
        return RVoid_err("Title cannot be empty");

    printf("Inserisci la descrizione del ticket: ");
    read_result = read_line(description, description_size);
    if (RVoid_is_err(read_result))
        return read_result;
    if (description[0] == '\0')
        return RVoid_err("Description cannot be empty");

    while (1)
    {
        printf("Seleziona la priorità del ticket:\n");
        printf("1. Bassa\n");
        printf("2. Media\n");
        printf("3. Alta\n");
        priority_input = read_int("➡️  Inserisci il numero corrispondente alla priorità: ");

        if (priority_input >= PRIORITY_LOW && priority_input <= PRIORITY_HIGH)
        {
            *priority = (TicketPriority)priority_input;
            break;
        }
        else
        {
            printf("Opzione non valida. Riprova.\n");
        }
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
            fprintf(stderr, "Errore di input.\n");
            continue;
        }

        if (strlen(buffer) == sizeof(buffer) - 1 && buffer[sizeof(buffer) - 2] != '\n')
        {
            fprintf(stderr, "Input troppo lungo. Inserisci un numero più corto.\n");
            // Scarta il contenuto rimanente nel buffer.
            clear_input_buffer();
            continue;
        }

        value = strtol(buffer, &endptr, 10);

        if (endptr == buffer || (*endptr != '\n' && *endptr != '\0'))
        {
            fprintf(stderr, "Input non valido. Inserisci un numero.\n");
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
