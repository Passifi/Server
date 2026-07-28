#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include <arpa/inet.h>  // inet_ntoa(), inet_addr()
#include <netinet/in.h> // sockaddr_in, htons()
#include <sys/socket.h>
#include <sys/types.h>

#define PORT 8080

int initializeServer() {
  int server = socket(AF_INET, SOCK_STREAM, 0);
  struct sockaddr_in addr;
  memset(&addr, 0, sizeof(addr));
  addr.sin_family = AF_INET;
  addr.sin_port = htons(PORT);
  addr.sin_addr.s_addr = INADDR_ANY;
  if (bind(server, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
    perror("bind");
    exit(1);
  }
  return server;
}

void writeHTTPResponse(int client_fd) {
  const char *header = "HTTP/1.1 200 OK";
  write(client_fd, header, strlen(header));
}

int main(void) {
  int server = initializeServer();
  listen(server, 10);
  printf("Listening on port 8080...\n");
  int serverRunning =1;
  while(serverRunning) {
  struct sockaddr_in client;
  socklen_t len = sizeof(client);

  int client_fd = accept(server, (struct sockaddr *)&client, &len);
  printf("Client Connected!\n");
  writeHTTPResponse(client_fd);
  close(client_fd);
  }

  close(server);
  return 0;
}
