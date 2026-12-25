#include "networking.h"

#include <arpa/inet.h> // structs
#include <unistd.h>    // close

int fd;

int start_server(int port) {
  // starting udp server listening on given port
  struct sockaddr_in addr;

  if ((fd = socket(AF_INET, SOCK_DGRAM, 0)) < 0)
    // AF_INET = IPV4
    // SOCK_DGRAM = UDP
    return -1;

  addr.sin_family = AF_INET;
  addr.sin_addr.s_addr = htonl(INADDR_ANY);
  addr.sin_port = htons(port);

  if (bind(fd, (struct sockaddr *)&addr, sizeof(addr)) < 0)
    return -1;

  return fd;
}

int receive_packet(char *buf, int buf_len) {
  if (recv(fd, buf, buf_len - 1, 0) < 0)
    return -1;

  return 0;
}

void stop_server(void) { close(fd); }
