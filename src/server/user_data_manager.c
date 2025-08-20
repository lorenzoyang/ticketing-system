#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "user_data_manager.h"
#include "cJSON.h"

RVoid save_user_array_to_file(const UserArray *users, const char *filename)
{
    if (!users || !filename)
        return RVoid_err("Invalid arguments: users or filename is NULL");

    cJSON *root = cJSON_CreateArray();
    if (!root)
        return RVoid_err("Failed to create JSON array");

    size_t n = user_array_size(users);
    for (size_t i = 0; i < n; ++i)
    {
        RUserPtr r = user_array_get(users, i);
        if (RUserPtr_is_err(r))
        {
            cJSON_Delete(root);
            return RVoid_err(r.err_msg);
        }

        User *u = r.value;

        cJSON *obj = cJSON_CreateObject();
        if (!obj)
        {
            cJSON_Delete(root);
            return RVoid_err("Failed to create JSON object");
        }

        if (!cJSON_AddStringToObject(obj, "username", u->username))
            return RVoid_err("Failed to add username to JSON object");
        if (!cJSON_AddStringToObject(obj, "password", u->password))
            return RVoid_err("Failed to add password to JSON object");
        if (!cJSON_AddNumberToObject(obj, "type", (int)u->type))
            return RVoid_err("Failed to add type to JSON object");

        cJSON_AddItemToArray(root, obj);
    }

    char *json = cJSON_Print(root);
    cJSON_Delete(root);
    if (!json)
        return RVoid_err("Failed to convert JSON to string");

    FILE *f = fopen(filename, "wb");
    if (!f)
    {
        cJSON_free(json);
        return RVoid_err("Failed to open file for writing");
    }
    if (!fputs(json, f))
    {
        fclose(f);
        cJSON_free(json);
        return RVoid_err("Failed to write JSON to file");
    }

    fclose(f);
    cJSON_free(json);
    return RVoid_ok();
}

RUserArrayPtr load_user_array_from_file(const char *filename)
{
    if (!filename)
        return RUserArrayPtr_err("Invalid argument: filename is NULL");

    FILE *f = fopen(filename, "rb");
    if (!f)
        return RUserArrayPtr_err("Failed to open file for reading");

    fseek(f, 0, SEEK_END);
    long file_size = ftell(f);
    rewind(f);

    if (file_size <= 0)
    {
        fclose(f);
        return RUserArrayPtr_err("File is empty or invalid");
    }

    char *buffer = malloc((size_t)file_size + 1);
    if (!buffer)
    {
        fclose(f);
        return RUserArrayPtr_err("Failed to allocate memory for file buffer");
    }

    size_t read_size = fread(buffer, 1, (size_t)file_size, f);
    buffer[read_size] = '\0';
    fclose(f);

    if (!buffer)
        return RUserArrayPtr_err("Failed to read file");

    cJSON *root = cJSON_Parse(buffer);
    free(buffer);
    if (!root)
        return RUserArrayPtr_err("Failed to parse JSON");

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

        cJSON *jusername = cJSON_GetObjectItem(item, "username");
        cJSON *jpassword = cJSON_GetObjectItem(item, "password");
        cJSON *jtype = cJSON_GetObjectItem(item, "type");

        if (!jusername || !cJSON_IsString(jusername) || !jpassword || !cJSON_IsString(jpassword) || !jtype || !cJSON_IsNumber(jtype))
        {
            user_array_destroy(arr);
            cJSON_Delete(root);
            return RUserArrayPtr_err("Malformed user object");
        }

        User u;
        memset(&u, 0, sizeof(u));
        strncpy(u.username, cJSON_GetStringValue(jusername), MAX_USERNAME_LENGTH - 1);
        strncpy(u.password, cJSON_GetStringValue(jpassword), MAX_PASSWORD_LENGTH - 1);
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