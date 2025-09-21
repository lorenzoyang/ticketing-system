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

#define LOGIN_COMMAND "login"
#define CREATE_TICKET_COMMAND "create_ticket"
#define SEARCH_TICKETS_COMMAND "search_tickets"
#define GET_ALL_TICKETS_COMMAND "get_all_tickets"
#define GET_ALL_AGENTS_COMMAND "get_all_agents"
#define ASSIGN_TICKET_COMMAND "assign_ticket"
#define MODIFY_TICKET_STATUS_COMMAND "modify_ticket_status"
#define MODIFY_TICKET_PRIORITY_COMMAND "modify_ticket_priority"

#define JSON_STATUS_SUCCESS "success"
#define JSON_STATUS_ERROR "error"

/**
 * @enum FieldType
 * @brief Enum che rappresenta i possibili tipi di campo per la ricerca dei ticket.
 *
 * Utilizzato nelle richieste di ricerca per specificare la natura del campo (stringa o intero).
 */
typedef enum
{
    FIELD_TYPE_STR = 0,
    FIELD_TYPE_INT = 1
} FieldType;

#define FIELD_TYPE "field_type"

#endif // PROTOCOL_H