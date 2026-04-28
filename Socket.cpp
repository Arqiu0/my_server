#include "Socket.h"

int createnonblockingSocket() {
    int sockfd = socket(AF_INET, SOCK_STREAM | SOCK_NONBLOCK, IPPROTO_TCP);
    if (sockfd == -1) {
        throw std::runtime_error("Failed to create socket");
    }
    return sockfd;
}

Socket::~Socket() {
    if (socket_fd != -1) {
        close(socket_fd);
    }
}

void Socket::bind(InetAddress& server_addr) {
    if (::bind(socket_fd, server_addr.getSockaddr(), sizeof(server_addr)) < 0) {
        throw std::runtime_error("Bind failed");
    }
}

void Socket::listen(u_int16_t max_connections) {
    if (::listen(socket_fd, max_connections) < 0) {
        throw std::runtime_error("listen failed");
    }
}

int Socket::accept(InetAddress& client_addr) {
    sockaddr_in client_sock{};
    socklen_t client_sock_len = sizeof(client_sock);
    int client_fd = ::accept4(socket_fd, (sockaddr*)&client_sock, &client_sock_len, SOCK_NONBLOCK);
    if (client_fd < 0) {
        throw std::runtime_error("Failed to accept client connection");
    }
    client_addr.setaddr(client_sock);
    return client_fd;
}

void Socket::setNonBlocking() {
    int flags = fcntl(socket_fd, F_GETFL, 0);
    if (flags == -1) {
        throw std::runtime_error("Failed to get file descriptor flags");
    }
    if (fcntl(socket_fd, F_SETFL, flags | O_NONBLOCK) == -1) {
        throw std::runtime_error("Failed to set non-blocking mode");
    }
}

void Socket::setReuseAddr(bool enable) {
    int opt = enable ? 1 : 0;
    if (setsockopt(socket_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0) {
        throw std::runtime_error("Failed to set SO_REUSEADDR");
    }
}

void Socket::setReusePort(bool enable) {
    int opt = enable ? 1 : 0;
    if (setsockopt(socket_fd, SOL_SOCKET, SO_REUSEPORT, &opt, sizeof(opt)) < 0) {
        throw std::runtime_error("Failed to set SO_REUSEPORT");
    }
}

void Socket::setNoDelay(bool enable) {
    int opt = enable ? 1 : 0;
    if (setsockopt(socket_fd, IPPROTO_TCP, TCP_NODELAY, &opt, sizeof(opt)) < 0) {
        throw std::runtime_error("Failed to set TCP_NODELAY");
    }
}

void Socket::setkeepAlive(bool enable) {
    int opt = enable ? 1 : 0;
    if (setsockopt(socket_fd, SOL_SOCKET, SO_KEEPALIVE, &opt, sizeof(opt)) < 0) {
        throw std::runtime_error("Failed to set SO_KEEPALIVE");
    }
}

int Socket::getFd() {
    return socket_fd;
}