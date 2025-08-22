#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "menu.h"
#include "response_handler.h"
#include "request_sender.h"

static int show_menu(const char *title, const char *options[], int option_count);
static RVoid read_line(char *buffer, const int size);
static int read_int(const char *prompt);
static void clear_screen();

RUser login_menu(const int client_fd)
{
    User user;

    printf("========================================\n");
    printf("        SISTEMA DI TICKETING            \n");
    printf("             Accesso Utente             \n");
    printf("========================================\n");
    printf("➡️  Inserisci le tue credenziali per accedere.\n");
    printf("   (Premi Ctrl+C per annullare in qualsiasi momento)\n\n");

    printf("👤 Nome utente: ");
    RVoid read_result = read_line(user.username, MAX_USERNAME_LENGTH);
    if (RVoid_is_err(read_result))
        return RUser_err(read_result.err_msg);
    if (user.username[0] == '\0')
        return RUser_err("Username cannot be empty");

    printf("🔑 Password: ");
    read_result = read_line(user.password, MAX_PASSWORD_LENGTH);
    if (RVoid_is_err(read_result))
        return RUser_err(read_result.err_msg);

    if (user.password[0] == '\0')
        return RUser_err("Password cannot be empty");

    printf("\nInvio delle credenziali... attendere...\n");

    RVoid login_result = send_login_request(client_fd, &user);
    if (RVoid_is_err(login_result))
        return RUser_err(login_result.err_msg);

    RVoid response_result = handle_login_response(client_fd);
    if (RVoid_is_err(response_result))
        return RUser_err(response_result.err_msg);

    return RUser_ok(user);
}

int standard_user_menu()
{
    const char *options[] = {
        "Esci",
        "Invia un nuovo ticket",
        "Visualizza lo stato dei tuoi ticket"};
    return show_menu("MENU UTENTE STANDARD", options, 3);
}

int agent_user_menu()
{
    const char *options[] = {
        "Esci",
        "Visualizza tutti i ticket",
        "Modifica un ticket (stato, priorità, assegnazione)"};
    return show_menu("MENU AGENTE DI SUPPORTO", options, 3);
}

RVoid get_ticket_data_from_user(char *title, const int title_size, char *description, const int description_size, TicketPriority *priority)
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
        printf("⚠️  Seleziona la priorità del ticket:\n");
        printf("   1. Bassa\n");
        printf("   2. Media\n");
        printf("   3. Alta\n");
        priority_input = read_int("➡️  Inserisci il numero corrispondente alla priorità: ");

        if (priority_input >= PRIORITY_LOW && priority_input <= PRIORITY_HIGH)
        {
            *priority = (TicketPriority)priority_input;
            break;
        }
        else
        {
            printf("❌ Opzione non valida. Riprova.\n");
        }
    }

    return RVoid_ok();
}

/**
 * Le funzioni private di supporto
 */

static int show_menu(const char *title, const char *options[], int option_count)
{
    int choice;

    while (1)
    {
        clear_screen();
        printf("========================================\n");
        printf("           %s\n", title);
        printf("========================================\n");

        for (int i = 0; i < option_count; i++)
        {
            printf("  %d. %s\n", i, options[i]);
        }
        printf("----------------------------------------\n");

        choice = read_int("➡️  Scegli un'opzione: ");

        if (choice >= 0 && choice < option_count)
        {
            return choice;
        }
        printf("❌ Opzione non valida. Riprova.\n\n");
    }
}

static void clear_input_buffer()
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
        ;
}

static RVoid read_line(char *buffer, const int size)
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

static int read_int(const char *prompt)
{
    char buffer[64];
    long value;
    char *endptr;

    while (1)
    {
        printf("%s", prompt);

        if (!fgets(buffer, sizeof(buffer), stdin))
        {
            printf("❌ Errore di input.\n");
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

static void clear_screen()
{
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}