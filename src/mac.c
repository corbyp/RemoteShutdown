#include "mac.h"

#include <stdio.h>
#include <string.h>

#include <ifaddrs.h> // interfaces
#include <net/if.h>  // interface flags (e.g. IFF_LOOPBACK)
#include <netpacket/packet.h>
#include <sys/ioctl.h>
#include <sys/socket.h> // sockets

int get_mac(unsigned char mac[MAC_LEN]) {
  struct ifaddrs *ifaddr = NULL;

  if (getifaddrs(&ifaddr) == -1)
    return -1;

  for (struct ifaddrs *ifa = ifaddr; ifa != NULL; ifa = ifa->ifa_next) {
    if (!ifa->ifa_addr)
      continue;

    if (ifa->ifa_addr->sa_family != AF_PACKET)
      continue;

    unsigned int flags = ifa->ifa_flags;
    if ((flags & IFF_LOOPBACK) || !(flags & IFF_UP) || !(flags & IFF_RUNNING))
      continue;

    struct sockaddr_ll *s = (struct sockaddr_ll *)ifa->ifa_addr;

    if (s->sll_halen < 6)
      continue;

    memcpy(mac, s->sll_addr, MAC_LEN);
    break;
  }

  freeifaddrs(ifaddr);
  return 0;
}

void print_mac(unsigned char mac[MAC_LEN]) {
  printf("%02x:%02x:%02x:%02x:%02x:%02x\n", mac[0], mac[1], mac[2], mac[3],
         mac[4], mac[5]);
}

bool compare_macs(const unsigned char mac1[MAC_LEN],
                  const unsigned char mac2[MAC_LEN]) {
  for (int i = 0; i < MAC_LEN; i++) {
    if (mac1[i] != mac2[i])
      return false;
  }

  return true;
}

int parse_mac(const char *str, unsigned char out[MAC_LEN]) {
  unsigned int b[MAC_LEN];

  if (sscanf(str, "%x:%x:%x:%x:%x:%x", &b[0], &b[1], &b[2], &b[3], &b[4],
             &b[5]) != 6)
    return -1;

  for (int i = 0; i < MAC_LEN; i++) {
    if (b[i] > 0xff)
      return -1;

    out[i] = (unsigned char)b[i];
  }

  return 0;
}
