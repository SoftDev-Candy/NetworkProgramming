#include "pch.h"

int main(int argc, char* argv)
{
	std::cout << "============ SERVER ============" << std::endl;
	std::cout << "=== Step 1- Set up DLL ===" << std::endl;

	SOCKET clientSocket;  //Declaring things
	int port = 55555;
	WSADATA wsaData;
	int wsaerr;

	WORD wVersionRequired = MAKEWORD(2, 2);   
	wsaerr = WSAStartup(wVersionRequired, &wsaData); //startup funcition here 

	if (wsaerr != 0)
	{
		std::cout << "The Winsock dll not found !" << std::endl;
		return 0;
	}
	else
	{
		std::cout << "The WinSock dll found ! " << std::endl;
		std::cout << "The Status : " << wsaData.szSystemStatus << std::endl;
	}

	std::cout << "=== Step 2- Set up the Client Socket ===" << std::endl;

	clientSocket = INVALID_SOCKET;
	clientSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
	if (clientSocket == INVALID_SOCKET)
	{
		std::cout << "Error at Socket(): " << WSAGetLastError() << std::endl;
		WSACleanup();
		return 0;
	}
	else
	{
		std::cout << "Socket() is OK ~!" << std::endl;
	}

	std::cout << "=== Step 3- Connecting the Server ===" << std::endl;

	sockaddr_in clientService; 
	clientService.sin_family = AF_INET;
	InetPton(AF_INET, _T("127.0.0.1"), &clientService.sin_addr.s_addr);
	clientService.sin_port = htons(port);
	if (connect(clientSocket, (SOCKADDR*)&clientService, sizeof(clientService)) == SOCKET_ERROR)
	{
		std::cout << "Client:connect(): Failed to connect" << std::endl;
		WSACleanup();
		return 0;
	}
	else
	{
		std::cout << "Client connect() is Ok...." << std::endl;
		std::cout << "Client can start sending and reciving data ..." << std::endl;

	}

	std::cout << "=== Step 4- Chat to the Server ===" << std::endl;

	char buffer[200];

	std::cout << "Please enter a message to send to the server :";

	std::cin.getline(buffer , 200);

	int byteCount = send(clientSocket, buffer, 200, 0);

	if (byteCount > 0)
	{
		std::cout << "Message sent" << std::endl;
	}
	else
	{
		WSACleanup();
	}
	 byteCount = recv(clientSocket, buffer, 200, 0);

	if (byteCount > 0)
	{
		std::cout << "Message recived" << buffer << std::endl;
	}
	else
	{
		WSACleanup();
	}
	std::cout << "=== Step 5- CLose Socket ===" << std::endl;



	system("pause");
	WSACleanup();
	return 0;
}
