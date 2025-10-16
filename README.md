# Simple Client-Server Socket Communication

A basic Windows Sockets (Winsock) implementation demonstrating TCP client-server communication in C++.

## Overview

This project contains two programs that demonstrate fundamental socket programming concepts:
- **Server**: Listens for incoming connections and receives/sends messages
- **Client**: Connects to the server and exchanges messages

## Demo

![Demo](Docs/ServerHandShake-ezgif.com-video-to-gif-converter.gif)

[Watch Full Demo](Docs/ServerHandShake.mp4)

## Features

- TCP socket communication using Winsock2
- Simple message exchange between client and server
- Basic error handling and connection management
- Localhost communication on port 55555

## How It Works

### Server Process
1. Initializes Winsock DLL
2. Creates and configures a server socket
3. Binds the socket to localhost (127.0.0.1) on port 55555
4. Listens for incoming connections
5. Accepts client connection
6. Receives message from client
7. Sends confirmation back to client

### Client Process
1. Initializes Winsock DLL
2. Creates a client socket
3. Connects to the server at 127.0.0.1:55555
4. Sends user-entered message to server
5. Receives confirmation from server

## Requirements

- Windows OS
- Visual Studio (or compatible C++ compiler with Winsock support)
- Winsock2 library (`ws2_32.lib`)

## Building and Running

1. **Build both projects** in Visual Studio
2. **Run the Server first**:
   - The server will wait for connections
3. **Run the Client**:
   - Enter a message when prompted
   - The message will be sent to the server
   - You'll receive a confirmation response

## Code Structure

### Server (`server.cpp`)
- Sets up listening socket
- Accepts one client connection
- Receives and acknowledges messages

### Client (`client.cpp`)
- Connects to server
- Sends user input
- Receives server response

## Key Concepts Demonstrated

- **Winsock Initialization**: `WSAStartup()` to initialize the Winsock library
- **Socket Creation**: Using `socket()` to create TCP sockets
- **Server Binding**: `bind()` to associate socket with IP/port
- **Server Listening**: `listen()` to wait for connections
- **Connection**: `connect()` (client) and `accept()` (server)
- **Data Transfer**: `send()` and `recv()` for message exchange
- **Cleanup**: `closesocket()` and `WSACleanup()`

## Network Details

- **Protocol**: TCP (SOCK_STREAM)
- **Address Family**: IPv4 (AF_INET)
- **IP Address**: 127.0.0.1 (localhost)
- **Port**: 55555
- **Byte Order**: Network byte order using `htons()`

## Notes

- This is a learning project demonstrating basic socket concepts
- The server accepts only one connection at a time
- Messages are limited to 200 bytes
- Currently configured for localhost communication only

## Future Improvements

- [ ] Support multiple simultaneous clients
- [ ] Add multi-threaded message handling
- [ ] Implement continuous message exchange (chat loop)
- [ ] Add error recovery mechanisms
- [ ] Support remote connections beyond localhost

## Learning Resources

This project is ideal for understanding:
- Windows socket programming basics
- Client-server architecture
- TCP communication fundamentals
- Network byte ordering

## License

[Your chosen license]

## Author

[Your name/username]
