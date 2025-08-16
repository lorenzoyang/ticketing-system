#ifndef USER_ARRAY_H
#define USER_ARRAY_H

#include "user.h"
#include <stddef.h>
#include <stdbool.h>

typedef struct
{
    User *data;
    size_t size;
    size_t capacity;
} UserArray;

// Initialize the dynamic array
UserArray *user_array_create(void);

// Destroy the dynamic array and free memory
void user_array_destroy(UserArray *arr);

// Add a user to the end of the array
bool user_array_push(UserArray *arr, const User *user);

// Remove and return the last user (returns 0 on success, -1 if empty)
bool user_array_pop(UserArray *arr, User *user);

// Insert a user at a specific index
bool user_array_insert(UserArray *arr, size_t index, const User *user);

// Remove a user at a specific index
bool user_array_remove(UserArray *arr, size_t index);

// Get a user at a specific index (returns NULL if index is invalid)
User *user_array_get(UserArray *arr, size_t index);

// Set a user at a specific index
bool user_array_set(UserArray *arr, size_t index, const User *user);

// Get the current size of the array
size_t user_array_size(const UserArray *arr);

// Get the current capacity of the array
size_t user_array_capacity(const UserArray *arr);

// Check if the array is empty
bool user_array_empty(const UserArray *arr);

// Clear all elements from the array
void user_array_clear(UserArray *arr);

// Resize the array to a specific capacity
bool user_array_resize(UserArray *arr, size_t new_capacity);

// Find a user by username (returns index, or -1 if not found)
int user_array_find_by_username(const UserArray *arr, const char *username);

#endif // USER_ARRAY_H