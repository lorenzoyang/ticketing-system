#include <stdbool.h>

#include "cJSON.h"
#include "user_array.h"

bool save_user_array_to_file(const UserArray *user_array, const char *file_path)
{
    if (!user_array || !file_path)
        return false;

    cJSON *jarray = cJSON_CreateArray();
    if (!jarray)
        return false;

    size_t n = user_array_size(user_array);
    for (size_t i = 0; i < n; ++i)
    {
        User *u = user_array_get((UserArray *)user_array, i);
        if (!u)
            continue;

        cJSON *obj = cJSON_CreateObject();
        if (!obj)
        {
            cJSON_Delete(jarray);
            return false;
        }

        /* Serialize username (must exist on User as seen in workspace) */
        if (u->username)
            cJSON_AddStringToObject(obj, "username", u->username);
        else
            cJSON_AddStringToObject(obj, "username", "");

        cJSON_AddItemToArray(jarray, obj);
    }
}