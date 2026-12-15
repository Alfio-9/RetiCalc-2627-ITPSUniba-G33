#ifndef PROTOCOL_H
#define PROTOCOL_H

#if defined WIN32 || defined _WIN32
#include <winsock2.h>
typedef int socklen_t;
static void clearwinsock(void){
    WSACleanup();
}
#else
#define closesocket close
#include <sys/socket.h> // Socket su Linux/Mac
#include <arpa/inet.h> 
#include <netdb.h> // DNS su Linux/Mac
#include <unistd.h>
static void clearwinsock(void){}
#endif

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h> // toupper() --> trasforma vocali in maiuscolo

#define BUFFERSIZE 512
#define INIT_MSG "HELLO"
#define OK_MSG "OK"

#endif