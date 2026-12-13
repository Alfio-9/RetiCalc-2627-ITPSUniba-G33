#include "protocol.h"

int main(void) {
    setvbuf(stdout, NULL, _IONBF, 0);

#if defined WIN32 || defined _WIN32
    WSADATA wsa_data;
    if (WSAStartup(MAKEWORD(2, 2), &wsa_data) != 0) {
        printf("Errore in WSAStartup().\n");
        return -1;
    }
#endif

    char hostname[256];
    int port;
    printf("Inserisci il nome dell'host del server (es. localhost): ");
    scanf("%255s", hostname);
    printf("Inserisci la porta del server: ");
    scanf("%d", &port);

    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);

    struct hostent *host = gethostbyname(hostname);
    if (host == NULL) {
        printf("Errore DNS: host '%s' non trovato.\n", hostname);
        clearwinsock();
        return -1;
    }
    struct in_addr *ina = (struct in_addr *)host->h_addr_list[0];

    int c_socket = socket(PF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (c_socket < 0) {
        printf("Creazione del socket fallita.\n");
        clearwinsock();
        return -1;
    }

    struct sockaddr_in sad;
    memset(&sad, 0, sizeof(sad));
    sad.sin_family = AF_INET;
    sad.sin_addr = *ina;
    sad.sin_port = htons((unsigned short)port);

    sendto(c_socket, INIT_MSG, (int)strlen(INIT_MSG), 0, (struct sockaddr *)&sad, sizeof(sad));

    char buffer[BUFFERSIZE];
    struct sockaddr_in from_addr;
    socklen_t from_len = sizeof(from_addr);
    int bytes_rcvd = recvfrom(c_socket, buffer, BUFFERSIZE - 1, 0, (struct sockaddr *)&from_addr, &from_len);
    if (bytes_rcvd <= 0) {
        printf("Errore nella ricezione della risposta.\n");
        closesocket(c_socket);
        clearwinsock();
        return -1;
    }
    buffer[bytes_rcvd] = '\0';
    printf("%s\n", buffer);

    char input[BUFFERSIZE];
    while (1) {
        printf("Inserisci una stringa alfanumerica (Invio a vuoto per uscire): ");
        if (fgets(input, BUFFERSIZE, stdin) == NULL) {
            break;
        }

        input[strcspn(input, "\r\n")] = '\0';

        if (strlen(input) == 0) {
            break;
        }

        sendto(c_socket, input, (int)strlen(input), 0, (struct sockaddr *)&sad, sizeof(sad));

        from_len = sizeof(from_addr);
        bytes_rcvd = recvfrom(c_socket, buffer, BUFFERSIZE - 1, 0, (struct sockaddr *)&from_addr, &from_len);
        if (bytes_rcvd <= 0) {
            printf("Errore nella ricezione della risposta.\n");
            break;
        }
        buffer[bytes_rcvd] = '\0';

        printf("Vocali maiuscole ricevute: ");
        for (int i = 0; buffer[i] != '\0'; i++) {
            char c = buffer[i];
            if (c == 'A' || c == 'E' || c == 'I' || c == 'O' || c == 'U') {
                printf("%c ", c);
            }
        }
        printf("\n");
    }

    closesocket(c_socket);
    clearwinsock();
    return 0;
}
