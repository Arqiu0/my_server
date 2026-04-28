#pragma once

#include <sys/epoll.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <string.h>
#include <memory>      // unique_ptr
#include <vector>
#include <iostream>
#include "Channel.h"

class Channel;

class epoll{

    public:
        epoll();
        ~epoll();
        void updateChannel(Channel* channel);// Add or modify a channel in the epoll instance
        void removeSocket(int fd);
        std::vector<Channel*> loop();
        int getEpollFd();
    private:
        static const int MAX_EVENTS = 10;
        int epoll_fd_;
        epoll_event events_[MAX_EVENTS];
};