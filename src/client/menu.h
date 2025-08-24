#ifndef MENU_H
#define MENU_H

#include "user.h"
#include "ticket.h"

#define EXIT_OPTION 0

typedef int (*MenuFunc)();

RUser login_menu(const int client_fd);
int standard_user_menu();
int agent_user_menu();

RVoid get_ticket_data_from_user(char *title, const int title_size, char *description, const int description_size, TicketPriority *priority);

RVoid read_line(char *buffer, const int size);
int read_int(const char *prompt);
void clear_screen();

#endif // MENU_H