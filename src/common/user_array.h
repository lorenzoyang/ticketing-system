#ifndef USER_ARRAY_H
#define USER_ARRAY_H

#include "user.h"
#include <stddef.h>
#include <stdbool.h>

/**
 * @struct UserArray
 * @brief A resizable array container for User elements.
 *
 * - data: pointer to allocated array of User elements.
 * - size: number of valid elements stored.
 * - capacity: total allocated capacity.
 */
typedef struct
{
    User *data;
    size_t size;
    size_t capacity;
} UserArray;

/**
 * @brief Create a new empty UserArray.
 * @return Pointer to allocated UserArray, or NULL on allocation failure.
 */
UserArray *user_array_create(void);

/**
 * @brief Destroy a UserArray and free its memory.
 * @param arr Pointer to UserArray to destroy (NULL is allowed).
 */
void user_array_destroy(const UserArray *arr);

/**
 * @brief Append a user to the end of the array.
 * @param arr Target UserArray.
 * @param user Pointer to User to copy into the array.
 * @return true on success, false on failure (NULL args or allocation error).
 */
bool user_array_push(UserArray *arr, const User *user);

/**
 * @brief Remove the last user from the array and optionally copy it out.
 * @param arr Target UserArray.
 * @param user If non-NULL, receives the popped User value.
 * @return true on success, false if array is NULL or empty.
 */
bool user_array_pop(UserArray *arr, User *user);

/**
 * @brief Insert a user at a specific index (shifts following elements).
 * @param arr Target UserArray.
 * @param index Insertion index (0..size).
 * @param user User to insert.
 * @return true on success, false on invalid args or allocation failure.
 */
bool user_array_insert(UserArray *arr, const size_t index, const User *user);

/**
 * @brief Remove the user at index (shifts following elements left).
 * @param arr Target UserArray.
 * @param index Index of element to remove (must be < size).
 * @return true on success, false on invalid args.
 */
bool user_array_remove(UserArray *arr, const size_t index);

/**
 * @brief Get a pointer to the element at index.
 * @param arr Target UserArray.
 * @param index Index to retrieve.
 * @return Pointer to User or NULL if arr is NULL or index out of range.
 */
User *user_array_get(const UserArray *arr, const size_t index);

/**
 * @brief Overwrite the element at index with the provided user.
 * @param arr Target UserArray.
 * @param index Index to set (must be < size).
 * @param user Source User value.
 * @return true on success, false on invalid args.
 */
bool user_array_set(UserArray *arr, const size_t index, const User *user);

/**
 * @brief Get current number of elements.
 * @param arr Target UserArray.
 * @return size (0 if arr is NULL).
 */
size_t user_array_size(const UserArray *arr);

/**
 * @brief Get current capacity.
 * @param arr Target UserArray.
 * @return capacity (0 if arr is NULL).
 */
size_t user_array_capacity(const UserArray *arr);

/**
 * @brief Check whether array is empty.
 * @param arr Target UserArray.
 * @return true if empty or arr is NULL.
 */
bool user_array_empty(const UserArray *arr);

/**
 * @brief Remove all elements (size becomes 0). Capacity not changed.
 * @param arr Target UserArray.
 */
void user_array_clear(UserArray *arr);

/**
 * @brief Resize internal storage to at least new_capacity.
 * @param arr Target UserArray.
 * @param new_capacity New capacity (must be >= current size).
 * @return true on success, false on failure or invalid args.
 */
bool user_array_resize(UserArray *arr, const size_t new_capacity);

/**
 * @brief Find a user by username.
 * @param arr Target UserArray.
 * @param username Null-terminated username to search for.
 * @return Index of matching user, or -1 if not found or on invalid args.
 */
int user_array_find_by_username(const UserArray *arr, const char *username);

#endif // USER_ARRAY_H