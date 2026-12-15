#ifndef PROTOCOL_H_
#define PROTOCOL_H_

#if defined WIN32 || defined _WIN32
#include <winsock2.h>
typedef int socklen_t;
static void clearwinsock(void) {
    WSACleanup();
}
#else
#define closesocket close
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <unistd.h>
static void clearwinsock(void) {}
#endif

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define BUFFERSIZE 512
#define INIT_MSG "HELLO"
#define OK_MSG "OK"

#endif
