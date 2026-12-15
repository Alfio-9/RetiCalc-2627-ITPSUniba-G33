#ifndef PROTOCOL_H_
#define PROTOCOL_H_

#include <stddef.h>

#define DEFAULT_PORT 5193
#define QLEN 5

#define STR_LEN 256
#define RES_LEN 512

#define WELCOME_MSG "connessione avvenuta"
#define QUIT_CMD "quit"
#define TERM_MSG "TERMINE PROCESSO CLIENT"

/* Struttura scambiata tra client e server */
typedef struct {
    char a[STR_LEN];
    char b[STR_LEN];
    char c[RES_LEN];
} msg_struct;

#endif /* PROTOCOL_H_ */
