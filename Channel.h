#pragma once

#include "epoll.h"
#include <sys/epoll.h>
#include "InetAddress.h"
#include "Socket.h"
#include<fstream>
#include<iostream>

class epoll;
// class Socket;

class Channel{
    private:
        int fd=-1;
        uint32_t events = 0;
        uint32_t revents = 0;
        epoll* ep_ = nullptr;
        bool is_registered_ = false;
        bool is_listen = false;
    public:
        Channel(int fd, epoll* ep_,bool is_listen);
        ~Channel();
        int getFd();
        void useet();
        void set_registered();
        bool is_registered();
        uint32_t getEvents();
        uint32_t getRevents();
        void enableReading();

        void setEvents(uint32_t new_events);
        void setRevents(uint32_t new_revents);
        void handleEvent(Socket* socket);
        // 在 Channel.h 中添加
        void disableAll();
        void enableWriting();
        void disableWriting();
};