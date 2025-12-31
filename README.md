In this commit I re-uploaded the full project with the complete implementation of the assignment. The project:
This repository contains a full implementation of Laboratory Work №5: “Data Exchange via Named Pipes”.


Project overview
The project demonstrates interprocess communication and controlled access to a shared binary file using named pipes.
It follows the requirements of operating systems coursework and is implemented using C++ and the WinAPI without complex external dependencies.


Project structure

The solution consists of three separate projects:

Server
Creates and initializes a binary file containing employee records.
Manages concurrent access to file records.
Processes client requests for reading and modifying records.
Ensures correct synchronization:
Multiple clients may read simultaneously.
Write access is exclusive and blocks other clients.
Outputs the final state of the file after all clients finish.

Client
Connects to the server via a named pipe.
Allows the user to:
Read an employee record by ID.
Modify an employee record by ID.
Release access or exit.
Sends requests and receives responses through the pipe protocol.

Shared module (LAB5OS / common)
Contains common data structures and logic:
employee structure definition.
File access and storage logic.
Named pipe communication protocol.
Used by both Server and Client projects.

Key features
Named pipes for interprocess communication.
Binary file access with record-level synchronization.
FIFO-style request handling.
Separation of server, client, and shared logic.
Console-based user interaction.
Fully matches the original laboratory assignment requirements.

How to run
Open the solution in Visual Studio.
Build the solution.
Set Server as the startup project and run it.
Launch one or more instances of Client.
Interact with the system via console commands.
