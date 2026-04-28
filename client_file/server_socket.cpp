#include "fileinfo.h"
#include <iostream>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <string.h>
#include <memory>      // unique_ptr
#include <vector>
#include<fstream>
#include<csignal>
using namespace std;
struct socket_deleter
{
    void operator()(int* fd)const{
            if (fd && *fd != -1){
                close(*fd);
            }
            delete fd; // 释放内存
        };
};


class ServerSocket{

    public:
        ServerSocket()  :socket_ptr(nullptr, socket_deleter()){
            int* new_fd = new int(socket(AF_INET, SOCK_STREAM, 0));
            if (*new_fd == -1) {
                delete new_fd;
                throw std::runtime_error("socket failed");
            }
            socket_fd = *new_fd;
            socket_ptr.reset(new_fd);
        }
        void bind_and_listen(int port){
            sockaddr_in addr{};
            addr.sin_family = AF_INET;
            addr.sin_addr.s_addr = INADDR_ANY;
            addr.sin_port = htons(port);
            if (bind(this->socket_fd, (sockaddr*)&addr, sizeof(addr)) < 0) {
                throw std::runtime_error("Bind failed");
            }
            if (listen(this->socket_fd, 5) < 0) {
                throw std::runtime_error("Listen failed");
            }
        }
        void accept_and_handle(char* buffer, u_int64_t buffer_size){
            sockaddr_in clientsock{};
            socklen_t clientsock_len = sizeof(clientsock);
            int client_fd = accept(this->socket_fd, (sockaddr*)&clientsock, &clientsock_len);
            if (client_fd < 0) {
                throw std::runtime_error("Accept failed");
            }

            std::unique_ptr<int, socket_deleter> client_sock(&client_fd, socket_deleter());


            ssize_t bytes_received = recv(client_fd, buffer, buffer_size - 1, 0);
            if (bytes_received > 0) {
                buffer[bytes_received] = '\0';
                std::cout << "Received from client: " << buffer << std::endl;
                std::string response = "have received your message: " ;
                send(*client_sock, response.c_str(), response.length(), 0 ); // Echo back the received message
            }
        }

        void receiveFile(){
            sockaddr_in clientsock{};
            socklen_t clientsock_len = sizeof(clientsock);
            int client_fd = accept(this->socket_fd, (sockaddr*)&clientsock, &clientsock_len);
            if (client_fd < 0) {
                throw std::runtime_error("Failed to accept client connection");
            }
            
            FileInfo response = reveiveFileMesssage(&client_fd);
            std::cout<<"Received file info from client: filename: "<<response.filename<<" filesize: "<<response.filesize<<endl;
            
            if (sizeof(response)<0){
                throw std::runtime_error("Failed to receive file info from client");
            }
            send(client_fd, (std::string("have received your message: ") + std::string(response.filename)).c_str(), (std::string("have received your message: ") + std::string(response.filename)).length(), 0); // Echo back the received message
            
            std::ofstream file(std::string(response.filename), std::ios::binary);
            if (!file.is_open()) {
                throw std::runtime_error("Failed to open file for writing");
            }
            char buffer[4096];
            u_int64_t bytes_received = 0;
            int onread = 0;
            while (bytes_received < response.filesize) {
                if (response.filesize - bytes_received < 4096) {
                    onread = response.filesize - bytes_received;
                } else {
                    onread = 4096;
                }
                memset(buffer, 0, 4096);
                ssize_t result = recv(client_fd, buffer, onread, 0);
                if (result <= 0) {
                    throw std::runtime_error("Failed to receive file data");
                }
                bytes_received += result;
                file.write(buffer, result);
            }
            file.close();
            printf("Received file successfully filename: %s filesize: %lu\n", response.filename, (unsigned long)response.filesize);
            send(client_fd, "File received successfully", sizeof("File received successfully"), 0); // Echo back the received message
            
        }
        FileInfo reveiveFileMesssage(int* client_fd){
            FileInfo info;
            ssize_t bytes_received = recv(*client_fd,&info,sizeof(info),0);
            if (bytes_received > 0){
                return info;
            } else {
                throw std::runtime_error("Failed to receive data from client");
            }
        }
    private:
        int socket_fd;      
        std::unique_ptr<int, socket_deleter> socket_ptr;
};