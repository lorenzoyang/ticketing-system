#ifndef RESPONSE_SENDER_H
#define RESPONSE_SENDER_H

#include "protocol.h"
#include "user_array.h"

RVoid send_login_response(const int client_fd, const UserArray *users);

#endif // RESPONSE_SENDER_H