# Minimal HTTP Server in C

A simple, minimal HTTP/1.1 server written purely in C.

## Tech Stack

- **Language:** C
- **Build Tool:** Make (`Makefile`)
- **Networking:** POSIX Sockets (`sys/socket.h`, `netinet/in.h`), TCP/IP, HTTP/1.1
- **Concurrency:** POSIX Threads *(planned)*

## Supported Methods

- **`GET` & `HEAD`** — Serves static files from the server directory (`HEAD` returns response headers only).
- **`POST` & `PUT`** — Writes the incoming request body directly to the target file as-is:
  - Creates a new file if it does not exist.
  - Appends the payload if the file is already present.
  - Checks for missing parent directories and returns `404 Not Found` if the directory path does not exist.

## Security

- **Path Traversal Protection** — Validates requested paths across all methods (`GET`, `HEAD`, `POST`, and `PUT`) and denies access to forbidden paths or directory-jumping attempts (e.g., `/../`).

## Current Limitations

- **Single-Client Handling** — Currently processes one client connection at a time. Concurrency support is yet to be implemented.

## Request Handling

![Request Handling](public/images/server.png)