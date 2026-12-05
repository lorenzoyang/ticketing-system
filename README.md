# Operating Systems Project Report

## Build and Run Instructions

The project was developed in the `C` programming language and is intended to be compiled and executed in a Linux/Unix environment. Compilation is managed through a `Makefile`, which automates executable generation and dependency handling.

### Requirements

To correctly compile and run the project, the following are required:

* a GCC compiler compatible with the C99 standard
* the `make` command
* a Linux operating system (or equivalent environment)

### Compilation

To compile the entire project from scratch, move to the root directory (where the `Makefile` is located) and run:

```bash
make rebuild
```

If only source files (.c/.h) were modified, run:

```bash
make
```

The command produces two executables inside the `build/` directory:

* `serverapp` — server executable
* `clientapp` — client executable

The compilation uses the following main flags:

* `-Wall -Wextra` to enable warnings
* `-std=c99` to ensure C99 compliance
* include directories for shared headers and the `cJSON` library

The `Makefile` automatically recompiles only modified files and manages header dependencies.

### Running the Project

Before starting clients, the server must be launched.

The server can be started with:

```bash
make run-server
```

or directly:

```bash
./build/serverapp
```

Once the server is running, one or more clients can be executed in separate terminals:

```bash
make run-client
```

or:

```bash
./build/clientapp
```

The client connects to the server and presents an interactive menu that allows users to create, view, and (if authenticated as agents) modify tickets.

#### Cleaning and Rebuilding

To remove all generated compilation files:

```bash
make clean
```

### Initial Data and Testing Environment

To simplify testing, debugging, and functional verification, the `data/` directory contains sample data and tools for automatic regeneration.

Specifically, it includes:

* `data/users.json` — test users with simple credentials (username u1–u6 and password p1–p6). Users `u5` and `u6` are configured as support agents, while the others are standard users.
* `data/tickets.json` — an initial set of tickets with fields consistent with the project data structures (id, title, description, creation_date, priority, status, assignee, creator).
* `data/seed_data.c` — an initialization program that generates JSON files using the same structures and functions as the main project, ensuring consistency with application logic and serialization format.
* `data/run_seed_data.sh` — a script that compiles and runs the seed program to deterministically regenerate initial data inside the `data/` directory.

This approach provides a reproducible testing environment with consistent and easily regenerable data, reducing errors caused by misaligned input files.

## Design and Implementation

> **Terminology note:** in this document, a `.c` + `.h` file pair is called a *module*, a subfolder containing multiple modules is called a *component*, and the folder containing multiple components is called the *project*.

The project implements a **ticketing (Help Desk) system** for managing support requests. The software is written in C and uses TCP sockets (`AF_INET`). Communication occurs over an IP network where entities are identified by an IP address and TCP port. For testing and development simplicity, the loopback address `127.0.0.1` is used.

The architecture follows the **client–server model** and is organized into three main components:

* **Client:** handles user interaction through a CLI, collects requests, and sends them to the server.
* **Server:** receives client requests, processes them, and manages ticket persistence and manipulation.
* **Common:** shared data structures, JSON serialization/deserialization functions, and utilities.

Although the components belong to the same logical project, compilation produces two executables:

* **clientapp** = `client` + `common`
* **serverapp** = `server` + `common`

> **Design choice:** this organization improves separation of concerns while keeping shared resources centralized, avoiding unnecessary complexity such as separate dynamic libraries.

### Communication Model

Client–server communication uses TCP sockets.
The server listens on a specific port (e.g., 8080), and the client connects to send requests.

The message payload format is **JSON**.

> **Design choice:** JSON makes messages human-readable and simplifies debugging and parsing compared to binary or custom text protocols.

### Execution Flow

1. The server starts and listens for incoming connections.
2. The client starts and connects to the server (multiple concurrent clients are supported).
3. The client serializes a request into JSON and sends it.
4. The server receives, deserializes, and processes the request.
5. The server sends a JSON response.
6. The client deserializes and displays the result.

## Common Component

This component contains core data entities such as `Ticket` and `User`, their collections, and JSON management functions based on the `cJSON` library.

### `result` Module

A custom error-handling mechanism was implemented to improve expressiveness compared to simple return codes.

A generic `Result` structure encapsulates:

* a success/failure boolean
* a return value (`Type`) in case of success
* an error message string in case of failure

Since the return type varies, the macro `DEFINE_RESULT_TYPE` generates type-specific structures with prefix `R` (e.g., `RUser`, `RTicket`).
For functions without return values, `RVoid` is used.

Utility functions include:

* `R##Type##_ok`
* `R##Type##_err`
* `R##Type##_is_err`

The macro:

```c
PROPAGATE_ERROR(result)
```

simplifies error propagation and improves readability.

### `protocol` Module

This module abstracts TCP communication details and solves two common problems.

#### Reliable send/receive

* `send_all()`
* `recv_all()`

These ensure full buffer transfer and handle `EINTR`.

#### Message framing

Since TCP is a byte stream:

* `send_with_size_prefix()`
* `recv_with_size_prefix()`

implement length-prefixed messaging.

## Client Component

Inside `client/net`:

### `request_sender`

Builds and sends JSON commands.

Example login request:

```json
{
  "command": LOGIN_COMMAND,
  "data": {
    USERNAME_FIELD: "<username>",
    PASSWORD_FIELD: "<password>"
  }
}
```

Example ticket creation:

```json
{
  "command": CREATE_TICKET_COMMAND,
  "data": {
    TITLE_FIELD: "<ticket_title>",
    DESCRIPTION_FIELD: "<ticket_description>",
    PRIORITY_FIELD: "<ticket_priority>",
    CREATOR_FIELD: "<ticket_creator>"
  }
}
```

### `response_handler`

Handles server responses.

### RPC Module

Encapsulates the request–response pattern into single function calls, hiding networking complexity.

## Server Component

Inside `server/net`:

### `response_sender`

Sends JSON responses.

Example login response:

```json
{
  "status": JSON_STATUS_SUCCESS,
  "message": "Login successful",
  "data": { ... }
}
```

or

```json
{
  "status": JSON_STATUS_ERROR,
  "message": "Login failed"
}
```

### `request_handler`

Dispatches requests to application logic.

## Concurrency and Data Consistency

The server handles multiple clients using `fork()`.

Since child processes share the persistent ticket database (`data/tickets.json`), synchronization is required to prevent:

* race conditions
* lost updates
* file corruption

All ticket operations are routed through `ticket_operations` using:

```
execute_ticket_list_operation
```

which implements a **cooperative file lock** using `fcntl`.

Workflow:

1. Open file (`O_RDONLY` or `O_RDWR | O_CREAT`)
2. Acquire lock with `F_SETLKW`

   * shared lock (`F_RDLCK`) for reads
   * exclusive lock (`F_WRLCK`) for writes
3. Critical section:

   * load JSON → build `TicketList`
   * execute callback operation
   * serialize and rewrite file if modified
4. Release lock and clean memory

This guarantees **logical atomicity** of ticket operations.

## Execution (Test Cases)

### Test Case 1 — Standard user ticket visualization

![Test Case](./img/test-case-1.png)

After authentication as a standard user, the client only shows tickets created by that user.
The server correctly filters results by the *creator* field.

This verifies:

* access control correctness
* isolation of user data

### Test Case 2 — Ticket status modification (agent)

![Test Case](./img/test-case-2.png)

A support agent views all tickets and updates a ticket status from **“In Progress”** to **“Closed”**.
The server updates the persistent database and confirms the operation.

This verifies:

* role-based privilege separation
* persistent data updates
* authenticated modification operations

## License

This project is released under the [MIT License](./LICENSE).

The following files are **not** covered by this license:

* `lib/cjson/` — the [cJSON](https://github.com/DaveGamble/cJSON) library by Dave Gamble and cJSON contributors, distributed under its own MIT License (see the notice at the top of `cJSON.c` and `cJSON.h`).
* `LabSO_Progetto2024_25.pdf` — the official assignment specification, which belongs to its authors (the course instructors) and is included for reference only.
