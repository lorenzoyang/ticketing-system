#ifndef RESPONSE_HANDLER_H
#define RESPONSE_HANDLER_H

#include "result.h"
#include "user.h"

RUser handle_login_response(const int client_fd);

#endif // RESPONSE_HANDLER_H