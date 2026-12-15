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

int main(int argc, char *argv[]) {
    /* Disabilita il buffering di stdout per la console di Eclipse */
    setvbuf(stdout, NULL, _IONBF, 0);

    int port = DEFAULT_PORT;
    if (argc > 1) {
        port = atoi(argv[1]);
        if (port <= 0 || port > 65535) {
            fprintf(stderr, "Porta non valida. Uso la porta di default %d.\n", DEFAULT_PORT);
            port = DEFAULT_PORT;
        }
    }

#if defined WIN32 || defined _WIN32
    WSADATA wsa_data;
    int result = WSAStartup(MAKEWORD(2, 2), &wsa_data);
    if (result != 0) {
        errorhandler("Errore in WSAStartup()");
        return EXIT_FAILURE;
    }
#endif

    /* Creazione della socket di ascolto */
    int my_socket = socket(PF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (my_socket < 0) {
        errorhandler("Creazione della socket fallita.");
        clearwinsock();
        return EXIT_FAILURE;
    }

    /* Consente il riutilizzo rapido della porta dopo la chiusura */
    int opt = 1;
    setsockopt(my_socket, SOL_SOCKET, SO_REUSEADDR, (const char *)&opt, sizeof(opt));

    /* Configurazione dell'indirizzo del server */
    struct sockaddr_in sad;
    memset(&sad, 0, sizeof(sad));
    sad.sin_family = AF_INET;
    sad.sin_addr.s_addr = htonl(INADDR_ANY);
    sad.sin_port = htons((unsigned short)port);

    if (bind(my_socket, (struct sockaddr *)&sad, sizeof(sad)) < 0) {
        errorhandler("bind() fallita.");
        closesocket(my_socket);
        clearwinsock();
        return EXIT_FAILURE;
    }

    /* Messa in ascolto (il server resta sempre in ascolto) */
    if (listen(my_socket, QLEN) < 0) {
        errorhandler("listen() fallita.");
        closesocket(my_socket);
        clearwinsock();
        return EXIT_FAILURE;
    }

    printf("Server avviato e in ascolto sulla porta %d...\n", port);

    /* Ciclo infinito di accettazione connessioni */
    while (1) {
        struct sockaddr_in cad;
#if defined WIN32 || defined _WIN32
        int client_len = sizeof(cad);
#else
        socklen_t client_len = sizeof(cad);
#endif

        printf("\nIn attesa di una nuova connessione...\n");
        int client_socket = accept(my_socket, (struct sockaddr *)&cad, &client_len);
        if (client_socket < 0) {
            errorhandler("accept() fallita.");
            continue;
        }

        /* Passo 4: risoluzione inversa dell'IP del client con gethostbyaddr() */
        struct hostent *client_host = gethostbyaddr((const char *)&cad.sin_addr, sizeof(struct in_addr), AF_INET);
        if (client_host != NULL && client_host->h_name != NULL) {
            printf("connessione stabilita con il client: %s\n", client_host->h_name);
        } else {
            printf("connessione stabilita con il client: %s\n", inet_ntoa(cad.sin_addr));
        }

        /* Passo 5: invio al client della stringa "connessione avvenuta" */
        if (send_all(client_socket, WELCOME_MSG, strlen(WELCOME_MSG) + 1) < 0) {
            errorhandler("Errore nell'invio del messaggio di benvenuto.");
            closesocket(client_socket);
            continue;
        }

        /* Passo 7: ricezione struct (A, B), concatenazione o terminazione */
        while (1) {
            msg_struct msg;
            memset(&msg, 0, sizeof(msg));

            int status = recv_all(client_socket, &msg, sizeof(msg));
            if (status <= 0) {
                printf("Connessione chiusa dal client.\n");
                break;
            }

            /* Garanzia di terminazione delle stringhe ricevute */
            msg.a[STR_LEN - 1] = '\0';
            msg.b[STR_LEN - 1] = '\0';

            if (strcmp(msg.a, QUIT_CMD) == 0 || strcmp(msg.b, QUIT_CMD) == 0) {
                snprintf(msg.c, sizeof(msg.c), "%s", TERM_MSG);
                send_all(client_socket, &msg, sizeof(msg));
                printf("Ricevuto comando '%s': invio '%s' e chiusura connessione.\n", QUIT_CMD, TERM_MSG);
                break;
            } else {
                snprintf(msg.c, sizeof(msg.c), "%s%s", msg.a, msg.b);
                printf("Ricevute A=\"%s\", B=\"%s\" -> Invio C=\"%s\"\n", msg.a, msg.b, msg.c);
                if (send_all(client_socket, &msg, sizeof(msg)) < 0) {
                    errorhandler("Errore nell'invio della risposta al client.");
                    break;
                }
            }
        }

        closesocket(client_socket);
    }

    closesocket(my_socket);
    clearwinsock();
    return EXIT_SUCCESS;
}
