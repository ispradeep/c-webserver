#include <arpa/inet.h>
#include <netinet/in.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>
#include <pthread.h>

#define PORT 8080

void *handle_client(void *args) {
  int client_fd = *(int *)args;
  free(args);

  const char *body = "Hello from multithreading";
  char header[256];

  sprintf(header,
          "HTTP/1.1 200 OK\r\n"
          "Content-Type: text/plain\r\n"
          "Content-Length: %ld\r\n"
          "\r\n",
          strlen(body));

  write(client_fd, header, strlen(header));
  write(client_fd, body, strlen(body));

  close(client_fd);
  return NULL;
}

int main() {
  int server_fd;
  struct sockaddr_in addr;

  if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
    perror("socket failed");
    exit(EXIT_FAILURE);
  }

  addr.sin_family = AF_INET;
  addr.sin_addr.s_addr = INADDR_ANY;
  addr.sin_port = htons(PORT);

  if ((bind(server_fd, (struct sockaddr *)&addr, sizeof(addr))) < 0) {
    perror("binding failed");
    exit(EXIT_FAILURE);
  }

  if ((listen(server_fd, 50)) < 0) {
    printf("listen failed on PORT: %d", PORT);
    exit(EXIT_FAILURE);
  }

  printf("Server running on http://localhost:%d\n", PORT);

  while (1) {
    socklen_t addrlen = sizeof(addr);
    int *client_fd = malloc(sizeof(int));
    *client_fd = accept(server_fd, (struct sockaddr *)&addr, &addrlen);

    if (*client_fd < 0) {
      perror("accept failed");
      free(client_fd);
      continue;
    }

    pthread_t tid;
    pthread_create(&tid,NULL,handle_client,client_fd);
    pthread_detach(tid);
  }

  return 0;
}