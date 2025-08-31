#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <errno.h>

#include "protocol.h"

RVoid send_all(int socket_fd, const void *buf, size_t len)
{
    size_t total = 0;
    const char *p = (const char *)buf;
    while (total < len)
    {
        ssize_t n = write(socket_fd, p + total, len - total);
        if (n <= 0)
        {
            if (errno == EINTR)
            {
                continue;
            }
            return RVoid_err("Failed to send all data");
        }
        total += n;
    }
    return RVoid_ok();
}

RVoid recv_all(int socket_fd, void *buf, size_t len)
{
    size_t total = 0;
    char *p = (char *)buf;
    while (total < len)
    {
        ssize_t n = read(socket_fd, p + total, len - total);
        if (n <= 0)
        {
            if (errno == EINTR)
            {
                continue;
            }
            return RVoid_err("Failed to receive all data");
        }
        total += n;
    }
    return RVoid_ok();
}

RVoid send_with_size_prefix(int socket_fd, const char *message)
{
    RVoid result;

    size_t msg_size = htonl(strlen(message));
    result = send_all(socket_fd, &msg_size, sizeof(msg_size));
    if (RVoid_is_err(result))
    {
        return result;
    }

    result = send_all(socket_fd, message, strlen(message));
    if (RVoid_is_err(result))
    {
        return result;
    }

    return RVoid_ok();
}

RCharPtr recv_with_size_prefix(int socket_fd)
{
    RVoid result;

    size_t msg_size;
    result = recv_all(socket_fd, &msg_size, sizeof(msg_size));
    if (RVoid_is_err(result))
    {
        return RCharPtr_err(result.err_msg);
    }
    msg_size = ntohl(msg_size);

    CharPtr message = malloc(msg_size + 1);
    if (!message)
    {
        return RCharPtr_err("Failed to allocate memory for message");
    }
    result = recv_all(socket_fd, message, msg_size);
    if (RVoid_is_err(result))
    {
        free(message);
        return RCharPtr_err(result.err_msg);
    }
    message[msg_size] = '\0';
    return RCharPtr_ok(message);
}