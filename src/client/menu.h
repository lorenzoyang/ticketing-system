#ifndef MENU_H
#define MENU_H

#include "user.h"
#include "ticket.h"

#define EXIT_OPTION 0

typedef int (*MenuFunc)();

RUser login_menu(const int client_fd);

int standard_user_menu();

int agent_user_menu();

int ticket_search_field_menu();

int modify_ticket_field_menu();

#endif // MENU_H