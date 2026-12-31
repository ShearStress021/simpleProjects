#include <iostream>
#include <winsock2.h>
#include <ws2tcpip.h>

#pragma comment(lib, "ws2_32.lib")


int main(){

	// start up winsok
	WSADATA data{};
	WORD version = MAKEWORD(2,2);
	int wsOk = WSAStartup(version, &data);
	if(wsOk != 0){
		std::cout << "Socket not connect!!!\n";
		return -1;

	}

	// bind 	socket to ip
	SOCKET in = socket(AF_INET,SOCK_DGRAM,0);
	sockaddr_in serverHint{};
	serverHint.sin_addr.S_un.S_addr = ADDR_ANY;
	serverHint.sin_family = AF_INET;
	serverHint.sin_port = htons(54000);


	if(bind(in, (sockaddr *)&serverHint,sizeof(serverHint)) == SOCKET_ERROR){
		std::cout << "Couldn't bind the socket!!!!\n" ;
		return -1;
		
	}

	sockaddr_in client{};
	int clientLen = sizeof(client);
	ZeroMemory(&client,sizeof(client));

	char buf[1024];

	// enter a loop
	while(true){
		// wait for message
		ZeroMemory(buf, 1024);
		int bytesIn = recvfrom(in, buf,1024,0,(sockaddr*)&client,&clientLen);
		if(bytesIn == SOCKET_ERROR){
			std::cout << "Error receiving from client " << WSAGetLastError() << '\n';
			continue;
		}

		// display message
		char clientIp[256];
		ZeroMemory(clientIp, 256);
		inet_ntop(AF_INET,&client.sin_addr,clientIp,256);
		std::cout << "messege recieved " << clientIp << " : " << buf << '\n';

	}
	// close socket
	closesocket(in);
	// shutdown socket
	WSACleanup();
	std::cout << "Hello, World\n";
	return 0;
}
