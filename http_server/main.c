#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>
#include "../general.h"

typedef struct {
	char method[16];
	char path[256];
	char version[16];
} message_packet;

typedef struct {
	char method[16];
	char path[256];
	char version[16];
} HttpRequest;

typedef struct {
	char method[16];
	char path[256];
} client_addr;

void handle_client(int client_socket);

int start_server(int port) {
	struct sockaddr_in addr;
	socklen_t addrlen = sizeof(addr);
	int new_socket;

	int serv_sock = socket(AF_INET, SOCK_STREAM, 0);

	// if socket allocation fails, return error and exit
	if (serv_sock < 0) {
		perror("Socket allocation failed");
		exit(EXIT_FAILURE);
	}

	// set socket options
	int opt = 1;
	if (setsockopt(serv_sock, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) <
		0) {
		perror("Set socket opt error");
		exit(EXIT_FAILURE);
	}

	// set socket addr struct
	memset(&addr, 0, sizeof(addr));	 // zero the memory within the struct first
	addr.sin_family = AF_INET;
	addr.sin_port = htons(port);
	addr.sin_addr.s_addr = htonl(INADDR_ANY);

	// bind socket to port
	if (bind(serv_sock, (struct sockaddr*)&addr, sizeof(addr)) < 0) {
		perror("Bind socket error");
		exit(EXIT_FAILURE);
	}
	if (listen(serv_sock, 3) < 0) {
		perror("Listen error");
		exit(EXIT_FAILURE);
	}

	while (1) {
		struct sockaddr_in client_addr;
		socklen_t client_len = sizeof(client_addr);

		new_socket =
			accept(serv_sock, (struct sockaddr*)&client_addr, &client_len);
		if (new_socket < 0) {
			perror("Accept error");
			continue;
		}

		handle_client(new_socket);
	}

	close(serv_sock);
	return 0;
}

/*
   next, write logic to handle multiple clients connecting to the server
*/
void handle_client(int client_socket) {
	// read the contents from the socket into the buffer, subtracting 1 for the null terminator
	char buffer[1024] = {0};
	ssize_t contents = read(client_socket, buffer, sizeof(buffer) - 1);
	if (contents <= 0) {
		close(client_socket);
		exit(EXIT_FAILURE);
	}
	buffer[contents] = '\0';

	// parse buffer into req.method and req.path
	HttpRequest req = {0};
	if (sscanf(buffer, "%15s %255s %15s", req.method, req.path, req.version) ==
		3) {
		;
	}

	// build the packet struct to send back to the server
	const char* body =
		"Hello, world!\n"
		"Possible?";
	char response[1024];
	int response_len = snprintf(response, sizeof(response),
								"HTTP/1.1 200 OK\r\n"
								"Content-Type: text/plain\r\n"
								"Content-Length: %zu\r\n"
								"Connection: close\r\n"
								"\r\n"
								"%s",
								strlen(body), body);

	send(client_socket, response, response_len, 0);
	close(client_socket);
}

int main() {
	start_server(8080);
	return 0;
}
