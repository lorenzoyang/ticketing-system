/**
 * Questo codice C non fa parte del progetto principale: serve esclusivamente per
 * generare i dati iniziali con cui avviare l’applicazione.
 *
 * - La funzione `populate_users` crea e popola un array di utenti di esempio.
 * - La funzione `populate_tickets` è predisposta per popolare un array di ticket iniziali.
 *
 * MODI PER ESEGUIRE IL POPOLAMENTO DEI DATI:
 *
 * 1. Eseguire lo script con bash, senza modificare i permessi:
 *      bash ./run_seed_data.sh
 *
 * 2. Rendere eseguibile lo script e lanciarlo direttamente:
 *      chmod +x run_seed_data.sh
 *      ./run_seed_data.sh
 *
 * 3. Compilare manualmente questo file e lanciare l’eseguibile:
 *      gcc -o seed_data seed_data.c ../src/common/user_array.c ../src/common/ticket_list.c ../src/common/ticket.c ../src/server/data_manager.c ../lib/cjson/cJSON.c -I../src/common -I../lib/cjson
 *
 */

#include <stdio.h>
#include <stdlib.h>

#include "../src/common/user_array.h"

#define USERS_JSON_PATH "users.json"
#define TICKETS_JSON_PATH "tickets.json"

RVoid save_user_array_to_file(const UserArray *users, const char *filename);

void populate_users()
{
    RUserArrayPtr result_users = user_array_create();
    if (RUserArrayPtr_is_err(result_users))
    {
        fprintf(stderr, "Failed to create user array: %s\n", result_users.err_msg);
        exit(EXIT_FAILURE);
    }

    UserArrayPtr users = result_users.value;
    /******************************************************************
     * SEZIONE DI POPOLAMENTO DATI
     * Aggiungere qui gli utenti iniziali che verranno salvati
     * nel file USERS_JSON_PATH.
     ******************************************************************/
    User user1 = {
        .username = "username1",
        .password = "password1",
        .type = USER_STANDARD};
    user_array_push(users, &user1);
    User user2 = {
        .username = "username2",
        .password = "password2",
        .type = USER_STANDARD};
    user_array_push(users, &user2);
    User user3 = {
        .username = "username3",
        .password = "password3",
        .type = USER_AGENT};
    user_array_push(users, &user3);
    User user4 = {
        .username = "username4",
        .password = "password4",
        .type = USER_AGENT};
    user_array_push(users, &user4);
    User user5 = {
        .username = "username5",
        .password = "password5",
        .type = USER_STANDARD};
    user_array_push(users, &user5);
    User user6 = {
        .username = "username6",
        .password = "password6",
        .type = USER_STANDARD};
    user_array_push(users, &user6);
    /******************************************************************/

    if (RVoid_is_err(save_user_array_to_file(users, USERS_JSON_PATH)))
    {
        fprintf(stderr, "Failed to save user data to file\n");
        exit(EXIT_FAILURE);
    }
}

void populate_tickets()
{
}

int main()
{
    populate_users();
    populate_tickets();
    return 0;
}
