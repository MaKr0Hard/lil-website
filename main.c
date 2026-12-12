#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>

int send_better_response (int client, int code, char* content_type, char* body) {
	char handshake[35];
        snprintf(handshake, sizeof(handshake), "HTTP/1.1 %d OK \r\n", code);

	char content_type_send[1024];
	snprintf(content_type_send, sizeof(content_type_send), "Content-Type: %s\r\n", content_type);

	long length = strlen(body);
	char content_length [48];
	snprintf(content_length, sizeof(content_length), "Content-Length: %d\r\n", length);

	long sizeof_crap = sizeof(handshake) + sizeof(content_type_send) + sizeof(content_length) + strlen("Connexion: close\r\n\r\n") + strlen(body);
	char* response = (char *)malloc(sizeof(handshake) + sizeof(content_type_send) + sizeof(content_length) + strlen("Connexion: close\r\n\r\n") + strlen(body));
	if (response == NULL) {
		free(response);
		return 1;
	}
	snprintf(response, sizeof_crap, "%s%s%s%s%s", handshake, content_type_send, content_length, "Connexion: close\r\n\r\n", body);

	send(client, response, strlen(response), 0);
	free(response);
	return 0;
}

int main (void) {
	int server = socket (AF_INET, SOCK_STREAM, 0);
	struct sockaddr_in addr = {
		.sin_family = AF_INET,
		.sin_port = htons(6767),
		.sin_addr.s_addr = htonl(INADDR_ANY)
	};

	bind(server, (struct sockaddr *)&addr, sizeof(addr));
	while (1) {
		listen(server, 5);

		int client = accept( server, NULL, NULL);
		char request[4096];
		recv(client, request, sizeof(request), 0);

		/*const char response[] = 
			"HTTP/1.1 200 OK\r\n"
			"Content-Type: text/html\r\n"
			"Content-Length: 12\r\n"
			"Connexion: close\r\n\r\n"
			"Hello, world";
		send(client, response, sizeof(response) - 1, 0);

		close(client);*/
		char content[] = 
			"<html>"
			"<head></head>"
			"<body>"
			"Hello"
			"<button> Click <b> ME ! </b> </button>"
			"</body>"
			"</html>";
		send_better_response(client, 200, "text/html", content);
	}
	close(server);
}
