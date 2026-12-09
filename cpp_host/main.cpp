#include <stdio.h>
#include <winsock2.h>
#include <iostream>
#include <Windows.h>
#include <mmdeviceapi.h>
#include <Ws2tcpip.h>

#pragma comment(lib,"ws2_32.lib") //Winsock Library

#define SERVER "127.0.0.1"	//ip address of udp server
#define BUFLEN 512	//Max length of buffer
#define PORT 8888	//The port on which to listen for incoming data

struct DATA {
	unsigned char instruction;
	float volume;
};

int main(void)
{
	struct sockaddr_in si_other;
	int s, slen = sizeof(si_other);
	char buf[BUFLEN];
	char message[BUFLEN];
	WSADATA wsa;
	DATA data;

	HRESULT hr = S_OK;

	// Initialise winsock
	printf("\nInitialising Winsock...");
	if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0)
	{
		printf("Failed. Error Code : %d", WSAGetLastError());
		exit(EXIT_FAILURE);
	}
	printf("Initialised.\n");

	// Create socket
	if ((s = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP)) == SOCKET_ERROR)
	{
		printf("socket() failed with error code : %d", WSAGetLastError());
		exit(EXIT_FAILURE);
	}

	// Setup address structure.
	memset((char*)&si_other, 0, sizeof(si_other));
	si_other.sin_family = AF_INET;
	si_other.sin_port = htons(PORT);
	inet_pton(AF_INET, (SERVER), &si_other.sin_addr.S_un.S_addr);

	while (1)
	{
		data.instruction = 0x1;
		data.volume = 0.5f;

		//send the message
		if (sendto(s, reinterpret_cast<char*>(&data), sizeof(data), 0,
			(struct sockaddr*)&si_other, slen) == SOCKET_ERROR)
		{
			printf("sendto() failed with error code : %d", WSAGetLastError());
			exit(EXIT_FAILURE);
		}

		// Receive a reply and print it
		// Clear the buffer by filling null, it might have previously received data
		memset(buf, '\0', BUFLEN);

		// Try to receive some data, this is a blocking call
		if (recvfrom(s, buf, BUFLEN, 0, (struct sockaddr*)&si_other, &slen) == SOCKET_ERROR)
		{
			printf("recvfrom() failed with error code : %d", WSAGetLastError());
			exit(EXIT_FAILURE);
		}

		DATA* fromChar = reinterpret_cast<DATA*>(buf);
		printf("Data: %u\n", fromChar->instruction);

		Sleep(500);
	}

	closesocket(s);
	WSACleanup();

	return 0;
}