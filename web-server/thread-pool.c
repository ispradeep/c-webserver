#include "../C-Thread-Pool/thpool.h"
#include "../request_parser.h"
#include <arpa/inet.h>
#include <netinet/in.h>
#include <pthread.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define PORT 8080
#define THREAD_POOL_SIZE 8

void handle_client(void *arg) {

  int client_fd = (int)(uintptr_t)arg;
  HttpRequest req = request_parser(client_fd);

  //   printf("Method: %s\n", req.method);
  //   printf("Path: %s\n", req.path);

  if (strcmp(req.path, "/") == 0) {
    const char *body = "Hello from C web server!";

    char header[256];
    sprintf(header,
            "HTTP/1.1 200 OK\r\n"
            "Content-Type: text/plain\r\n"
            "Content-Length: %ld\r\n"
            "\r\n",
            strlen(body));

    write(client_fd, header, strlen(header));
    write(client_fd, body, strlen(body));
  }

  close(client_fd);
}

int main() {

  // thread pool
  printf("created thread pool with %d number of threads\n", THREAD_POOL_SIZE);
  threadpool thpool = thpool_init(THREAD_POOL_SIZE);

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
    int client_fd = accept(server_fd, (struct sockaddr *)&addr, &addrlen);

    if (client_fd < 0) {
      perror("accept failed");
      continue;
    }

    thpool_add_work(thpool, handle_client, (void *)(uintptr_t)client_fd);
  }

  return 0;
}