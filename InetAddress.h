#pragma once

#include <cstdint>
#include <netinet/in.h>
#include <string>
#include <arpa/inet.h>

class InetAddress{
    private:
        sockaddr_in addr;
    public:
        InetAddress();
        InetAddress(const std::string ip, uint16_t port);
        InetAddress(const sockaddr_in client_addr):addr(client_addr){};
        
        ~InetAddress();
        const char* IP();
        uint16_t port();
        sockaddr* getSockaddr();
        void setaddr(const sockaddr_in client_addr);
};