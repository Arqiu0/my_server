#include "InetAddress.h"
#include <unistd.h>
#include <memory>      // unique_ptr
#include <vector>
#include<fstream>
#include<iostream>
#include<csignal>
#include <sys/epoll.h>
#include <sys/socket.h>
#include <netinet/tcp.h>
#include <fcntl.h>
#include "Socket.h"
#include "epoll.h"
#include "Channel.h"

constexpr int MAX_EVENTS = 10;

// void setnoblock(int fd){
//     int flags = fcntl(fd,F_GETFL,0);
//     if (flags == -1) {
//         std::cerr << "Failed to get file descriptor flags" << std::endl;
//         return;
//     }
//     fcntl(fd,F_SETFL,flags|O_NONBLOCK);
// }
constexpr int max_connections = 128;

// std::vector<std::unique_ptr<Socket>> client_sockets;


int main(){

    // int server_socket = socket(AF_INET, SOCK_STREAM|SOCK_NONBLOCK, IPPROTO_TCP);
    // if (server_socket == -1) {
    //     std::cerr << "Failed to create socket" << std::endl;
    //     return 1;
    // }
    Socket server_socket = Socket(createnonblockingSocket());

    // //set socket options to reuse address and port
    // int opt = 1;
    // setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt));
    // setsockopt(server_socket, IPPROTO_TCP, TCP_NODELAY, &opt, sizeof(opt));
    bool opt = true;
    server_socket.setReuseAddr(opt);
    server_socket.setReusePort(opt);
    server_socket.setNoDelay(opt);
    server_socket.setkeepAlive(opt);
    server_socket.setNonBlocking();


    InetAddress server_addr("0.0.0.0", 8080);

    // if (bind(server_socket,server_addr.getSockaddr(), sizeof(server_addr)) < 0) {
    //     std::cerr << "Bind failed" << std::endl;
    //     return 1;
    // }
    server_socket.bind(server_addr);

    // if (listen(server_socket,5)<0){
    //     std::cerr << "listen failed" << std::endl;
    //     return 1;
    // }
    server_socket.listen(128);

    // int epoll_fd = epoll_create1(0);
    // if (epoll_fd == -1) {
    //     std::cerr << "Failed to create epoll instance" << std::endl;
    //     return 1;
    // }
    epoll epoll_instance ;
    
    Channel* server_channel = new Channel(server_socket.getFd(), &epoll_instance,true);
    server_channel->enableReading(); // Register the server socket for read events

    epoll_instance.updateChannel(server_channel); // Add the server channel to the epoll instance

    while(true){
        std::vector<Channel*> active_channels = epoll_instance.loop();

        for (const auto& channel : active_channels) {
            channel->handleEvent(&server_socket);
        }

    }
}