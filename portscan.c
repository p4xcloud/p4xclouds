#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/time.h>

int main(int argc, char *argv[]) {
    if (argc != 4) {
        printf("Uso: %s <IP_ALVO> <PORTA_INICIAL> <PORTA_FINAL>\n", argv[0]);
        printf("Exemplo: %s 127.0.0.1 1 1024\n", argv[0]);
        return 1;
    }

    char *ip = argv[1];
    int porta_ini = atoi(argv[2]);
    int porta_fim = atoi(argv[3]);

    struct sockaddr_in alvo;
    alvo.sin_family = AF_INET;

    if (inet_pton(AF_INET, ip, &alvo.sin_addr) <= 0) {
        perror("IP invalido");
        return 1;
    }

    // Timeout de 1 segundo para nao travar em portas filtradas
    struct timeval timeout;
    timeout.tv_sec = 1;
    timeout.tv_usec = 0;

    printf("[*] Iniciando varredura TCP em %s (portas %d-%d)...\n\n", ip, porta_ini, porta_fim);

    for (int porta = porta_ini; porta <= porta_fim; porta++) {
        int sock = socket(AF_INET, SOCK_STREAM, 0);
        if (sock < 0) {
            perror("Erro ao criar socket");
            return 1;
        }

        setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout));
        setsockopt(sock, SOL_SOCKET, SO_SNDTIMEO, &timeout, sizeof(timeout));

        alvo.sin_port = htons(porta);

        if (connect(sock, (struct sockaddr *)&alvo, sizeof(alvo)) == 0) {
            printf("[+] Porta %d/tcp ABERTA\n", porta);
        }

        close(sock);
    }

    printf("\n[*] Varredura concluida.\n");
    return 0;
}
