
#include <iostream>

#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
int main () {
    char server_msg[256] = "You have reached the server!";

    int server_socket = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(9002);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    bind(server_socket, (sockaddr *) &server_addr, sizeof(server_addr));
    listen(server_socket, 5);

    int client_socket = accept(server_socket, nullptr, nullptr);

    char buffer[1024];
    recv(client_socket, buffer, sizeof(buffer), 0);

    std::cout << buffer << std::endl;

    send(client_socket, server_msg, sizeof(server_msg), 0);

    close(client_socket);
    close(server_socket);

    return 0;
}