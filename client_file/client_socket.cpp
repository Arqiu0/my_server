#include "fileinfo.h"
#include<iostream>
#include<unistd.h>
#include<memory>
#include<sys/socket.h>
#include<vector>
#include<string.h>
#include<netinet/in.h>
#include<netdb.h>
#include <cstdio>
#include    <math.h>
#include<fstream>
struct socket_deleter
{
    void operator()(int* fd)const{
            if (fd && *fd != -1){
                close(*fd);
            }
            delete fd; // 释放内存
        };
};

class ClientSocket {
    
    public:
        ClientSocket() : socket_ptr(nullptr, socket_deleter()) {
                int* new_fd = new int(socket(AF_INET, SOCK_STREAM, 0));
                if (*new_fd == -1) {
                    delete new_fd;
                    throw std::runtime_error("socket failed");
                }
                socket_fd = *new_fd;
                socket_ptr.reset(new_fd);
        }
        void connect_to_server(const char* hostname, int port) {
            sockaddr_in client_addr{};
            client_addr.sin_family = AF_INET;
            client_addr.sin_port = htons(port);
            hostent* host =  gethostbyname(hostname);
            if (!host) {
                throw std::runtime_error("Failed to resolve hostname");
            }
            memcpy(&client_addr.sin_addr, host->h_addr_list[0], host->h_length);
            if(::connect(this->socket_fd, (sockaddr*)&client_addr, sizeof(client_addr)) == -1){
                throw std::runtime_error("Failed to connect to server");
            }
        }
        void sendMessage(const std::string& message) {
            send(this->socket_fd, message.c_str(), message.size(), 0);
        }
        void sendFile(const std::string& filename,u_int64_t file_size){

            FileInfo *info=new FileInfo();
            strncpy(info->filename, filename.c_str(), sizeof(info->filename));
            info->filename[sizeof(info->filename)] = '\0'; // 确保字符串终止
            info->filesize = file_size;

            // 发送文件信息
            send(this->socket_fd, info, sizeof(FileInfo), 0);
            printf("send file info successfully filename: %s filesize: %lu\n", filename.c_str(), (unsigned long)file_size);
            
            std::string response = receiveMessage();
            printf("Received response from server: %s\n", response.c_str());
            if (response != (std::string("have received your message: ") + std::string(filename))) {
                throw std::runtime_error("Failed to receive acknowledgment from server");
            }
            std::ifstream file(filename, std::ios::binary);
            if(!file.is_open()){
                throw std::runtime_error("Failed to open file");
            }
            char buffer[4096];
            u_int64_t bytes_sent = 0;
            while(bytes_sent < file_size){
                memset(buffer,0,4096);
                u_int64_t need_read = std::min(file_size - bytes_sent, (u_int64_t)4096);
                if(file_size-bytes_sent < 4096){
                    file.read(buffer, file_size-bytes_sent);
                    bytes_sent += file_size-bytes_sent;
                } else {
                    file.read(buffer, 4096);
                    bytes_sent += 4096;
                }
                send(socket_fd,buffer,need_read,0);
            }
            file.close();
            memset(buffer,0,4096);
            if(recv(socket_fd, buffer, sizeof(buffer) - 1, 0)!=-1){
                buffer[sizeof(buffer) - 1] = '\0';
                std::cout << "Received from server: " << buffer << std::endl;
            } else {
                throw std::runtime_error("Failed to receive acknowledgment from server after sending file");
            }

            
        }


        std::string receiveMessage() {
            char buffer[1024];
            memset(buffer, 0, sizeof(buffer));
            ssize_t bytes_received = recv(socket_fd, buffer, sizeof(buffer) - 1, 0);
            if (bytes_received > 0){
                buffer[bytes_received] = '\0';
                return std::string(buffer);
            } else {
                throw std::runtime_error("Failed to receive data from server");
            }
           
        }
        
    private:
        int socket_fd;
        std::unique_ptr<int, socket_deleter> socket_ptr;
};