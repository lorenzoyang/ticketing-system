#include <stdio.h>
#include <unistd.h>
#include <netinet/in.h>
#include <errno.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <signal.h>

#include "protocol.h"
#include "menu.h"
#include "user_operation.h"
#include "user_input.h"

// variabile privata globale solo nel file attuale
static int client_fd = -1;

// funzione privata: gestore del segnale SIGINT per arrestare il server in modo sicuro.
static void sigint_handler(int sig)
{
    printf("\nReceived signal %d, exiting...\n", sig);
    // chiudi client_fd solo se valido
    if (client_fd != -1)
    {
        close(client_fd);
        client_fd = -1; // segnala che è chiuso
    }
    exit(EXIT_SUCCESS);
}

int main()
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

    // registrazione degli handler per i segnali
    signal(SIGINT, sigint_handler); // ctrl+c

    printf("Connected to server %s:%d (Client PID: %d)\n", SERVER_IP, SERVER_PORT, getpid());

    User user;
    bool logged_in = false;
    while (!logged_in)
    {
        RUser login_result = login_menu(client_fd);
        if (RUser_is_err(login_result))
        {
            printf("Errore di login: %s\n", login_result.err_msg);
            printf("Riprova.\n\n");
            user_pause_then_clear();
            continue;
        }
        user = login_result.value;
        logged_in = true;
        printf("\nAccesso effettuato con successo!\n");
    }
    printf("\nBenvenuto, %s!\n\n", user.username);

    MenuFunc user_menu = user.type == USER_STANDARD ? standard_user_menu : agent_user_menu;
    UserOptionOperationFunc user_operation = user.type == USER_STANDARD ? standard_user_option_operation : agent_user_option_operation;
    int option = EXIT_OPTION;
    do
    {
        option = user_menu();
        user_operation(client_fd, option, &user);
    } while (option != EXIT_OPTION);

    close(client_fd);
    exit(EXIT_SUCCESS);

    return 0;
}
