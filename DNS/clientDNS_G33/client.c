#if defined WIN32 || defined _WIN32
#include <winsock.h>
#else
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <unistd.h>
#define closesocket close
#endif

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "protocol.h"

void clearwinsock(void) {
#if defined WIN32 || defined _WIN32
    WSACleanup();
#endif
}

void errorhandler(const char *errorMessage) {
    fprintf(stderr, "%s\n", errorMessage);
}

/* Legge una riga da stdin e rimuove eventuali '\r' o '\n' finali */
int read_line(char *buf, size_t size) {
    if (fgets(buf, (int)size, stdin) == NULL) {
        return 0;
    }
    size_t len = strlen(buf);
    while (len > 0 && (buf[len - 1] == '\n' || buf[len - 1] == '\r')) {
        buf[len - 1] = '\0';
        len--;
    }
    return 1;
}

/* Invia esattamente len byte sul socket */
int send_all(int sock, const void *buf, size_t len) {
    const char *ptr = (const char *)buf;
    size_t total_sent = 0;

    while (total_sent < len) {
        int n = send(sock, ptr + total_sent, (int)(len - total_sent), 0);
        if (n <= 0) {
            return -1;
        }
        total_sent += (size_t)n;
    }
    return 0;
}

/* Riceve esattamente len byte dal socket */
int recv_all(int sock, void *buf, size_t len) {
    char *ptr = (char *)buf;
    size_t total_recv = 0;

    while (total_recv < len) {
        int n = recv(sock, ptr + total_recv, (int)(len - total_recv), 0);
        if (n <= 0) {
            return n; /* 0 = connessione chiusa, -1 = errore */
        }
        total_recv += (size_t)n;
    }
    return 1;
}

/* Riceve una stringa terminata da '\0' dal socket */
int recv_cstring(int sock, char *buf, size_t max_len) {
    size_t i = 0;
    while (i < max_len - 1) {
        char ch;
        int n = recv(sock, &ch, 1, 0);
        if (n <= 0) {
            buf[i] = '\0';
            return n;
        }
        buf[i++] = ch;
        if (ch == '\0') {
            return 1;
        }
    }
    buf[max_len - 1] = '\0';
    return 1;
}

int main(void) {
    /* Disabilita il buffering di stdout per la console di Eclipse */
    setvbuf(stdout, NULL, _IONBF, 0);

#if defined WIN32 || defined _WIN32
    WSADATA wsa_data;
    int result = WSAStartup(MAKEWORD(2, 2), &wsa_data);
    if (result != 0) {
        errorhandler("Errore in WSAStartup()");
        return EXIT_FAILURE;
    }
#endif

    /* Passo 2: lettura da tastiera del nome dell'host e del numero di porta */
    char hostname[STR_LEN];
    char port_str[32];
    int port = 0;

    printf("Inserisci il nome dell'host del server (es. localhost): ");
    if (!read_line(hostname, sizeof(hostname)) || hostname[0] == '\0') {
        errorhandler("Nome host non valido.");
        clearwinsock();
        return EXIT_FAILURE;
    }

    printf("Inserisci il numero di porta del server (es. %d): ", DEFAULT_PORT);
    if (!read_line(port_str, sizeof(port_str))) {
        errorhandler("Lettura porta fallita.");
        clearwinsock();
        return EXIT_FAILURE;
    }
    port = atoi(port_str);
    if (port <= 0 || port > 65535) {
        errorhandler("Numero di porta non valido.");
        clearwinsock();
        return EXIT_FAILURE;
    }

    /* Risoluzione del nome host tramite gethostbyname() */
    struct hostent *host = gethostbyname(hostname);
    if (host == NULL) {
        errorhandler("gethostbyname() fallita: impossibile risolvere l'host.");
        clearwinsock();
        return EXIT_FAILURE;
    }
    struct in_addr *ina = (struct in_addr *)host->h_addr_list[0];

    /* Creazione della socket */
    int c_socket = socket(PF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (c_socket < 0) {
        errorhandler("Creazione della socket fallita.");
        clearwinsock();
        return EXIT_FAILURE;
    }

    /* Passo 3: richiesta di connessione al server */
    struct sockaddr_in sad;
    memset(&sad, 0, sizeof(sad));
    sad.sin_family = AF_INET;
    sad.sin_addr.s_addr = ina->s_addr;
    sad.sin_port = htons((unsigned short)port);

    if (connect(c_socket, (struct sockaddr *)&sad, sizeof(sad)) < 0) {
        errorhandler("Connessione al server fallita.");
        closesocket(c_socket);
        clearwinsock();
        return EXIT_FAILURE;
    }

    /* Passo 5: ricezione della stringa "connessione avvenuta" */
    char welcome_buf[STR_LEN];
    if (recv_cstring(c_socket, welcome_buf, sizeof(welcome_buf)) <= 0) {
        errorhandler("Errore nella ricezione del messaggio di benvenuto.");
        closesocket(c_socket);
        clearwinsock();
        return EXIT_FAILURE;
    }
    printf("Server: %s\n", welcome_buf);

    /* Passi 6 e 8: invio struct (A, B) e ricezione risposta C finché non termina */
    while (1) {
        msg_struct msg;
        memset(&msg, 0, sizeof(msg));

        printf("\nInserisci stringa A (o 'quit' per terminare): ");
        if (!read_line(msg.a, sizeof(msg.a))) {
            break;
        }

        printf("Inserisci stringa B (o 'quit' per terminare): ");
        if (!read_line(msg.b, sizeof(msg.b))) {
            break;
        }

        if (send_all(c_socket, &msg, sizeof(msg)) < 0) {
            errorhandler("Errore nell'invio della struct al server.");
            break;
        }

        if (recv_all(c_socket, &msg, sizeof(msg)) <= 0) {
            errorhandler("Errore nella ricezione della risposta dal server.");
            break;
        }

        msg.c[RES_LEN - 1] = '\0';
        printf("Risposta dal server: %s\n", msg.c);

        if (strcmp(msg.c, TERM_MSG) == 0) {
            break;
        }
    }

    closesocket(c_socket);
    clearwinsock();
    return EXIT_SUCCESS;
}
