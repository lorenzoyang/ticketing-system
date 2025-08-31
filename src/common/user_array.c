#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#include "user_array.h"
#include "cJSON.h"

#define INITIAL_CAPACITY 8
#define GROWTH_FACTOR 2

RUserArrayPtr user_array_create()
{
    UserArray *arr = malloc(sizeof(UserArray));
    if (!arr)
    {
        return RUserArrayPtr_err("Failed to allocate memory for UserArray");
    }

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
    {
        return RVoid_err("Failed to allocate memory for UserArray growth");
    }

    arr->data = new_data;
    arr->capacity = new_capacity;
    return RVoid_ok();
}

RUserArrayPtr user_array_all_agents(const UserArray *arr)
{
    if (!arr)
    {
        return RUserArrayPtr_err("Invalid arguments: arr is NULL");
    }

    RUserArrayPtr result_arr = user_array_create();
    if (RUserArrayPtr_is_err(result_arr))
    {
        return result_arr;
    }

    UserArray *all_agents = result_arr.value;

    for (size_t i = 0; i < arr->size; i++)
    {
        RUserPtr user_result = user_array_get(arr, i);
        if (RUserPtr_is_err(user_result))
        {
            return RUserArrayPtr_err(user_result.err_msg);
        }

        User *user = user_result.value;
        if (user->type == USER_AGENT)
        {
            RVoid push_result = user_array_push(all_agents, user);
            if (RVoid_is_err(push_result))
            {
                return RUserArrayPtr_err(push_result.err_msg);
            }
        }
    }

    return RUserArrayPtr_ok(all_agents);
}

RVoid user_array_push(UserArray *arr, const User *user)
{
    if (!arr || !user)
    {
        return RVoid_err("Invalid arguments: arr or user is NULL");
    }

    if (arr->size >= arr->capacity)
    {
        RVoid result = user_array_grow(arr);
        if (RVoid_is_err(result))
        {
            return result;
        }
    }

    arr->data[arr->size] = *user;
    arr->size++;
    return RVoid_ok();
}

RVoid user_array_pop(UserArray *arr, User *user)
{
    if (!arr || arr->size == 0)
    {
        return RVoid_err("Invalid arguments: arr is NULL or empty");
    }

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
    {
        return RVoid_err("Invalid arguments: arr or user is NULL");
    }
    if (index > arr->size)
    {
        return RVoid_err("Invalid arguments: index is out of range");
    }

    if (arr->size >= arr->capacity)
    {
        RVoid result = user_array_grow(arr);
        if (RVoid_is_err(result))
        {
            return result;
        }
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
    {
        return RVoid_err("Invalid arguments: arr is NULL");
    }
    if (index >= arr->size)
    {
        return RVoid_err("Invalid arguments: index is out of range");
    }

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
    {
        return RUserPtr_err("Invalid arguments: arr is NULL");
    }
    if (index >= arr->size)
    {
        return RUserPtr_err("Invalid arguments: index is out of range");
    }
    return RUserPtr_ok(&arr->data[index]);
}

User *user_array_find_by_username(const UserArray *arr, const char *username)
{
    if (!arr || !username)
    {
        return NULL;
    }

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
    {
        return RVoid_err("Invalid arguments: arr or user is NULL");
    }
    if (index >= arr->size)
    {
        return RVoid_err("Invalid arguments: index is out of range");
    }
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
    {
        return RVoid_err("Invalid arguments: arr is NULL");
    }
    if (new_capacity < arr->size)
    {
        return RVoid_err("Invalid arguments: new_capacity is less than current size");
    }

    User *new_data = realloc(arr->data, new_capacity * sizeof(User));
    if (!new_data)
    {
        return RVoid_err("Failed to allocate memory for UserArray resize");
    }

    arr->data = new_data;
    arr->capacity = new_capacity;
    return RVoid_ok();
}

RCharPtr user_array_to_json(const UserArray *users)
{
    if (!users)
    {
        return RCharPtr_err("Invalid argument: users is NULL");
    }

    cJSON *root = cJSON_CreateArray();
    if (!root)
    {
        return RCharPtr_err("Failed to create JSON array");
    }

    size_t n = user_array_size(users);
    for (size_t i = 0; i < n; ++i)
    {
        RUserPtr r = user_array_get(users, i);
        if (RUserPtr_is_err(r))
        {
            cJSON_Delete(root);
            return RCharPtr_err(r.err_msg);
        }

        User *u = r.value;

        cJSON *obj = cJSON_CreateObject();
        if (!obj)
        {
            cJSON_Delete(root);
            return RCharPtr_err("Failed to create JSON object");
        }

        cJSON_AddStringToObject(obj, USERNAME_FIELD, u->username);
        cJSON_AddStringToObject(obj, PASSWORD_FIELD, u->password);
        cJSON_AddNumberToObject(obj, USER_TYPE_FIELD, (int)u->type);
        cJSON_AddItemToArray(root, obj);
    }

    char *json = cJSON_Print(root);
    cJSON_Delete(root);
    if (!json)
    {
        return RCharPtr_err("Failed to convert JSON to string");
    }

    return RCharPtr_ok(json);
}

RUserArrayPtr user_array_from_json(const char *json)
{
    if (!json)
    {
        return RUserArrayPtr_err("Invalid argument: json is NULL");
    }

    cJSON *root = cJSON_Parse(json);
    cJSON_free((void *)json);
    if (!root)
    {
        return RUserArrayPtr_err("Failed to parse JSON");
    }

    if (!cJSON_IsArray(root))
    {
        cJSON_Delete(root);
        return RUserArrayPtr_err("JSON root is not an array");
    }

    RUserArrayPtr result_arr = user_array_create();
    if (RUserArrayPtr_is_err(result_arr))
    {
        cJSON_Delete(root);
        return result_arr;
    }

    UserArray *arr = result_arr.value;

    int count = cJSON_GetArraySize(root);
    for (int i = 0; i < count; ++i)
    {
        cJSON *item = cJSON_GetArrayItem(root, i);
        if (!item || !cJSON_IsObject(item))
        {
            user_array_destroy(arr);
            cJSON_Delete(root);
            return RUserArrayPtr_err("Invalid JSON object for User");
        }

        cJSON *jusername = cJSON_GetObjectItem(item, USERNAME_FIELD);
        cJSON *jpassword = cJSON_GetObjectItem(item, PASSWORD_FIELD);
        cJSON *jtype = cJSON_GetObjectItem(item, USER_TYPE_FIELD);

        if (!jusername || !cJSON_IsString(jusername) || !jpassword || !cJSON_IsString(jpassword) || !jtype || !cJSON_IsNumber(jtype))
        {
            user_array_destroy(arr);
            cJSON_Delete(root);
            return RUserArrayPtr_err("Malformed user object");
        }

        User u;
        memset(&u, 0, sizeof(u));
        snprintf(u.username, MAX_USERNAME_LENGTH, "%s", cJSON_GetStringValue(jusername));
        snprintf(u.password, MAX_PASSWORD_LENGTH, "%s", cJSON_GetStringValue(jpassword));
        u.type = (UserType)(int)cJSON_GetNumberValue(jtype);

        RVoid result_push = user_array_push(arr, &u);
        if (RVoid_is_err(result_push))
        {
            user_array_destroy(arr);
            cJSON_Delete(root);
            return RUserArrayPtr_err(result_push.err_msg);
        }
    }

    cJSON_Delete(root);
    return RUserArrayPtr_ok(arr);
}

RVoid user_array_print(const UserArray *arr)
{
    if (!arr)
    {
        return RVoid_err("Invalid argument: arr is NULL");
    }

    if (user_array_empty(arr))
    {
        printf("\n");
        printf("=============================================================\n");
        printf("                       NESSUN UTENTE                       \n");
        printf("=============================================================\n");
        printf("\nNon ci sono utenti disponibili al momento.\n");

        return RVoid_ok();
    }

    printf("\n");
    printf("=============================================================\n");
    printf("                      ELENCO UTENTI                        \n");
    printf("                      Totale: %zu                          \n", arr->size);
    printf("=============================================================\n");

    for (size_t i = 0; i < arr->size; i++)
    {
        const User *u = &arr->data[i];

        RVoid print_result = user_print(u, (int)(i + 1));
        if (RVoid_is_err(print_result))
        {
            return print_result;
        }
    }

    printf("\nVisualizzazione completata - %zu utenti mostrati\n", arr->size);

    return RVoid_ok();
}