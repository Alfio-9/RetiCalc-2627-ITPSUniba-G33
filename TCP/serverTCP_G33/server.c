#include "protocol.h"
int main(void){
	setvbuf(stdout, NULL, _IONBF, 0);

#if defined WIN32 || defined _WIN32
WSADATA wsa_data;
if (WSAStartup(MAKEWORD(2, 2), &wsa_data) != 0){
    printf("Errore in WSAStartup()\n");
    return -1;
}
#endif

int port;
printf("Inserisci la porta su cui avviare il server: ");
scanf("%d", &port);
int my_socket = socket(PF_INET, SOCK_STREAM, IPPROTO_TCP);
if(my_socket < 0){
    printf("Creazione del socket fallita.\n");
    clearwinsock();
    return -1;
}

struct sockaddr_in sad;
memset(&sad, 0, sizeof(sad));
sad.sin_family = AF_INET;
sad.sin_addr.s_addr = htonl(INADDR_ANY);
sad.sin_port = htons((unsigned short)port);

if(bind(my_socket, (struct sockaddr *)&sad, sizeof(sad)) < 0){
    printf("bind() fallita.\n");
    closesocket(my_socket);
    clearwinsock();
    return -1;
}
if(listen(my_socket, QLEN) < 0){
    printf("listen() fallita.\n");
    closesocket(my_socket);
    clearwinsock();
    return -1;
}
    printf("Server in ascolto sulla porta %d...\n", port);
    struct sockaddr_in cad;
    socklen_t client_len;
    while(1){
        client_len = sizeof(cad);
        int client_socket = accept(my_socket, (struct sockaddr *)&cad, &client_len);
        if (client_socket < 0){
            printf("accept() fallita.\n");
            continue;
        }else{
            printf("Connesso con il client il cui nome IP: %s\n", inet_ntoa(cad.sin_addr));
            send(client_socket, CONN_MSG, (int)strlen(CONN_MSG), 0);
            char buffer[BUFFERSIZE];
            while(1){
                int bytes_rcvd = recv(client_socket, buffer, BUFFERSIZE - 1, 0);
                if (bytes_rcvd <= 0 ){
                    break;
                }
                buffer[bytes_rcvd] = '\0';
                int n1, n2, n3;
                if(sscanf(buffer, "%d %d %d", &n1, &n2, &n3) == 3){
                    int res = n1 + n2 - n3;
                    printf("La somma di %d+%d-%d = %d\n", n1, n2, n3, res);
                if(res == 100){
                    send(client_socket, QUIT_MSG, (int)strlen(QUIT_MSG), 0);
                    break;
                }else{
                    char reply[BUFFERSIZE];
                    sprintf(reply, "%d", res);
                    send(client_socket, reply, (int)strlen(reply), 0);
                }
            }
        }
            closesocket(client_socket);
    }
}
    closesocket(my_socket);
    clearwinsock();
    return 0;
}