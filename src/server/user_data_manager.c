#include <stdbool.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#include "user.h"
#include "user_array.h"
#include "utils.h"

// Helper function to parse UserType from string
static UserType parse_user_type(const char *type_str)
{
    if (!type_str)
        return USER_CLIENT;

    if (strcmp(type_str, "AGENT") == 0 || strcmp(type_str, "agent") == 0)
    {
        return USER_AGENT;
    }
    return USER_CLIENT; // Default to CLIENT
}

// Parse a single CSV line into a User struct
static bool parse_csv_line(const char *line, User *user)
{
    if (!line || !user)
        return false;

    char line_copy[512];
    strncpy(line_copy, line, sizeof(line_copy) - 1);
    line_copy[sizeof(line_copy) - 1] = '\0';

    // Parse CSV fields (assuming format: username,password,type)
    char *username = strtok(line_copy, ",");
    char *password = strtok(NULL, ",");
    char *type_str = strtok(NULL, ",");

    if (!username || !password || !type_str)
    {
        return false;
    }

    // Trim whitespace from all fields
    trim_whitespace(username);
    trim_whitespace(password);
    trim_whitespace(type_str);

    // Validate field lengths
    if (strlen(username) >= MAX_USERNAME_LENGTH ||
        strlen(password) >= MAX_PASSWORD_LENGTH)
    {
        return false;
    }

    // Copy data to User struct
    strncpy(user->username, username, MAX_USERNAME_LENGTH - 1);
    user->username[MAX_USERNAME_LENGTH - 1] = '\0';

    strncpy(user->password, password, MAX_PASSWORD_LENGTH - 1);
    user->password[MAX_PASSWORD_LENGTH - 1] = '\0';

    user->type = parse_user_type(type_str);

    return true;
}

LoadResult load_users_from_csv(const char *filename, UserArray **user_array)
{
    if (!filename || !user_array)
    {
        return LOAD_ERROR_INVALID_PARAMS;
    }

    FILE *file = fopen(filename, "r");
    if (!file)
    {
        return LOAD_ERROR_FILE_NOT_FOUND;
    }

    // Create new UserArray
    *user_array = user_array_create();
    if (!*user_array)
    {
        fclose(file);
        return LOAD_ERROR_MEMORY;
    }

    char line[512];
    int line_number = 0;
    bool header_skipped = false;

    while (fgets(line, sizeof(line), file))
    {
        line_number++;

        // Skip empty lines
        trim_whitespace(line);
        if (strlen(line) == 0)
        {
            continue;
        }

        // Skip header line (first non-empty line)
        if (!header_skipped)
        {
            header_skipped = true;
            // Check if it looks like a header
            if (strstr(line, "username") || strstr(line, "Username") ||
                strstr(line, "USERNAME") || strstr(line, "user"))
            {
                continue;
            }
        }

        User user;
        if (parse_csv_line(line, &user))
        {
            // Check for duplicate usernames
            if (user_array_find_by_username(*user_array, user.username) != -1)
            {
                fprintf(stderr, "Warning: Duplicate username '%s' on line %d, skipping\n",
                        user.username, line_number);
                continue;
            }

            if (!user_array_push(*user_array, &user))
            {
                user_array_destroy(*user_array);
                *user_array = NULL;
                fclose(file);
                return LOAD_ERROR_MEMORY;
            }
        }
        else
        {
            fprintf(stderr, "Warning: Invalid data format on line %d: %s\n",
                    line_number, line);
        }
    }

    fclose(file);

    if (user_array_size(*user_array) == 0)
    {
        user_array_destroy(*user_array);
        *user_array = NULL;
        return LOAD_ERROR_NO_DATA;
    }

    return LOAD_SUCCESS;
}

// Optional: Save users back to CSV
bool save_users_to_csv(const char *filename, const UserArray *user_array)
{
    if (!filename || !user_array)
    {
        return false;
    }

    FILE *file = fopen(filename, "w");
    if (!file)
    {
        return false;
    }

    // Write header
    fprintf(file, "username,password,type\n");

    // Write user data
    for (size_t i = 0; i < user_array_size(user_array); i++)
    {
        User *user = user_array_get(user_array, i);
        if (user)
        {
            const char *type_str = (user->type == USER_AGENT) ? "AGENT" : "CLIENT";
            fprintf(file, "%s,%s,%s\n", user->username, user->password, type_str);
        }
    }

    fclose(file);
    return true;
}