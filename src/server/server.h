#ifndef SERVER_H
#define SERVER_H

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

// Gestore del segnale SIGINT per la terminazione (Ctrl+C) del server.
// L'obiettivo è chiudere il server in modo ordinato, evitando perdite di risorse.
void sigint_handler(int sig);

void handle_client(int client_fd, struct sockaddr_in client_address);

void cleanup_server();

#endif // SERVER_H