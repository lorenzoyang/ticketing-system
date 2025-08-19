// #include <stdbool.h>
// #include <stdio.h>
// #include <stdlib.h>
// #include <string.h>

// #include "cJSON.h"
// #include "user_array.h"

// bool save_user_array_to_file(const UserArray *arr, const char *filepath)
// {
//     if (!arr || !filepath)
//         return false;

//     cJSON *root = cJSON_CreateArray();
//     if (!root)
//         return false;

//     size_t n = user_array_size(arr);
//     for (size_t i = 0; i < n; ++i)
//     {
//         const User *u = user_array_get(arr, i);
//         if (!u)
//         {
//             cJSON_Delete(root);
//             return false;
//         }

//         cJSON *obj = cJSON_CreateObject();
//         if (!obj)
//         {
//             cJSON_Delete(root);
//             return false;
//         }

//         if (!cJSON_AddStringToObject(obj, "username", u->username) ||
//             !cJSON_AddStringToObject(obj, "password", u->password) ||
//             !cJSON_AddNumberToObject(obj, "type", (int)u->type))
//         {
//             cJSON_Delete(obj);
//             cJSON_Delete(root);
//             return false;
//         }

//         cJSON_AddItemToArray(root, obj);
//     }

//     char *json = cJSON_Print(root);
//     if (!json)
//     {
//         cJSON_Delete(root);
//         return false;
//     }

//     FILE *f = fopen(filepath, "wb");
//     if (!f)
//     {
//         cJSON_free(json);
//         cJSON_Delete(root);
//         return false;
//     }

//     size_t len = strlen(json);
//     size_t written = fwrite(json, 1, len, f);

//     fclose(f);
//     cJSON_free(json);
//     cJSON_Delete(root);

//     return (written == len);
// }

// UserArray *load_user_array_from_file(const char *filepath)
// {
//     if (!filepath)
//         return NULL;

//     FILE *f = fopen(filepath, "rb");
//     if (!f)
//         return NULL;

//     if (fseek(f, 0, SEEK_END) != 0)
//     {
//         fclose(f);
//         return NULL;
//     }

//     long len = ftell(f);
//     if (len < 0)
//     {
//         fclose(f);
//         return NULL;
//     }
//     rewind(f);

//     char *buf = malloc((size_t)len + 1); // "+1" per aggiungere il terminatore nullo '\0'
//     if (!buf)
//     {
//         fclose(f);
//         return NULL;
//     }

//     size_t read = fread(buf, 1, (size_t)len, f);
//     if (read != (size_t)len)
//     {
//         fclose(f);
//         free(buf);
//         return NULL;
//     }

//     fclose(f);
//     buf[read] = '\0';

//     cJSON *root = cJSON_Parse(buf);
//     free(buf);
//     if (!root || !cJSON_IsArray(root))
//     {
//         if (root)
//             cJSON_Delete(root);
//         return NULL;
//     }

//     UserArray *arr = user_array_create();
//     if (!arr)
//     {
//         cJSON_Delete(root);
//         return NULL;
//     }

//     int count = cJSON_GetArraySize(root);
//     for (int i = 0; i < count; ++i)
//     {
//         cJSON *elem = cJSON_GetArrayItem(root, i);
//         if (!elem || !cJSON_IsObject(elem))
//         {
//             user_array_destroy(arr);
//             cJSON_Delete(root);
//             return NULL;
//         }

//         cJSON *jusername = cJSON_GetObjectItem(elem, "username");
//         cJSON *jpassword = cJSON_GetObjectItem(elem, "password");
//         cJSON *jtype = cJSON_GetObjectItem(elem, "type");

//         const char *username = (jusername ? cJSON_GetStringValue(jusername) : NULL);
//         const char *password = (jpassword ? cJSON_GetStringValue(jpassword) : NULL);
//         int type = (jtype ? (int)jtype->valuedouble : USER_CLIENT);

//         if (!username || !password)
//         {
//             return NULL;
//         }

//         User u;
//         memset(&u, 0, sizeof(u)); // Inizializza la struttura a zero
//         strncpy(u.username, username, MAX_USERNAME_LENGTH - 1);
//         u.username[MAX_USERNAME_LENGTH - 1] = '\0';
//         strncpy(u.password, password, MAX_PASSWORD_LENGTH - 1);
//         u.password[MAX_PASSWORD_LENGTH - 1] = '\0';
//         u.type = (type == USER_AGENT) ? USER_AGENT : USER_CLIENT;

//         if (!user_array_push(arr, &u))
//         {
//             user_array_destroy(arr);
//             cJSON_Delete(root);
//             return NULL;
//         }
//     }

//     cJSON_Delete(root);
//     return arr;
// }
