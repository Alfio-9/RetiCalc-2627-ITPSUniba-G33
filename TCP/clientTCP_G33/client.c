#include "protocol.h"

int main(void){
	setvbuf(stdout, NULL, _IONBF, 0);

#if defined WIN32 || defined _WIN32
    WSADATA wsa_data;
    if(WSAStartup(MAKEWORD(2, 2), &wsa_data) != 0){
        printf("Errore in WSAStartup()\n");
        return -1;
    }
    #endif
    
    char ip[64];
    int port;
    printf("Inserisci l'IP del server (es: 127.0.0.1): ");
    scanf("%63s", ip);
    printf("Inserisci la porta del server: ");
    scanf("%d", &port);

    int c_socket = socket(PF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (c_socket < 0){
        printf("Creazione del socket fallita!\n");
        clearwinsock();
        return -1;
    }

    struct sockaddr_in sad;
    memset(&sad, 0, sizeof(sad));
    sad.sin_family = AF_INET;
    sad.sin_addr.s_addr = inet_addr(ip);
    sad.sin_port = htons((unsigned short)port);

    if (connect(c_socket, (struct sockaddr *)&sad, sizeof(sad)) < 0){
        printf("Connessione al server fallita.\n");
        closesocket(c_socket);
        clearwinsock();
        return -1;
    }

    char buffer[BUFFERSIZE];
    int bytes_rcvd = recv(c_socket, buffer, BUFFERSIZE - 1, 0);
    if (bytes_rcvd <= 0){
        printf("Errore nella ricezione del messaggio di benvenuto.\n");
        closesocket(c_socket);
        clearwinsock();
        return -1;
    }

    buffer[bytes_rcvd] = '\0';printf("%s\n", buffer);
    while(1){
        int n1, n2, n3;
        printf("Inserisci tre interi (n1 n2 n3): ");
        if (scanf("%d %d %d", &n1, &n2, &n3) != 3){
            printf("Input non valido.\n");
            break;
        }

        char msg[BUFFERSIZE];
        sprintf(msg, "%d %d %d", n1, n2, n3);
        send(c_socket, msg, (int)strlen(msg), 0);

        bytes_rcvd = recv(c_socket, buffer, BUFFERSIZE - 1, 0);
        if(bytes_rcvd <= 0){
            printf("Connessione chiusa dal server.\n");
            break;
        }
        buffer[bytes_rcvd] = '\0';

        printf("Risposta dal server: %s\n", buffer);
        if(strcmp(buffer, QUIT_MSG) == 0){
            break;
        }
    }

    closesocket(c_socket);
    clearwinsock();
    return 0;
}