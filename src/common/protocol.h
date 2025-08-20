#ifndef PROTOCOL_H
#define PROTOCOL_H

#include "result.h"

#define SERVER_IP "127.0.0.1"

#define SERVER_IP_VALUE INADDR_LOOPBACK

#define SERVER_PORT 8080

#define MAX_CLIENTS 10

#define DEFAULT_PROTOCOL 0

typedef char *CharPtr;
DEFINE_RESULT_TYPE(CharPtr);

RVoid send_all(int socket_fd, const void *buf, size_t len);

RVoid recv_all(int socket_fd, void *buf, size_t len);

RVoid send_with_size_prefix(int socket_fd, const char *message);

RCharPtr recv_with_size_prefix(int socket_fd);

#endif // PROTOCOL_H