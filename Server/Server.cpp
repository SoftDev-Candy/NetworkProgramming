#include "pch.h"


int main(int argc, char* argv) {

    std::cout << "============ SERVER ============" << std::endl;

    std::cout << "=== Step 1- Set up DLL ===" << std::endl;

    SOCKET serverSocket, acceptSocket;
    int port = 55555;
    WSADATA wsaData;
    int wsaerr;
    WORD wVersionRequested = MAKEWORD(2, 2); // I dont know what this does yet ,what does make word do ??? // 
    wsaerr = WSAStartup(wVersionRequested, &wsaData);
    if (wsaerr != 0)
    {
        std::cout << "The Winsock dll not found!" << std::endl;
        return 0;
    }
    else
    {
        std::cerr << "The Winsock dll found !" << std::endl;
        std::cerr << "The Status :" << wsaData.szSystemStatus << std::endl;
    }

    //Server Socket 
    std::cout << "=== Step 2- Set up the Server Socket ===" << std::endl;
    serverSocket = INVALID_SOCKET;
    serverSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (serverSocket == INVALID_SOCKET)
    {
        std::cout << "Error at Socket(): " << WSAGetLastError() << std::endl;
        WSACleanup();
        return 0;
    }
    else
    {
        std::cout << "Socket() is OK ~!" << std::endl;
    }

    std::cout << "=== Step 3- Bind the Socket ===" << std::endl;

    sockaddr_in service;
    service.sin_family = AF_INET;
    InetPton(AF_INET, _T("127.0.0.1"), &service.sin_addr.s_addr);
    service.sin_port = htons(port);//this converts data from little Endain to big Endian because that is how the network store byte in the right order 
    if (bind(serverSocket, (SOCKADDR*)&service, sizeof(service)) == SOCKET_ERROR)
    {
        std::cout << "bind() failed " << WSAGetLastError() << std::endl;
        closesocket(serverSocket);
        WSACleanup();
        return 0;
    }
    else
    {
        std::cout << "bind() is OK!" << std::endl;
    }

    std::cout << "=== Step 4 - Initiate Listen ===" << std::endl;

    if (listen(serverSocket, 1) == SOCKET_ERROR)
    {
        std::cout << "listen(): Error listening on socket" << std::endl;
    }
    else
    {
        std::cout << "Listen() is Ok, I'm Waiting on connections...." << std::endl;
    }

    std::cout << "=== Step 5 - Accept connections ===" << std::endl;

    acceptSocket = accept(serverSocket, NULL, NULL);

    if (acceptSocket == INVALID_SOCKET)
    {
        std::cout << "Accept FAILED: " << WSAGetLastError() << std::endl;
        WSACleanup();
        return -1;
    }

    std::cout << "Accepted Connection" << std::endl;


    std::cout << "=== Step 6 - Chat to the client ===" << std::endl;
    char buffer[200];

    int byteCount = recv(acceptSocket ,buffer, 200,0 );

    if (byteCount > 0)
    {
        std::cout << "Message sent" << std::endl;
    }
    else
    {
        WSACleanup();
    }

    char confirmation[200] = "Message Recieved";

    byteCount = send(acceptSocket ,confirmation,200,0);

    if (byteCount > 0)
    {
        std::cout << "Message sent" << std::endl;
    }
    else
    {
        WSACleanup();
    }

    std::cout << "=== Step 7 - Close socket ===" << std::endl;
    
    system("pause");
    WSACleanup();
    
    return 0;
}
