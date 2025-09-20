#ifndef USER_OPERATION_H
#define USER_OPERATION_H

#include "user.h"
#include "ticket.h"

typedef void (*UserOptionOperationFunc)(const int client_fd, const int option, const User *user);

void standard_user_option_operation(const int client_fd, const int option, const User *user);

void agent_user_option_operation(const int client_fd, const int option, const User *user);

#endif // USER_OPERATION_H