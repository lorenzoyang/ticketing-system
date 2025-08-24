#ifndef CLEINT_INPUT_H
#define CLIENT_INPUT_H

#include "result.h"
#include "ticket.h"

RVoid ticket_data_from_client(char *title, const int title_size, char *description, const int description_size, TicketPriority *priority);

RVoid read_line(char *buffer, const int size);

int read_int(const char *prompt);

void clear_screen();

#endif // CLIENT_INPUT_H