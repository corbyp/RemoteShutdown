#pragma once

#define PORT 1337
#define BUF_LEN 19

int start_server(int port);
int receive_packet(char *buf, int buf_len);
void stop_server(void);
