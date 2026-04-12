#include <iostream>

#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

int main () {
    char client_msg[256] = "Hi, its me, client!";

    int client_socket = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in server_socket;
    server_socket.sin_family = AF_INET;
    server_socket.sin_port = htons(9002);
    inet_pton(AF_INET, "127.0.0.1", &server_socket.sin_addr);

    connect(client_socket, (sockaddr *)&server_socket, sizeof(server_socket));

    send(client_socket, client_msg, sizeof(client_msg), 0);

    char buffer[1024];
    recv(client_socket, buffer, sizeof(buffer), 0);

    std::cout << buffer << std::endl;

    close(client_socket);

    return 0;
}