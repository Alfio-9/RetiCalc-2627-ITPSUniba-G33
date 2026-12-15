#include "protocol.h"

int main(void) {
    setvbuf(stdout, NULL, _IONBF, 0);
    
#if defined WIN32 || defined _WIN32
    WSADATA wsa_data;
    if (WSAStartup(MAKEWORD(2, 2), &wsa_data) != 0){
        printf("Errore in WSAStartup().\n");
        return -1;
    }
#endif

    int port;
    printf("Inserisci la porta su cui avviare il server UDP: ");
    scanf("%d", &port);

    int my_socket = socket(PF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (my_socket < 0){
        printf("Creazione del socket fallita.\n");
        clearwinsock();
        return -1;
    }

    struct sockaddr_in sad;
    memset(&sad, 0, sizeof(sad));
    sad.sin_family = AF_INET;
    sad.sin_addr.s_addr = htonl(INADDR_ANY);
    sad.sin_port = htons((unsigned short)port);

    if (bind(my_socket, (struct sockaddr *)&sad, sizeof(sad)) < 0){
        printf("bind() fallita.\n");
        closesocket(my_socket);
        clearwinsock();
        return -1;
    }

    printf("Server UDP in ascolto sulla porta %d...\n", port);

    struct sockaddr_in cad;
    socklen_t client_len;
    char buffer[BUFFERSIZE];

    while(1){
        client_len = sizeof(cad);
        int bytes_rcvd = recvfrom(my_socket, buffer, BUFFERSIZE - 1, 0, (struct sockaddr *)&cad, &client_len);
        if(bytes_rcvd <= 0){
            continue;
        }
        buffer[bytes_rcvd] = '\0';

        if(strcmp(buffer, INIT_MSG) == 0){
            struct hostent *host = gethostbyaddr((char *)&cad.sin_addr, 4, AF_INET);
            const char *client_name = (host != NULL) ? host->h_name : inet_ntoa(cad.sin_addr);

            printf("%s ricevuto dal client con nomehost: %s\n", buffer, client_name);
            sendto(my_socket, OK_MSG, (int)strlen(OK_MSG), 0, (struct sockaddr *)&cad, client_len);
        }else{
            for(int i=0; buffer[i] != '\0'; i++){
                char c = buffer[i];
                if(c=='a' || c == 'e' || c=='i' || c=='o' || c=='u'){
                    buffer[i] = (char)toupper((unsigned char)c);
                }
            }
            sendto(my_socket, buffer, (int)strlen(buffer), 0, (struct sockaddr *)&cad, client_len);
        }
    }

    closesocket(my_socket);
    clearwinsock();
    return 0;
}
