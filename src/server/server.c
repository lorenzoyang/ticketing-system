#include <netinet/in.h>
#include <sys/wait.h>
#include <netinet/in.h>
#include <stdlib.h>
#include <signal.h>
#include <errno.h>
#include <stdio.h>
#include <arpa/inet.h>
#include <unistd.h>

#include "protocol.h"
#include "user_array.h"

RVoid save_user_array_to_file(const UserArray *users, const char *filename);
RUserArrayPtr load_user_array_from_file(const char *filename);

/* Private: signal handler for SIGINT to stop the server gracefully. */
static void sigint_handler(int sig);

/* Private: handle a connected client in child process. */
static void handle_client(int client_fd, struct sockaddr_in client_address);

/* Private: cleanup server resources (close socket and reap children). */
static void cleanup_server();

static int running = 1;
static int server_fd = -1;

int main(void)
{
    RUserArrayPtr result_users = user_array_create();
    if (RUserArrayPtr_is_err(result_users))
    {
        fprintf(stderr, "Failed to create user array: %s\n", result_users.err_msg);
        return 1;
    }
    UserArrayPtr users = result_users.value;
    User user1 = {
        .username = "username1",
        .password = "password1",
        .type = USER_CLIENT};
    User user2 = {
        .username = "username2",
        .password = "password2",
        .type = USER_CLIENT};
    User user3 = {
        .username = "username3",
        .password = "password3",
        .type = USER_AGENT};
    user_array_push(users, &user1);
    user_array_push(users, &user2);
    user_array_push(users, &user3);
    if (RVoid_is_err(save_user_array_to_file(users, "../data/users.json")))
    {
        fprintf(stderr, "Failed to save user data to file\n");
    }

    // --------------------------------------------------------------------

    server_fd = socket(AF_INET, SOCK_STREAM, DEFAULT_PROTOCOL);
    if (server_fd < 0)
    {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Impostazione dell'opzione del socket per il riutilizzo dell'indirizzo
    // SO_REUSEADDR: permette di riutilizzare l'indirizzo/porta subito dopo che il socket è stato chiuso
    const int opt = 1; // serve come flag per attivare l'opzione del socket
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0)
    {
        perror("Socket options setup failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in server_address = {
        .sin_family = AF_INET,
        .sin_port = htons(SERVER_PORT),
        .sin_addr.s_addr = htonl(SERVER_IP_VALUE)};

    if (bind(server_fd, (struct sockaddr *)&server_address, sizeof(server_address)) < 0)
    {
        perror("Socket bind failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    if (listen(server_fd, MAX_CLIENTS) < 0)
    {
        perror("Socket listen failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d\n", SERVER_PORT);

    // Registrazione degli handler per i segnali
    signal(SIGINT, sigint_handler); // Ctrl+C

    while (running)
    {
        // Accetta nuove connessioni
        struct sockaddr_in client_address;
        socklen_t client_length = sizeof(client_address);
        int client_fd = accept(server_fd, (struct sockaddr *)&client_address, &client_length);
        if (client_fd < 0)
        {
            if (errno == EINTR)
            {
                // La chiamata a accept() è stata interrotta da un segnale, il ciclo verificherà la condizione 'running'
                continue;
            }
            // Per altri errori, se il server non si sta arrestando, stampa un errore
            if (running)
            {
                perror("Accept failed");
            }
            break;
        }

        printf("New client connected from %s:%d\n", inet_ntoa(client_address.sin_addr), ntohs(client_address.sin_port));

        pid_t child_pid = fork();
        if (child_pid == -1)
        {
            perror("Fork failed");
            close(client_fd);
            continue;
        }

        if (child_pid == 0)
        {
            // Processo figlio
            printf("Child process created for client %s:%d\n", inet_ntoa(client_address.sin_addr), ntohs(client_address.sin_port));
            close(server_fd); // Il figlio non ha bisogno del socket di ascolto
            handle_client(client_fd, client_address);
            close(client_fd);
            exit(EXIT_SUCCESS);
        }
        else
        {
            // Processo padre
            close(client_fd); // Il padre non ha bisogno del socket di comunicazione
        }
    }

    cleanup_server();
    return 0;
}

static void sigint_handler(int sig)
{
    printf("\nReceived signal %d, shutting down server...\n", sig);
    running = 0;
    // Chiudi server_fd solo se valido
    if (server_fd != -1)
    {
        close(server_fd);
        server_fd = -1; // Segnala che è chiuso
    }
}

static void handle_client(int client_fd, struct sockaddr_in client_address)
{
    sleep(2); // ritarda la terminazione di ogni figlio
}

static void cleanup_server()
{
    if (server_fd != -1)
    {
        close(server_fd);
        server_fd = -1;
    }

    // Attende TUTTI i processi figli rimanenti in modo bloccante.
    pid_t pid;
    int status;
    while ((pid = wait(&status)) > 0)
    {
        printf("Cleaned up child process %d\n", pid);
    }
    // Il ciclo termina quando wait() restituisce -1 con errno == ECHILD,
    // indicando che non ci sono più figli da attendere.

    printf("Server cleanup completed\n");
    printf("Server closed.\n");
}