
#include <stdio.h>
#include <unistd.h>
#include <netinet/in.h>
#include <errno.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#include "protocol.h"
#include "user.h"
#include "request_sender.h"
#include "request_handler.h"

static RVoid read_line(char *buffer, const int size)
{
    if (fgets(buffer, size, stdin) == NULL)
    {
        return RVoid_err("Failed to read input");
    }

    buffer[strcspn(buffer, "\n")] = '\0';
    return RVoid_ok();
}

static void clear_input_buffer()
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
        ;
}

int main(void)
{
    printf("Starting Ticketing System Client (PID: %d)...\n", getpid());

    int client_fd = socket(AF_INET, SOCK_STREAM, DEFAULT_PROTOCOL);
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

    User user;
    bool logged_in = false;
    while (!logged_in)
    {
        printf("\n--- Login ---\n");
        printf("Username: ");
        RVoid read_result = read_line(user.username, MAX_USERNAME_LENGTH);
        if (RVoid_is_err(read_result))
        {
            clear_input_buffer();
            printf("Error reading username: %s\n", read_result.err_msg);
            continue;
        }

        printf("Password: ");
        read_result = read_line(user.password, MAX_PASSWORD_LENGTH);
        if (RVoid_is_err(read_result))
        {
            clear_input_buffer();
            printf("Error reading password: %s\n", read_result.err_msg);
            continue;
        }

        RVoid login_result = send_login_request(client_fd, &user);
        if (RVoid_is_err(login_result))
        {
            clear_input_buffer();
            printf("Error logging in: %s\n", login_result.err_msg);
            continue;
        }

        RVoid handle_result = handle_login_response(client_fd);
        if (RVoid_is_err(handle_result))
        {
            clear_input_buffer();
            printf("Error handling login response: %s\n", handle_result.err_msg);
            continue;
        }

        logged_in = true;
        printf("Login successful!\n");
    }

    close(client_fd);
    exit(EXIT_SUCCESS);

    return 0;
}