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

#include "../common/protocol.h"

// Gestore del segnale SIGCHLD per prevenire processi zombie.
// Questo gestore viene chiamato automaticamente dal kernel quando un processo figlio termina.
// Utilizza un approccio non bloccante per "raccogliere" tutti i processi figli terminati,
// rimuovendoli dalla tabella dei processi ed evitando che diventino zombie.
void sigchld_handler(int sig);

// Gestore del segnale SIGINT per la terminazione (Ctrl+C) del server.
// L'obiettivo è chiudere il server in modo ordinato, evitando perdite di risorse.
void sigint_handler(int sig);

#endif // SERVER_H