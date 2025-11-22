#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <winsock2.h>
#include <ws2tcpip.h>

#define PORT 5000
#define BUF_SIZE 1024

int main() {
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2,2), &wsaData) != 0) {
        printf("WSAStartup failed\n");
        return 1;
    }

    SOCKET server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == INVALID_SOCKET) {
        printf("Socket creation failed\n");
        WSACleanup();
        return 1;
    }

    struct sockaddr_in address;
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) == SOCKET_ERROR) {
        printf("Bind failed\n");
        closesocket(server_fd);
        WSACleanup();
        return 1;
    }

    if (listen(server_fd, 3) == SOCKET_ERROR) {
        printf("Listen failed\n");
        closesocket(server_fd);
        WSACleanup();
        return 1;
    }

    printf("Server listening on port %d\n", PORT);

    SOCKET client_fd;
    int addrlen = sizeof(address);
    char buffer[BUF_SIZE];

    while ((client_fd = accept(server_fd, (struct sockaddr *)&address, &addrlen)) != INVALID_SOCKET) {
        printf("Client connected\n");
        double num1 = 0, num2 = 0;
        char operator;
        char *ptr;

        // Read first number
        recv(client_fd, buffer, BUF_SIZE, 0);
        if (strncmp(buffer, "NUMBER:", 7) == 0)
            num1 = strtod(buffer + 7, &ptr);

        // Read second number
        recv(client_fd, buffer, BUF_SIZE, 0);
        if (strncmp(buffer, "NUMBER:", 7) == 0)
            num2 = strtod(buffer + 7, &ptr);

        // Read operator
        recv(client_fd, buffer, BUF_SIZE, 0);
        if (strncmp(buffer, "OPERATOR:", 9) == 0)
            operator = buffer[9];

        // Perform calculation
        char response[BUF_SIZE];
        if (operator == '+') sprintf(response, "RESULT:%f", num1 + num2);
        else if (operator == '-') sprintf(response, "RESULT:%f", num1 - num2);
        else if (operator == '*') sprintf(response, "RESULT:%f", num1 * num2);
        else if (operator == '/') {
            if (num2 == 0) sprintf(response, "ERROR:Division by zero");
            else sprintf(response, "RESULT:%f", num1 / num2);
        } else {
            sprintf(response, "ERROR:Invalid operator");
        }

        send(client_fd, response, strlen(response), 0);
        closesocket(client_fd);
    }

    closesocket(server_fd);
    WSACleanup();
    return 0;
}
