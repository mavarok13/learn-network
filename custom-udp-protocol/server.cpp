#include <iostream>
#include <cstring>

#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#include "packet.h"

int main () {
    char server_msg[128] = "Message received";

    int server_socket = socket(AF_INET, SOCK_DGRAM, 0);

    sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(9292);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    bind(server_socket, (sockaddr *)&server_addr, sizeof(server_addr));

    std::cout << "UDP server listening on port 9292..." << std::endl;

    while (true) {
        Packet pkt;

        sockaddr_in client_addr;
        socklen_t client_len = sizeof(client_addr);

        ssize_t bytes = recvfrom(   server_socket,
                                    &pkt,
                                    sizeof(pkt),
                                    0,
                                    (sockaddr *)&client_addr,
                                    &client_len);

        if (bytes <= 0) {
            continue;
        }

        std::cout << "Received:\n";
        std::cout << "SEQ: " << pkt.seq << " SIZE: " << pkt.size << "\nDATA: " << pkt.data << std::endl;

        Packet reply;
        reply.ack = pkt.seq;
        reply.seq = 0;
        reply.size = 128;
        std::strcpy(reply.data, server_msg);

        sendto( server_socket,
                &reply,
                sizeof(reply),
                0,
                (sockaddr *)&client_addr,
                client_len);
    }

    close(server_socket);
    return 0;
}