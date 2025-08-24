
#include <stdio.h>
#include <unistd.h>
#include <netinet/in.h>
#include <errno.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <signal.h>

#include "protocol.h"
#include "user.h"
#include "menu.h"
#include "request_sender.h"
#include "client_input.h"
#include "response_handler.h"

// Funzione privata: gestore del segnale SIGINT per arrestare il server in modo sicuro.
static void sigint_handler(int sig);

static void handle_standard_user_option(const int option, const User *user);
static void handle_agent_user_option(const int option, const User *user);

// Variabile privata globale solo nel file attuale
static int client_fd = -1;

int main(void)
{
    printf("Starting Ticketing System Client (PID: %d)...\n", getpid());

    client_fd = socket(AF_INET, SOCK_STREAM, DEFAULT_PROTOCOL);
    if (client_fd < 0)
    {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in server_address = {
        .sin_family = AF_INET,
        .sin_port = htons(SERVER_PORT),
        .sin_addr.s_addr = htonl(SERVER_IP_VALUE)};

    if (connect(client_fd, (struct sockaddr *)&server_address, sizeof(server_address)) < 0)
    {
        perror("Connection failed");
        close(client_fd);
        exit(EXIT_FAILURE);
    }

    // Registrazione degli handler per i segnali
    signal(SIGINT, sigint_handler); // Ctrl+C

    printf("Connected to server %s:%d (Client PID: %d)\n", SERVER_IP, SERVER_PORT, getpid());

    User user;
    bool logged_in = false;
    while (!logged_in)
    {
        RUser login_result = login_menu(client_fd);
        if (RUser_is_err(login_result))
        {
            fprintf(stderr, "\nAccesso fallito: %s\n", login_result.err_msg);
            continue;
        }
        user = login_result.value;
        logged_in = true;
        printf("\nAccesso effettuato con successo!\n");
    }
    printf("\nBenvenuto, %s!\n\n", user.username);

    MenuFunc user_menu = user.type == USER_STANDARD ? standard_user_menu : agent_user_menu;
    void (*handle_option)(const int, const User *) = user.type == USER_STANDARD ? handle_standard_user_option : handle_agent_user_option;
    int option = EXIT_OPTION;
    do
    {
        option = user_menu();
        handle_option(option, &user);
    } while (option != EXIT_OPTION);

    close(client_fd);
    exit(EXIT_SUCCESS);

    return 0;
}

static void sigint_handler(int sig)
{
    printf("\nReceived signal %d, exiting...\n", sig);
    // Chiudi client_fd solo se valido
    if (client_fd != -1)
    {
        close(client_fd);
        client_fd = -1; // Segnala che è chiuso
    }
    exit(EXIT_SUCCESS);
}

static void handle_standard_user_option(const int option, const User *user)
{
    switch (option)
    {
    case EXIT_OPTION:
        break;
    case 1:
        char title[MAX_TITLE_LENGTH];
        char description[MAX_DESCRIPTION_LENGTH];
        TicketPriority priority;

        RVoid result = ticket_data_from_client(title, MAX_TITLE_LENGTH, description, MAX_DESCRIPTION_LENGTH, &priority);
        if (RVoid_is_err(result))
        {
            fprintf(stderr, "Impossibile leggere i dati del ticket: %s\n", result.err_msg);
            break;
        }
        RVoid send_result = send_create_ticket_request(client_fd, title, description, priority, user->username);
        if (RVoid_is_err(send_result))
        {
            fprintf(stderr, "Impossibile inviare la richiesta di creazione del ticket: %s\n", send_result.err_msg);
            break;
        }
        RVoid response_result = handle_create_ticket_response(client_fd);
        if (RVoid_is_err(response_result))
        {
            fprintf(stderr, "Errore nella creazione del ticket: %s\n", response_result.err_msg);
            break;
        }
        printf("Ticket creato con successo:\n");
        printf("    Titolo: %s\n", title);
        printf("    Descrizione: %s\n", description);
        printf("    Priorità: %d\n", (int)priority);
        printf("    Stato: %s\n", ticket_status_to_string(INITIAL_TICKET_STATUS));
        break;
    case 2:
        break;
    }
}

static void handle_agent_user_option(const int option, const User *user)
{
    switch (option)
    {
    case EXIT_OPTION:
        break;
    case 1:
        break;
    case 2:
        break;
    }
}