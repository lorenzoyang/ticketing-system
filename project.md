**University of Florence**
School of Mathematical, Physical and Natural Sciences
Bachelor’s Degree in Computer Science

**Operating Systems: Laboratory Module**

**Project Description**
Academic Year 2024/25

You are required to develop, using AF_INET domain sockets, an infrastructure for the creation, management, and consultation of a support request system (Ticketing System – Help Desk) that includes the following components:

**Server:**
Responsible for accepting connections from clients and handling their support requests (tickets) through a ticketing system.
Each ticket is represented by a record containing at least the following information:

* Title
* Problem description
* Creation date
* Priority
* Status (open, in progress, closed)
* Support agent assigned to resolution

The server also manages user authentication through login. Only authorized support agents can modify tickets (change status, modify/assign priority, etc.), while standard clients can only submit new requests and view the status of their submitted requests.

**Client:**
Connects to the server and interacts with the ticketing system.
There are two types of users: standard clients and authorized support agents.

Standard clients are allowed to:

* Submit new requests (tickets)
* Consult existing requests (via field-based search)

Authorized support agents, after authentication, are allowed to:

* Assign tickets to agents
* Modify the status of a ticket (in progress, closed) and its priority

**Basic operation of the software:**
The server is started and waits for connections from clients.
Some client processes are then launched, requesting a connection to the server.
Once started, clients connect to the server and choose an operation from an interactive menu: to submit, consult, or modify tickets (modification requires authentication).

You should also handle common error situations, such as:

* Incorrect syntax usage
* Searching for non-existent records
* Network errors
* Unauthorized access attempts

You may also consider possible extensions to the basic description above, such as:

* Managing ticket queue priorities
* Implementing a graphical user interface

---

！Important

Where Italian is used:
- User input and output strings
- Comments

Remember to change back to English after submitting the project.