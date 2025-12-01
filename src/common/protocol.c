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
        if (n == 0)
        {
            // Se n è 0 e non abbiamo ancora letto nulla in questo ciclo, è una chiusura pulita.
            if (total == 0)
            {
                // Anche se non è un errore tecnico, segnaliamo la chiusura della connessione.
                return RVoid_err("Connection closed by peer");
            }
            // Se abbiamo letto parzialmente e poi si chiude, è un errore (pacchetto tronco).
            return RVoid_err("Failed to receive all data (Unexpected EOF)");
        }
        if (n <= 0)
        {
            if (errno == EINTR)
            {
                continue;
            }
            return RVoid_err("Failed to receive all data (Read error)");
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
    PROPAGATE_ERR(result, RVoid);

    result = send_all(socket_fd, message, strlen(message));
    PROPAGATE_ERR(result, RVoid);

    return RVoid_ok();
}

RCharPtr recv_with_size_prefix(int socket_fd)
{
    RVoid result;

    size_t msg_size;
    result = recv_all(socket_fd, &msg_size, sizeof(msg_size));
    PROPAGATE_ERR(result, RCharPtr);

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