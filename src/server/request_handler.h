#ifndef REQUEST_HANDLER_H
#define REQUEST_HANDLER_H

#include "user_array.h"

RVoid handle_login_response(const int client_fd, const UserArray *users);

#endif // REQUEST_HANDLER_H