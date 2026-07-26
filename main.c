#include <stdio.h> 
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include <sys/socket.h>
#include <sys/types.h> 
#include <netinet/in.h>     // sockaddr_in, htons()
#include <arpa/inet.h>      // inet_ntoa(), inet_addr()

#define PORT 8080
int main(void) {
	int server = socket(AF_INET,SOCK_STREAM,0);
	struct sockaddr_in addr;
	memset(&addr,0,sizeof(addr));
	addr.sin_family = AF_INET; 
	addr.sin_port = htons(PORT); 
	addr.sin_addr.s_addr = INADDR_ANY; 
	if(bind(server,(struct sockaddr*)&addr, sizeof(addr)) <0 ) {
		perror("bind");
		exit(1);
	}
	listen(server,10);
	printf("Listening on port 8080...\n");

	struct sockaddr_in client; 
	socklen_t len = sizeof(client);

	int client_fd = accept(server, (struct sockaddr*)&client, &len);
	printf("Client Connected!\n");
	write(client_fd, "Hello!\n",7);
	close(client_fd);
	close(server);

	return 0;
}
