#ifndef REQUEST_SENDER_H
#define REQUEST_SENDER_H

#include "result.h"
#include "user.h"

RVoid send_login_request(const int client_fd, const User *user);

#endif // REQUEST_SENDER_H