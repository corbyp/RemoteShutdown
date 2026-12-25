#include "mac.h"
#include "networking.h"

#include <errno.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/reboot.h>
#include <unistd.h>

#define HELP "Use program like this: './app -p 1337'\n"

int parse_args(int argc, char **argv) {
  if (argc < 3) {
    errno = EINVAL;
    perror("Not enough arguments");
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

void poweroff() {
  stop_server();
  printf("Powering off...\n");
  // sync();
  // setuid(0);
  // reboot(RB_POWER_OFF);
}

int main(int argc, char **argv) {
  if (parse_args(argc, argv) < 0)
    return -1;

  unsigned char actual_mac[MAC_LEN];
  if (get_mac(actual_mac) < 0)
    return -1;

  int fd;
  if ((fd = start_server(PORT)) < 0) {
    perror("Error while creating socket");
    return -1;
  }

  char buf[BUF_LEN];
  unsigned char received_mac[MAC_LEN];
  for (int i = 0; i < 10; i++) {
    memset(buf, 0, BUF_LEN); // set buf 0 s.t. it is null terminated
    if (receive_packet(buf, BUF_LEN) < 0) {
      perror("Error while receiving");
      return -1;
    }

    if (parse_mac(buf, received_mac) < 0) {
      fprintf(stderr, "Could not parse received mac: %s\n", buf);
    }

    if (compare_macs(actual_mac, received_mac)) {
      poweroff();
      break;
    }
  }

  return 0;
}
