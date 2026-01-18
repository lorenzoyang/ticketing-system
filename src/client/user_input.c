#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "user_input.h"

// funzione privata di supporto per pulire il buffer di input
static void clear_input_buffer()
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
        ;
}

// funzione privata di supporto per stampare l'intestazione di input
static void print_input_header(const char *title)
{
    printf("\n");
    printf("=============================================================\n");
    printf("%*s%s%*s\n", (int)(32 - strlen(title) / 2), "", title, (int)(32 - strlen(title) / 2), "");
    printf("=============================================================\n");
    printf("\n");
}

// funzione privata di supporto per leggere una riga non vuota dall'utente
static RVoid read_non_empty_line(const char *prompt, char *buffer, const int size, const char *empty_err)
{
    if (!prompt || !buffer)
    {
        return RVoid_err("Invalid argument: prompt or buffer is NULL");
    }

    printf("%s\n", prompt);
    printf("> ");
    RVoid read_result = read_line(buffer, size);
    PROPAGATE_ERR(read_result, RVoid);

    if (buffer[0] == '\0')
    {
        return RVoid_err(empty_err);
    }

    return RVoid_ok();
}

// funzione privata di supporto per leggere una scelta di menu dall'utente
static int read_menu_choice(const char *prompt, const char *options[], const int option_count,
                            const char *input_prompt, const int min_value, const int max_value)
{
    int choice;

    while (1)
    {
        printf("%s\n", prompt);
        for (int i = 0; i < option_count; i++)
        {
            printf("   %d. %s\n", i + 1, options[i]);
        }
        printf("---------------------------------------------\n");

        choice = read_int(input_prompt);

        if (choice >= min_value && choice <= max_value)
        {
            return choice;
        }

        printf("\n❌ Opzione non valida. Riprova.\n");
        user_pause();
        printf("\n");
    }
}

RVoid ticket_data_from_client(char *title, const int title_size, char *description, const int description_size, TicketPriority *priority)
{
    if (!title || !description || !priority)
    {
        return RVoid_err("Invalid argument: title, description, or priority is NULL");
    }

    clear_screen();
    print_input_header("CREAZIONE NUOVO TICKET");

    RVoid read_result = read_non_empty_line("Inserisci il titolo del ticket:", title, title_size, "Title cannot be empty");
    PROPAGATE_ERR(read_result, RVoid);

    read_result = read_non_empty_line("\nInserisci la descrizione del ticket:", description, description_size, "Description cannot be empty");
    PROPAGATE_ERR(read_result, RVoid);

    printf("\n");
    RVoid priority_result = ticket_priority_from_client(priority, "Seleziona la priorita del ticket:");
    PROPAGATE_ERR(priority_result, RVoid);

    return RVoid_ok();
}

RVoid str_search_value_from_client(const char *field_name, char *search_value, const int search_value_size)
{
    if (!field_name || !search_value)
    {
        return RVoid_err("Invalid argument: field_name or search_value is NULL");
    }

    char prompt[128];
    snprintf(prompt, sizeof(prompt), "\nInserisci il valore da cercare per '%s':", field_name);
    return read_non_empty_line(prompt, search_value, search_value_size, "Search value cannot be empty");
}

RVoid ticket_priority_from_client(TicketPriority *priority, const char *prompt)
{
    if (!priority)
    {
        return RVoid_err("Invalid argument: priority is NULL");
    }

    const char *options[] = {"Bassa", "Media", "Alta"};
    int priority_input = read_menu_choice(prompt, options, 3,
                                          "Inserisci il numero corrispondente alla priorita: ",
                                          PRIORITY_LOW, PRIORITY_HIGH);
    *priority = (TicketPriority)priority_input;

    return RVoid_ok();
}

RVoid ticket_status_from_client(TicketStatus *status, const char *prompt)
{
    if (!status)
    {
        return RVoid_err("Invalid argument: status is NULL");
    }

    const char *options[] = {"Aperto", "In Lavorazione", "Chiuso"};
    int status_input = read_menu_choice(prompt, options, 3,
                                        "Inserisci il numero corrispondente allo stato: ",
                                        STATUS_OPEN, STATUS_CLOSED);
    *status = (TicketStatus)status_input;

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

    return read_non_empty_line(prompt, username, username_size, "Username cannot be empty");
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
        // se non viene letto un carattere di nuova riga, significa che l'input è stato troncato.
        // scarta il contenuto rimanente nel buffer.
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

void user_pause()
{
    printf("Premi Invio per continuare...");
    getchar();
}

void user_pause_then_clear()
{
    user_pause();
    clear_screen();
}
