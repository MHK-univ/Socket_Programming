#pragma comment(lib, "ws2_32.lib") //Windows socket library
#include <winsock2.h> //Windows socket header
#include <stdio.h> //Standard input/output header
#define Max_Buf 1024 //Maximum buffer size


int main(void) {
	WSADATA wsaData; //WSADATA structure to hold information about the Windows Sockets implementation
	if(WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) { //Initialize Winsock
		printf("WSAStartup failed with error: %d\n", WSAGetLastError()); //Print error message if initialization fails
		return 1; //Return error code
	}

	SOCKET s = socket(AF_INET, SOCK_STREAM, 0); //Create a TCP socket

	if(s == INVALID_SOCKET) { //Check if socket creation failed
		printf("Socket creation failed with error: %d\n", WSAGetLastError()); //Print error message if socket creation fails
		WSACleanup(); //Clean up Winsock
		return 1; //Return error code
	}

	closesocket(s); //Close the socket

	WSACleanup(); //Clean up Winsock

	return 0;
}