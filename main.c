#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <makr0hard/makr0hard-web.h>
#include <makr0hard/files.h>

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
		printf("Recieved request : %s\n", request);
		RequestInfo info = examinate_request(request);
		if ((strcmp(info.path, "/") == 0)) {
			char content[] =
				"<html>"
					"<head>"
						"<style>"
							"#title {font-size: 3em;}"
							"body {background-color: #fce7a9}"
						"</style>"
					"</head>"
				"<body>"
				"<header>"
				"<p id=\"title\"><a href=\"/\">MaKr0Hard</a></p>"
				"<p>Do stuff</p>"
				"</header>"
				"<footer><a href=\"about\">About</a></footer>"
				"</body>"
				"</html>";
			send_better_response(client, 200, "text/html", content, "OK");
		} else if ((strcmp(info.path, "/about") == 0)) {
			char content[] =
				"<html>"
				"<head>"
					"<style>"
						"#title {font-size: 3em;}"
						"body {background-color: #fce7a9}"
					"</style>"
				"</head>"
				"<body>"
				"<header><a href=\"/\">Home</a></header>"
				"Hi, I'm MaKr0Hard"
				"</body>"
				"</html>";
			send_better_response(client, 200, "text/html", content, "OK");
		} else if (strcmp(info.path, "/flashbang.html") == 0) {
			char* content = file_contents("flashbang.html");
			send_better_response(client, 200, "text/html", content, "OK");
			free(content);
		} else if (strcmp(info.path, "/styles/flashbang.css") == 0) {
			char* content = file_contents("/styles/flashbang.css");
			send_better_response(client, 200, "text/css", content, "OK");
			free(content);
		} else {
			send_better_response(client, 404, "text/plain", "404 - Not found", "Not Found");
		}
	}
	close(server);
}
