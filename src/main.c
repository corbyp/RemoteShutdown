#include <endian.h>
#include <errno.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/reboot.h>

#include <sys/ioctl.h>
#include <arpa/inet.h>  // structs
#include <ifaddrs.h>    // interfaces
#include <net/if.h>     // interface flags (e.g. IFF_LOOPBACK)
#include <sys/socket.h> // sockets
#include <unistd.h>     // close

#define HELP "Use program like this: './app -p 1337'\n"
#define BUF_LEN 10
#define PORT 1337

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

int start_server(int port) {
  // starting udp server listening on given port
  int fd;
  int n;
  struct sockaddr_in addr;

  if ((fd = socket(AF_INET, SOCK_DGRAM, 0)) < 0) {
    // AF_INET = IPV4
    // SOCK_DGRAM = UDP
    perror("Error while creating socket");
    return -1;
  }

  addr.sin_family = AF_INET;
  addr.sin_addr.s_addr = htonl(INADDR_ANY);
  addr.sin_port = htons(port);

  if (bind(fd, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
    perror("Error while binding");
    return -1;
  }

  return fd;
}

int receive_packet(int fd, char *buf, int buf_len) {
  int n;

  if ((n = recv(fd, buf, buf_len - 1, 0)) < 0) {
    perror("Error while receiving");
    return -1;
  }

  printf("%d< %s\n", n, buf);

  return 0;
}

void poweroff() {
  sync();
  setuid(0);
  reboot(RB_POWER_OFF);
}

int get_iface(char *buf) {
  struct ifaddrs *ifaddr = NULL;
  if (getifaddrs(&ifaddr) == -1) {
    perror("getifaddrs");
    return -1;
  }

  memset(buf, 0, INET_ADDRSTRLEN);

  for (struct ifaddrs *ifa = ifaddr; ifa != NULL; ifa = ifa->ifa_next) {
    if (!ifa->ifa_addr)
      continue;

    int ip_prot = ifa->ifa_addr->sa_family;
    if (ip_prot != AF_INET)
      continue;

    unsigned int flags = ifa->ifa_flags;
    if ((flags & IFF_LOOPBACK) || !(flags & IFF_UP) || !(flags & IFF_RUNNING)) {
      continue;
    }

    strcpy(buf, ifa->ifa_name);
    break;
  }

  freeifaddrs(ifaddr);
  return 0;
}

int get_mac(int fd, const char *iface, char mac[14]) {
  struct ifreq ifr;

  strncpy(ifr.ifr_ifrn.ifrn_name, iface, strlen(iface));
  ifr.ifr_ifrn.ifrn_name[strlen(iface) - 1] = '\0';

  if (ioctl(fd, SIOCGIFHWADDR, &ifr) < 0) {
    errno = -EIO;
    return -1;
  }

  strcpy(mac, ifr.ifr_ifru.ifru_hwaddr.sa_data);
  return 0;
}

int main(int argc, char **argv) {
  // if (parse_args(argc, argv) < 0) {
  //   return -1;
  // }

  // int fd;
  // if ((fd = start_server(PORT)) < 0) {
  //   return -1;
  // }

  // char buf[BUF_LEN];

  // for (int i = 0; i < 10; i++) {
  //   memset(buf, 0, BUF_LEN); // set buf 0 s.t. it is null terminated
  //   if (receive_packet(fd, buf, BUF_LEN) < 0) {
  //     return -1;
  //   }
  // }

  // close(fd);
  char iface[INET_ADDRSTRLEN];
  get_iface(iface);

  printf("%s\n", iface);

  return 0;
}
