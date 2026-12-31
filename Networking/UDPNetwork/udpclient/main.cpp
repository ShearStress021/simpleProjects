#include <iostream>
#include <ws2tcpip.h>
#include <string>



int main(int argc, char* argv[]){
	WSADATA data{};
	WORD version = MAKEWORD(2,2);
	int wsOk = WSAStartup(version, &data);
	if(wsOk != 0){
		std::cout << "Socket not connect!!!\n";
		return -1;
	}
	sockaddr_in server{};
	server.sin_family = AF_INET;
	server.sin_port = htons(54000);
	inet_pton(AF_INET,"127.0.0.1",&server.sin_addr);

	// create socket
	SOCKET out = socket(AF_INET, SOCK_DGRAM,0);

	std::string s{argv[1]} ;

	int sendOk = sendto(out, s.c_str(),s.size()+ 1, 0, (sockaddr*)&server,sizeof(server));
	if(sendOk == SOCKET_ERROR){
		std::cout << "socket connection to server wasn't created" << WSAGetLastError() << '\n';
		return -1;
	}


	//close socket
	closesocket(out);


	// shutdown
	WSACleanup();

}

