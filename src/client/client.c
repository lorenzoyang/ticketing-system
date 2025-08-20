
#include <stdio.h>
#include <unistd.h>
#include <netinet/in.h>
#include <errno.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#include "protocol.h"
#include "user.h"
#include "menu.h"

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
        RUser login_result = login_menu(client_fd);
        if (RUser_is_err(login_result))
        {
            printf("Login failed: %s\n", login_result.err_msg);
            continue;
        }
        user = login_result.value;
        logged_in = true;
        printf("Login successful!\n");
    }
    printf("Welcome, %s!\n", user.username);

    close(client_fd);
    exit(EXIT_SUCCESS);

    return 0;
}