#ifndef RESPONSE_SENDER_H
#define RESPONSE_SENDER_H

#include "user_array.h"
#include "cJSON.h"

RVoid send_client_response(const int client_fd, const UserArray *users);

RVoid send_login_response(const int client_fd, cJSON *request_root, const UserArray *users);

RVoid send_create_ticket_response(const int client_fd, cJSON *request_root);

RVoid send_search_tickets_response(const int client_fd, cJSON *request_root);

RVoid send_get_all_tickets_response(const int client_fd, cJSON *request_root);

RVoid send_get_all_agents_response(const int client_fd, cJSON *request_root);

RVoid send_assign_ticket_response(const int client_fd, cJSON *request_root);

RVoid send_modify_ticket_status_response(const int client_fd, cJSON *request_root);

RVoid send_modify_ticket_priority_response(const int client_fd, cJSON *request_root);

/**
 * @typedef ResponseSenderFunction
 * @brief Tipo di funzione per l’invio delle risposte ai client.
 */
typedef RVoid (*ResponseSenderFunction)(const int client_fd, cJSON *request_root);

/**
 * @struct CommandHandlerEntry
 * @brief Mappa un comando a una funzione di invio della risposta.
 */
typedef struct
{
    const char *command;
    ResponseSenderFunction handler;
} CommandHandlerEntry;

#endif // RESPONSE_SENDER_H
