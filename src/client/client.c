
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

// Funzione privata: gestore del segnale SIGINT per arrestare il server in modo sicuro.
static void sigint_handler(int sig);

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

    printf("Connected to server %s:%d (Client PID: %d)\n", SERVER_IP, SERVER_PORT, getpid());

    // Registrazione degli handler per i segnali
    signal(SIGINT, sigint_handler); // Ctrl+C

    User user;
    bool logged_in = false;
    while (!logged_in)
    {
        RUser login_result = login_menu(client_fd);
        if (RUser_is_err(login_result))
        {
            printf("\n❌ Accesso fallito: %s\n", login_result.err_msg);
            continue;
        }
        user = login_result.value;
        logged_in = true;
        printf("\n✅ Accesso effettuato con successo!\n");
    }
    printf("\n👋 Benvenuto, %s!\n\n", user.username);

    MenuFunc user_menu = user.type == USER_STANDARD ? standard_user_menu : agent_user_menu;
    int option = EXIT_OPTION;
    do
    {
        option = user_menu();
        switch (option)
        {
        case 1:
            // Invia un nuovo ticket
            break;
        case 2:
            // Visualizza lo stato dei tuoi ticket
            break;
        }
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

static void handle_standard_user_option(const int option)
{
    switch (option)
    {
    case 1:
        // Invia un nuovo ticket
        break;
    case 2:
        // Visualizza lo stato dei tuoi ticket
        break;
    }
}

static void handle_agent_user_option(const int option)
{
    switch (option)
    {
    case 1:
        // Invia un nuovo ticket
        break;
    case 2:
        // Visualizza lo stato dei tuoi ticket
        break;
    }
}