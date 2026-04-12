#pragma once

struct Packet {
public:
    uint32_t seq;
    uint32_t ack;
    uint16_t size;
    char data[128];
};