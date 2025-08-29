#ifndef USER_ARRAY_H
#define USER_ARRAY_H

#include <stddef.h>
#include <stdbool.h>

#include "user.h"
#include "result.h"
#include "protocol.h"

#define USERS_FIELD "users"

/**
 * @struct UserArray
 * @brief Struttura dati per un array dinamico di elementi User.
 *
 * Un UserArray gestisce un buffer contiguo in memoria che contiene copie di
 * oggetti `User`. La struttura tiene traccia del numero di elementi validi
 * e della capacità totale allocata.
 *
 * - `data`: puntatore al buffer contenente gli elementi.
 * - `size`: numero di elementi attualmente presenti.
 * - `capacity`: capacità massima allocata (numero massimo di elementi che
 *   possono essere contenuti senza riallocazione).
 */
typedef struct
{
    User *data;
    size_t size;
    size_t capacity;
} UserArray;

typedef UserArray *UserArrayPtr;
DEFINE_RESULT_TYPE(UserArrayPtr)

RUserArrayPtr user_array_create();

void user_array_destroy(const UserArray *arr);

RUserArrayPtr user_array_all_agents(const UserArray *arr);

RVoid user_array_push(UserArray *arr, const User *user);

RVoid user_array_pop(UserArray *arr, User *user);

RVoid user_array_insert(UserArray *arr, const size_t index, const User *user);

RVoid user_array_remove(UserArray *arr, const size_t index);

RUserPtr user_array_get(const UserArray *arr, const size_t index);

User *user_array_find_by_username(const UserArray *arr, const char *username);

RVoid user_array_set(UserArray *arr, const size_t index, const User *user);

size_t user_array_size(const UserArray *arr);

size_t user_array_capacity(const UserArray *arr);

bool user_array_empty(const UserArray *arr);

void user_array_clear(UserArray *arr);

RVoid user_array_resize(UserArray *arr, const size_t new_capacity);

RCharPtr user_array_to_json(const UserArray *arr);

RUserArrayPtr user_array_from_json(const char *json);

RVoid user_array_print(const UserArray *arr);

#endif // USER_ARRAY_H