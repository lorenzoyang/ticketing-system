#include "user_array.h"
#include <stdlib.h>
#include <string.h>

#define INITIAL_CAPACITY 8
#define GROWTH_FACTOR 2

UserArray *user_array_create(void)
{
    UserArray *arr = malloc(sizeof(UserArray));
    if (!arr)
        return NULL;

    arr->data = malloc(INITIAL_CAPACITY * sizeof(User));
    if (!arr->data)
    {
        free(arr);
        return NULL;
    }

    arr->size = 0;
    arr->capacity = INITIAL_CAPACITY;
    return arr;
}

void user_array_destroy(const UserArray *arr)
{
    if (arr)
    {
        free(arr->data);
        free((void *)arr);
    }
}

/* Private: grow the array capacity. Returns true on success. */
static bool user_array_grow(UserArray *arr)
{
    size_t new_capacity = arr->capacity * GROWTH_FACTOR;
    User *new_data = realloc(arr->data, new_capacity * sizeof(User));
    if (!new_data)
        return false;

    arr->data = new_data;
    arr->capacity = new_capacity;
    return true;
}

bool user_array_push(UserArray *arr, const User *user)
{
    if (!arr || !user)
        return false;

    if (arr->size >= arr->capacity)
    {
        if (!user_array_grow(arr))
            return false;
    }

    arr->data[arr->size] = *user;
    arr->size++;
    return true;
}

bool user_array_pop(UserArray *arr, User *user)
{
    if (!arr || arr->size == 0)
        return false;

    if (user)
    {
        *user = arr->data[arr->size - 1];
    }
    arr->size--;
    return true;
}

bool user_array_insert(UserArray *arr, const size_t index, const User *user)
{
    if (!arr || !user || index > arr->size)
        return false;

    if (arr->size >= arr->capacity)
    {
        if (!user_array_grow(arr))
            return false;
    }

    for (size_t i = arr->size; i > index; i--)
    {
        arr->data[i] = arr->data[i - 1];
    }

    arr->data[index] = *user;
    arr->size++;
    return true;
}

bool user_array_remove(UserArray *arr, const size_t index)
{
    if (!arr || index >= arr->size)
        return false;

    for (size_t i = index; i < arr->size - 1; i++)
    {
        arr->data[i] = arr->data[i + 1];
    }

    arr->size--;
    return true;
}

User *user_array_get(const UserArray *arr, const size_t index)
{
    if (!arr || index >= arr->size)
        return NULL;
    return &arr->data[index];
}

bool user_array_set(UserArray *arr, const size_t index, const User *user)
{
    if (!arr || !user || index >= arr->size)
        return false;
    arr->data[index] = *user;
    return true;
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

bool user_array_resize(UserArray *arr, const size_t new_capacity)
{
    if (!arr || new_capacity < arr->size)
        return false;

    User *new_data = realloc(arr->data, new_capacity * sizeof(User));
    if (!new_data)
        return false;

    arr->data = new_data;
    arr->capacity = new_capacity;
    return true;
}

int user_array_find_by_username(const UserArray *arr, const char *username)
{
    if (!arr || !username)
        return -1;

    for (size_t i = 0; i < arr->size; i++)
    {
        if (strcmp(arr->data[i].username, username) == 0)
        {
            return (int)i;
        }
    }
    return -1;
}