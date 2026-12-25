#pragma once

#include <stdbool.h>

#define MAC_LEN 6

int get_mac(unsigned char mac[MAC_LEN]);
void print_mac(unsigned char mac[MAC_LEN]);
bool compare_macs(const unsigned char mac1[MAC_LEN],
                  const unsigned char mac2[MAC_LEN]);
int parse_mac(const char *str, unsigned char out[MAC_LEN]);
