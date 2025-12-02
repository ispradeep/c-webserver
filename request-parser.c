#include "request_parser.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

// After reading client_fd into buffer we get like this.

// GET / HTTP/1.1
// Host: localhost:8080
// Connection: keep-alive
// sec-ch-ua: "Chromium";v="142", "Brave";v="142", "Not_A Brand";v="99"
// sec-ch-ua-mobile: ?0
// sec-ch-ua-platform: "Linux"
// Upgrade-Insecure-Requests: 1
// User-Agent: Mozilla/5.0 (X11; Linux x86_64) AppleWebKit/537.36 (KHTML, like Gecko) Chrome/142.0.0.0 Safari/537.36
// Accept: text/html,application/xhtml+xml,application/xml;q=0.9,image/avif,image/webp,image/apng,*/*;q=0.8
// Sec-GPC: 1
// Accept-Language: en-US,en;q=0.6
// Sec-Fetch-Site: none
// Sec-Fetch-Mode: navigate
// Sec-Fetch-User: ?1
// Sec-Fetch-Dest: document
// Accept-Encoding: gzip, deflate, br, zstd
// Cookie: g_state={"i_l":0,"i_ll":1763698477412}; refreshToken=eyJhbGciOiJIUzI1NiIsInR5cCI6IkpXVCJ9.eyJpZCI6MSwiZW1haWwiOiJwcmFkZWVwa3VtYXJiZ3M2MjAxOUBnbWFpbC5jb20iLCJpYXQiOjE3NjM2OTg0ODIsImV4cCI6MTc2NDk5NDQ4Mn0.gmHhnyFHAKu8N9MYTgw4qpR-yHO1kIZPoEr7wD9G4Io


HttpRequest request_parser(int client_fd) {
  HttpRequest request;

  char buffer[4096];
  int bytes_read = read(client_fd, buffer, sizeof(buffer));

  printf("%s", buffer);

  buffer[bytes_read] = '\0';

  sscanf(buffer, "%7s %255s", request.method, request.path);

  char *header_head = strstr(buffer, "\r\n\r\n");
  if (!header_head)
    return request;

  int header_len = header_head - buffer;
  strncpy(request.headers, buffer, header_len);

  char *cl = strcasestr(request.headers, "Content-Length:");
  if (cl) {
    request.content_length = atoi(cl + 15);
  }

  return request;
}