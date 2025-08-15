#include "server.h"

static int running = 1;
static int server_fd = -1;

int main(void)
{
    server_fd = socket(AF_INET, SOCK_STREAM, DEFAULT_PROTOCOL); // server socket file descriptor
    if (server_fd < 0)
    {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    const int opt = 1; // serve come flag per attivare l'opzione del socket
    // SO_REUSEADDR: permette di riutilizzare l'indirizzo/porta subito dopo che il socket è stato chiuso
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0)
    {
        perror("Socket options setup failed");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in server_address = {
        .sin_family = AF_INET,
        .sin_port = htons(SERVER_PORT),
        .sin_addr.s_addr = htonl(SERVER_IP_VALUE)};

    if (bind(server_fd, (struct sockaddr *)&server_address, sizeof(server_address)) < 0)
    {
        perror("Socket bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(server_fd, MAX_CLIENTS) < 0)
    {
        perror("Socket listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d\n", SERVER_PORT);

    // Registrazione degli handler per i segnali
    signal(SIGINT, sigint_handler);   // Ctrl+C
    signal(SIGCHLD, sigchld_handler); // Processi figli terminati

    while (running)
    {
        // Accetta nuove connessioni
        struct sockaddr_in client_address;
        socklen_t client_length = sizeof(client_address);
        int client_fd = accept(server_fd, (struct sockaddr *)&client_address, &client_length);
        if (client_fd < 0)
        {
            if (running && errno != EINTR) // Se il server è in esecuzione e l'errore non è EINTR (interruzione di sistema)
            {
                perror("Accept failed");
            }
            continue;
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
            close(server_fd); // processo figlio non stabilirà nuove connessioni
            // handle_client(client_fd);
            exit(EXIT_SUCCESS);
        }
        else
        {
            // Processo padre
            close(client_fd); // processo padre non ha bisogno del socket di comunicazione
        }

        return 0;
    }

    return 0;
}

void sigchld_handler(int sig)
{
    pid_t pid;
    int status;

    // usare WNOHANG per evitare il blocco se nessun figlio è terminato
    while ((pid = waitpid(-1, &status, WNOHANG)) > 0)
    {
        printf("Child process %d has terminated with status %d\n", pid, status);
    }
}

void sigint_handler(int sig)
{
    printf("\nShutting down server...\n");
    running = 0;
    if (server_fd != -1)
    {
        close(server_fd);
    }
}
