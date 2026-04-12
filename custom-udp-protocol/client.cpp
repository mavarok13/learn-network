#include <iostream>
#include <cstring>

#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#include "packet.h"

int main () {
    char client_msg[128] = "It's client custom UDP message!";

    int client_socket = socket(AF_INET, SOCK_DGRAM, 0);

    sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(9292);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    sendto( client_socket,
            client_msg,
            sizeof(client_msg),
            0,
            (sockaddr *)&server_addr,
            sizeof(server_addr));

    Packet pkt;
    pkt.seq = 1;

    pkt.size = 128;
    std::strcpy(pkt.data, client_msg);

    sendto(client_socket, &pkt, sizeof(pkt), 0, (sockaddr *)&server_addr, sizeof(server_addr));

    std::cout << "Message sent" << std::endl;

    Packet reply;
    sockaddr_in from_addr;
    socklen_t from_len = sizeof(from_addr);

    ssize_t bytes = recvfrom(   client_socket,
                                &reply,
                                sizeof(reply),
                                0,
                                (sockaddr *)&from_addr,
                                &from_len);

    std::cout << "Response: " << std::endl;
    std::cout << "SEQ: " << reply.seq << " SIZE: " << reply.size << "\nDATA: " << reply.data << std::endl;

    close(client_socket);

    return 0;
}