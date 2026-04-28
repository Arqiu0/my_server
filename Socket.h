#pragma once

#include "InetAddress.h"
#include <cstdint>
#include <netinet/in.h>
#include <string>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/tcp.h>
#include <unistd.h>
#include <stdexcept>
#include <fcntl.h>
#include <string.h>

int createnonblockingSocket();

class Socket{
    public:
        
        Socket(int fd):socket_fd(fd){};
        ~Socket();
        void bind(InetAddress& server_addr);
        void listen(u_int16_t max_connections);
        int accept(InetAddress& client_addr);
        void setNonBlocking();
        void setReuseAddr(bool enable = true);
        void setReusePort(bool enable = true);
        void setNoDelay(bool enable = true);
        void setkeepAlive(bool enable = true);
        int getFd() ;

    private:
        int socket_fd;
};