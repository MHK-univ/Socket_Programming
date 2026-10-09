#pragma comment(lib, "ws2_32.lib") //Windows socket library
#include <winsock2.h> //Windows socket header
#include <WS2tcpip.h> //Windows socket header for IPv6
#include <stdio.h> //Standard input/output header
#define MAX_BUF 1024 //Maximum buffer size

int main(void) {
	WSADATA wsaData; //WSADATA structure to hold information about the Windows Sockets implementation
	if(WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) { //Initialize Winsock
		printf("WSAStartup failed with error: %d\n", WSAGetLastError()); //Print error message if initialization fails
		return 1; //Return error code
	}

	SOCKET s = socket(AF_INET6, SOCK_STREAM, 0); //Create a TCP socket for IPv6

	if(s == INVALID_SOCKET) { //Check if socket creation failed
		printf("Socket creation failed with error: %d\n", WSAGetLastError()); //Print error message if socket creation fails
		WSACleanup(); //Clean up Winsock
		return 1; //Return error code
	}

	SOCKADDR_IN my_addr; //Structure to hold the address of the socket
	ZeroMemory(&my_addr, sizeof(my_addr)); //Zero out the structure
	my_addr.sin_family = AF_INET; //Set the address family to IPv4
	my_addr.sin_port = htons(50000); //Set the port number to 50000
	inet_pton(AF_INET, "165.229.130.209", &(my_addr.sin_addr.s_addr)); //Convert the IP address from string to binary form and store it in the structure
	bind(s, (SOCKADDR*)&my_addr, sizeof(my_addr)); //Bind the socket to the address and port number

	closesocket(s); //Close the socket

	WSACleanup(); //Clean up Winsock

	return 0;
}