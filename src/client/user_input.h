#ifndef USER_INPUT_H
#define USER_INPUT_H

#include "result.h"
#include "ticket.h"

RVoid ticket_data_from_client(char *title, const int title_size, char *description, const int description_size, TicketPriority *priority);

RVoid str_search_value_from_client(const char *field_name, char *search_value, const int search_value_size);

RVoid ticket_priority_from_client(TicketPriority *priority, const char *prompt);

RVoid ticket_status_from_client(TicketStatus *status, const char *prompt);

RVoid ticket_id_from_client(int *ticket_id, const char *prompt);

RVoid username_from_client(char *username, const int username_size, const char *prompt);

RVoid read_line(char *buffer, const int size);

int read_int(const char *prompt);

void clear_screen();

void user_pause();

void user_pause_then_clear();

#endif // USER_INPUT_H