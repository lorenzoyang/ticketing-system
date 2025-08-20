#include <stdio.h>
#include <string.h>

#include "menu.h"
#include "request_handler.h"
#include "request_sender.h"

static RVoid read_line(char *buffer, const int size)
{
    if (fgets(buffer, size, stdin) == NULL)
    {
        return RVoid_err("Failed to read input");
    }

    buffer[strcspn(buffer, "\n")] = '\0';
    return RVoid_ok();
}

static void clear_input_buffer()
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
        ;
}

RUser login_menu(const int client_fd)
{
    User user;

    printf("---LOGIN---\n");

    printf("Username: ");
    RVoid read_result = read_line(user.username, MAX_USERNAME_LENGTH);
    if (RVoid_is_err(read_result))
    {
        clear_input_buffer();
        return RUser_err(read_result.err_msg);
    }

    printf("Password: ");
    read_result = read_line(user.password, MAX_PASSWORD_LENGTH);
    if (RVoid_is_err(read_result))
    {
        clear_input_buffer();
        return RUser_err(read_result.err_msg);
    }

    RVoid login_result = send_login_request(client_fd, &user);
    if (RVoid_is_err(login_result))
        return RUser_err(login_result.err_msg);

    RVoid response_result = handle_login_response(client_fd);
    if (RVoid_is_err(response_result))
        return RUser_err(response_result.err_msg);

    return RUser_ok(user);
}