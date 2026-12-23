#include <netinet/in.h>
#include <stdio.h>
#include <errno.h>
#include <stdlib.h>
#include <string.h>

#include <arpa/inet.h>
#include <sys/socket.h>

#define HELP "Use program like this: './app -p 1337'\n"

int parse_args(int argc, char** argv) {
  if (argc < 3) {
    errno = EINVAL;
    return 0;
  }

  for (int i = 1; i < argc; i++) {
    if (strcmp(argv[i], "-h") == 0 || strcmp(argv[i], "--help") == 0) {
      printf(HELP);
      exit(0);
    }
  }

  return 0;
}

int start_server() {
  int fd;
  int n;
  char buf[100];
  struct sockaddr_in addr;

  if ((fd = socket(AF_INET, SOCK_DGRAM, 0)) < 0) {
    perror("Error while creating socket");
    return -1;
  }

  addr.sin_family = AF_INET;
  addr.sin_addr.s_addr = htonl(INADDR_ANY);
  addr.sin_port = htons(1337);

  if (bind(fd, (struct sockaddr *) &addr, sizeof(addr)) < 0) {
    perror("Error while binding");
    return -1;
  }

  n = recvfrom(fd, buf, sizeof(buf) - 1, 0, NULL, 0);

  printf("Received %s\n", buf);
  
  return 0;
}

int main(int argc, char** argv) {
  if (parse_args(argc, argv) < 0) {
    perror("Error occured while parsing arguments");
    return 0;
  }
  start_server();
  return 0;
}
