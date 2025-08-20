#include <stdlib.h>
#include <string.h>

#include "user_array.h"

#define INITIAL_CAPACITY 8
#define GROWTH_FACTOR 2

RUserArrayPtr user_array_create(void)
{
    UserArray *arr = malloc(sizeof(UserArray));
    if (!arr)
        return RUserArrayPtr_err("Failed to allocate memory for UserArray");

    arr->data = malloc(INITIAL_CAPACITY * sizeof(User));
    if (!arr->data)
    {
        free(arr);
        return RUserArrayPtr_err("Failed to allocate memory for User data array");
    }

    arr->size = 0;
    arr->capacity = INITIAL_CAPACITY;
    return RUserArrayPtr_ok(arr);
}

void user_array_destroy(const UserArray *arr)
{
    if (arr)
    {
        free(arr->data);
        free((void *)arr);
    }
}

// funzione privata (static) per aumentare la capacità dell'array
static RVoid user_array_grow(UserArray *arr)
{
    size_t new_capacity = arr->capacity * GROWTH_FACTOR;
    User *new_data = realloc(arr->data, new_capacity * sizeof(User));
    if (!new_data)
        return RVoid_err("Failed to allocate memory for UserArray growth");

    arr->data = new_data;
    arr->capacity = new_capacity;
    return RVoid_ok();
}

RVoid user_array_push(UserArray *arr, const User *user)
{
    if (!arr || !user)
        return RVoid_err("Invalid arguments: arr or user is NULL");

    if (arr->size >= arr->capacity)
    {
        RVoid result = user_array_grow(arr);
        if (RVoid_is_err(result))
            return result;
    }

    arr->data[arr->size] = *user;
    arr->size++;
    return RVoid_ok();
}

RVoid user_array_pop(UserArray *arr, User *user)
{
    if (!arr || arr->size == 0)
        return RVoid_err("Invalid arguments: arr is NULL or empty");

    if (user)
    {
        *user = arr->data[arr->size - 1];
    }
    arr->size--;
    return RVoid_ok();
}

RVoid user_array_insert(UserArray *arr, const size_t index, const User *user)
{
    if (!arr || !user)
        return RVoid_err("Invalid arguments: arr or user is NULL");
    if (index > arr->size)
        return RVoid_err("Invalid arguments: index is out of range");

    if (arr->size >= arr->capacity)
    {
        RVoid result = user_array_grow(arr);
        if (RVoid_is_err(result))
            return result;
    }

    for (size_t i = arr->size; i > index; i--)
    {
        arr->data[i] = arr->data[i - 1];
    }

    arr->data[index] = *user;
    arr->size++;
    return RVoid_ok();
}

RVoid user_array_remove(UserArray *arr, const size_t index)
{
    if (!arr)
        return RVoid_err("Invalid arguments: arr is NULL");
    if (index >= arr->size)
        return RVoid_err("Invalid arguments: index is out of range");

    for (size_t i = index; i < arr->size - 1; i++)
    {
        arr->data[i] = arr->data[i + 1];
    }

    arr->size--;
    return RVoid_ok();
}

RUserPtr user_array_get(const UserArray *arr, const size_t index)
{
    if (!arr)
        return RUserPtr_err("Invalid arguments: arr is NULL");
    if (index >= arr->size)
        return RUserPtr_err("Invalid arguments: index is out of range");
    return RUserPtr_ok(&arr->data[index]);
}

User *user_array_find_by_username(const UserArray *arr, const char *username)
{
    if (!arr || !username)
        return NULL;

    for (size_t i = 0; i < arr->size; i++)
    {
        if (strcmp(arr->data[i].username, username) == 0)
        {
            return &arr->data[i];
        }
    }
    return NULL;
}

RVoid user_array_set(UserArray *arr, const size_t index, const User *user)
{
    if (!arr || !user)
        return RVoid_err("Invalid arguments: arr or user is NULL");
    if (index >= arr->size)
        return RVoid_err("Invalid arguments: index is out of range");
    arr->data[index] = *user;
    return RVoid_ok();
}

size_t user_array_size(const UserArray *arr)
{
    return arr ? arr->size : 0;
}

size_t user_array_capacity(const UserArray *arr)
{
    return arr ? arr->capacity : 0;
}

bool user_array_empty(const UserArray *arr)
{
    return arr ? (arr->size == 0) : true;
}

void user_array_clear(UserArray *arr)
{
    if (arr)
    {
        arr->size = 0;
    }
}

RVoid user_array_resize(UserArray *arr, const size_t new_capacity)
{
    if (!arr)
        return RVoid_err("Invalid arguments: arr is NULL");
    if (new_capacity < arr->size)
        return RVoid_err("Invalid arguments: new_capacity is less than current size");

    User *new_data = realloc(arr->data, new_capacity * sizeof(User));
    if (!new_data)
        return RVoid_err("Failed to allocate memory for UserArray resize");

    arr->data = new_data;
    arr->capacity = new_capacity;
    return RVoid_ok();
}
