#include "Channel.h"

Channel::Channel(int fd, epoll* ep_,bool is_listen):fd(fd),ep_(ep_),is_listen(is_listen){
    
    events = 0;
    revents = 0;
}

Channel::~Channel(){
    
}

bool Channel::is_registered(){
    return is_registered_;
}

void Channel::useet(){ // Edge Triggered
    events = events | EPOLLET;
}

void Channel::setEvents(uint32_t new_events){
    events = new_events;
}
void Channel::setRevents(uint32_t new_revents){
    revents = new_revents;
}

void Channel::enableReading(){
    events = events | EPOLLIN;
    ep_->updateChannel(this);
}

void Channel::set_registered(){
    is_registered_ = true;
}

int Channel::getFd(){
    return fd;
}

uint32_t Channel::getEvents(){
    return events;
}

uint32_t Channel::getRevents(){
    return revents;
}

void Channel::handleEvent(Socket* socket){
    if(is_listen==true){
        InetAddress client_addr(sockaddr_in{});

        Socket* client_socket = new Socket(socket->accept(client_addr));
        printf("New client connected: %s:%d\n", client_addr.IP(), client_addr.port());
        // client_socket.setNonBlocking();
        if (client_socket->getFd() < 0) {
            std::cerr << "Failed to accept client connection" << std::endl;
            return;
        }

        // setnoblock(client_fd);
        // epoll_event client_ev{};
        // client_ev.events = EPOLLIN|EPOLLOUT|EPOLLET;
        // client_ev.data.fd = client_socket->getFd();
        Channel* client_channel = new Channel(client_socket->getFd(), ep_,false);
        client_channel->enableReading();
        client_channel->useet(); // Enable edge-triggered mode
        ep_->updateChannel(client_channel);
    }
    else {
        //边缘触发读
        if(revents & EPOLLIN){
            std::ofstream read_file("received_file.txt", std::ios::binary);
            if (!read_file.is_open()) {
                std::cerr << "Failed to open file for writing" << std::endl;
                return;
            }

            while(true){
                char buffer[1024];
                ssize_t bytes_received = read(fd, buffer, sizeof(buffer));
                
                if(bytes_received > 0){
                    read_file.write(buffer, bytes_received);
                }
                else if(bytes_received == 0){
                    std::cout << "Client fd:"<< fd << "  disconnected" << std::endl;
                    close(fd);
                    break;
                }
                else {
                    if(errno == EAGAIN || errno == EWOULDBLOCK){
                        // No more data to read
                        printf("Finished reading from client: %d, total data received: %d\n", fd, static_cast<int>(read_file.tellp())/8);
                        break;
                    }
                    if(errno == EINTR){
                        continue; // Interrupted, try again
                    }
                    std::cerr << "Failed to read from client" << std::endl;
                    close(fd);
                    break;
                }
            }
            read_file.close();
            
        }
        //边缘触发写
        else if(revents & EPOLLOUT){
            
            // char buffer[1024];
            // memset(buffer, 0, sizeof(buffer));
            // strcpy(buffer, "Having received your message, thank you!");
            // // 如果发送缓冲区已满，则等待下一次可写事件
            // ssize_t bytes_sent = send(event.data.fd, buffer, strlen(buffer),0);

        }
        else if(revents & (EPOLLERR | EPOLLHUP)){
            std::cerr << "Unknown event type" << std::endl;
            close(fd);
        }
    }

}